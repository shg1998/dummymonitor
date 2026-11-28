# 🗄️ ماژول Database — مانیتور بیمار Alvand

> سرویس مستقل مسئول ذخیره‌سازی، نگهداری، پاک‌سازی خودکار و بازیابی تمام داده‌های بالینی (Vital Signs، روندها، رویدادهای آلارم و Disclosure) بیماران — بر پایه‌ی **Qt + QtRemoteObjects + MariaDB**.

---

## 📑 فهرست مطالب

1. [نمای کلی و جایگاه در سیستم](#-نمای-کلی-و-جایگاه-در-سیستم)
2. [معماری ارتباطی (IPC)](#-معماری-ارتباطی-ipc)
3. [ساختار داخلی سرویس Database](#-ساختار-داخلی-سرویس-database)
4. [مدیریت اتصال به دیتابیس](#-مدیریت-اتصال-به-دیتابیس)
5. [مدل داده (Schema) — تولید خودکار](#-مدل-داده-schema--تولید-خودکار)
6. [جریان نوشتن داده (Insert / Update)](#-جریان-نوشتن-داده-insert--update)
7. [سیاست نگهداری و پاک‌سازی (Retention & Cleanup)](#-سیاست-نگهداری-و-پاک‌سازی-retention--cleanup)
8. [جریان خواندن داده (Fetch)](#-جریان-خواندن-داده-fetch)
9. [مصرف‌کننده‌های بیرونی](#-مصرف‌کننده‌های-بیرونی)
10. [اعتبارنامه‌ها و ملاحظات امنیتی](#-اعتبارنامه‌ها-و-ملاحظات-امنیتی)
11. [نصب و راه‌اندازی](#-نصب-و-راه‌اندازی)
12. [تست و عیب‌یابی](#-تست-و-عیب‌یابی)
13. [نقشه فایل‌ها](#-نقشه-فایل‌ها)
14. [نکات و ریسک‌های شناخته‌شده](#-نکات-و-ریسک‌های-شناخته‌شده)

---

## 🧭 نمای کلی و جایگاه در سیستم

سرویس `Database` یک **پروسه‌ی مستقل** (process جدا، نه یک thread داخل UI) است که در معماری میکروسرویس‌مانند این پروژه، نقش **لایه‌ی Persistence** را بازی می‌کند. این سرویس:

- هیچ رابط کاربری ندارد (`QCoreApplication`, نه `QGuiApplication`).
- به‌صورت پیوسته داده‌ی زنده‌ی بیمار (HR، SpO2، NIBP، تنفس، دما، IBP، گاز، ECG و ...) را دریافت و در **MariaDB** ذخیره می‌کند.
- به درخواست‌های نمایشی (روندها، Disclosure، لیست بیمار، رویدادهای آلارم) پاسخ می‌دهد.
- یک **Cleanup Job خودکار در سطح دیتابیس** دارد که داده‌های قدیمی را حذف می‌کند تا فضای دیسک محدود روی Raspberry Pi تمام نشود.

---

## 🔌 معماری ارتباطی (IPC)

این پروژه از **QtRemoteObjects** با توپولوژی **ستاره‌ای (Star)** استفاده می‌کند. هیچ سرویسی مستقیماً به سرویس دیگر وصل نمی‌شود؛ همه از طریق یک هاب مرکزی به نام **CU** (`Backend/CU`) که روی `127.0.0.1:65212` بالا می‌آید، صحبت می‌کنند.

```mermaid
flowchart TB
    CU(["🧠 CU — Backend<br/>QRemoteObjectHost<br/>127.0.0.1:65212"])

    AB["AnalogBoard"] --> CU
    SP["Signalprocessing"] --> CU
    AL["Alarm"] --> CU
    NW["Network"] --> CU
    PR["Peripheral"] --> CU
    WE["WaveEngine"] --> CU
    FS["FrontendSignal"] --> CU

    CU <--> UI["🖥️ Frontend (BedUI)"]
    CU <--> DB["🗄️ Database"]
    CU <--> REC["🖨️ Recorder"]

    DB <-. "فقط داده خام<br/>می‌فرستند، نمی‌خوانند" .-> AB
    DB <-. .-> SP
    DB <-. .-> AL

    style CU fill:#4a5568,color:#fff
    style DB fill:#2b6cb0,color:#fff
    style UI fill:#2f855a,color:#fff
    style REC fill:#975a16,color:#fff
```

- تمام Pod های پیام (`RepNibpResult`, `RepPatientSetting`, `RepDBCom`, ...) در [`../SharedLib/ipcGlobal.rep`](../SharedLib/ipcGlobal.rep) تعریف شده‌اند.
- اینترفیس سمت سرور مخصوص Database در [`../Backend/CU/RemoteObjects/DB/ipcDB.rep`](../Backend/CU/RemoteObjects/DB/ipcDB.rep) است — شامل `PROP`هایی که CU به DB **push** می‌کند و `SLOT`هایی که DB به CU **ارسال** می‌کند (`sendDBCom`, `sendPatientSetting`, `sendPatientList`).
- سرویس Database در [`main.cpp`](main.cpp) به `RemoteClients<IpcDBReplica>` وصل می‌شود و ۷ کامپوننت داخلی خودش را به سیگنال‌های آن wire می‌کند.

> ⚠️ فقط **Frontend** و **Recorder** از داده‌ی ذخیره‌شده در Database می‌خوانند. بقیه‌ی سرویس‌ها (AnalogBoard، Signalprocessing، Alarm، Network، Peripheral، WaveEngine، FrontendSignal) فقط منبع داده‌ی خام هستند و هیچ کوئری‌ای به دیتابیس نمی‌زنند.

---

## 🧩 ساختار داخلی سرویس Database

سرویس از ۷ کلاس `QObject` تشکیل شده که همگی در [`main.cpp`](main.cpp) نمونه‌سازی و به یک Replica مشترک متصل می‌شوند:

| کلاس | فایل | نقش | نوع عملیات |
|---|---|---|:---:|
| `DB` | [`db.cpp`](db.cpp) / [`db.h`](db.h) | دریافت داده‌ی زنده، مدیریت بیمار جاری، تشخیص رویداد آلارم | ✍️ نویسنده |
| `TabularTrends` | [`tabulartrends.cpp`](tabulartrends.cpp) | روند پارامترها به‌صورت **جدولی** (۸۰ نقطه) | 📖 خواننده |
| `GraphicalTrends` | [`graphicaltrends.cpp`](graphicaltrends.cpp) | روند پارامترها برای **نمودار** (۱۰۰۰ نقطه) | 📖 خواننده |
| `PatientList` | [`patientlist.cpp`](patientlist.cpp) | لیست بیماران ترخیص‌شده + حذف نرم (soft-delete) | 📖✍️ هردو |
| `TrendEventSignal` | [`trendeventsignal.cpp`](trendeventsignal.cpp) | مرور موج اطراف لحظه‌ی آلارم | 📖 خواننده |
| `DisclosureReader` | [`disclosurereader.cpp`](disclosurereader.cpp) | پنجره‌ی پیوسته‌ی ECG/سیگنال (Disclosure Review) | 📖 خواننده |
| `Parameterlist` | [`parameterlist.cpp`](parameterlist.cpp) | آخرین ۲۰ رکورد NIBP (برای چاپ) | 📖 خواننده |

همه‌ی این کلاس‌ها برای دسترسی به دیتابیس از یک نقطه‌ی مشترک عبور می‌کنند: `DatabaseManager::instance()`.

---

## 🔗 مدیریت اتصال به دیتابیس

`DatabaseManager` ([`databasemanager.h`](databasemanager.h) / [`databasemanager.cpp`](databasemanager.cpp)) یک **Singleton** با دو Pool مجزاست:

```mermaid
flowchart LR
    subgraph Pool مربوط به نوشتن
        W1["Write Connection<br/>(فقط ۱ عدد)"]
    end
    subgraph Pool مربوط به خواندن
        R1["Read Conn #1"]
        R2["Read Conn #2"]
    end
    DB["DB (Writer)"] --> W1
    TT["TabularTrends"] --> R1
    GT["GraphicalTrends"] --> R2
    W1 --> MDB[("MariaDB<br/>med_device")]
    R1 --> MDB
    R2 --> MDB
```

| پارامتر | مقدار | توضیح |
|---|---|---|
| حداکثر Write Connection | **۱** | فقط `DB` می‌نویسد؛ از race condition جلوگیری می‌شود |
| حداکثر Read Connection | **۲** (per-thread) | برای کلاس‌های reader؛ قدیمی‌ترین idle در صورت پر شدن بسته می‌شود |
| Idle Timeout | ۳۰۰ ثانیه (۵ دقیقه) | کانکشن‌های بلااستفاده هر ۱ دقیقه پاک‌سازی می‌شوند |
| درایور | `QMYSQL` (سازگار با MariaDB) | |
| بهینه‌سازی Write | `innodb_flush_log_at_trx_commit=2`, `sync_binlog=0` | سرعت بیشتر روی SD Card رزبری‌پای، به قیمت ریسک کوچک از دست رفتن آخرین تراکنش در کرش |
| بهینه‌سازی Read | `SET SESSION TRANSACTION READ ONLY` | |

---

## 🏗️ مدل داده (Schema) — تولید خودکار

جالب‌ترین ویژگی این ماژول: **جدول‌ها به‌صورت خودکار در Runtime** از روی فایل `ipcGlobal.rep` ساخته می‌شوند (`DB::initializeFromRep`, [`db.cpp:331`](db.cpp#L331)). هر `POD` که کامنت `@nosql` نداشته باشد، تبدیل به یک جدول SQL می‌شود.

از بین ده‌ها POD تعریف‌شده در rep، فقط **۶ مورد** بدون `@nosql` هستند (پنج مورد زیر + `alarmrawecg`، بخش «سیگنال خام ECG آلارم») و در نتیجه فقط همین‌ها Persist می‌شوند:

```mermaid
erDiagram
    patientsetting ||--o{ ttrend : "pId (FK, CASCADE)"
    patientsetting ||--o{ trendeventsignal : "pId (FK, CASCADE)"
    patientsetting ||--o{ disclosure : "pId (FK, CASCADE)"

    patientsetting {
        bigint id PK
        varchar patientNo
        varchar firstName
        varchar lastName
        datetime timeDischarge
        datetime isDelete "soft-delete flag"
    }
    ttrend {
        bigint id PK
        bigint pId FK
        datetime timestamp
        int hr
        int spo2
        int nibpSys_Dia_Mean
        int rr
        float t1_t2
        float etCo2_fiCo2
    }
    trendeventsignal {
        bigint id PK
        bigint pId FK
        datetime timestamp
        varchar alarmMsg
        int mainSignal
        longblob ecgData_compressed
    }
    disclosure {
        bigint id PK
        bigint pId FK
        datetime timestamp
        longblob ecgData_compressed
        longblob spo2_resp_ibp_gas
    }
    devicesetting {
        bigint id PK
        datetime timestamp
        longtext infoAlarm_infoDB_etc
    }
```

### قواعد تولید Schema

- هر جدول به‌طور خودکار `id` (AUTO_INCREMENT PK)، `timestamp` و `pId` می‌گیرد (به‌جز `devicesetting` و `patientsetting` که `pId` ندارند).
- نوع‌های Qt به SQL نگاشت می‌شوند: `QVector<...>` → `LONGBLOB`, `QMap`/`QList` → `LONGTEXT`, `qint64` → `BIGINT`, `bool` → `TINYINT(1)`, و غیره.
- روی `pId` به‌صورت خودکار `FOREIGN KEY ... ON DELETE CASCADE ON UPDATE CASCADE` به `patientsetting.id` اضافه می‌شود.
- روی هر جدول دو **ایندکس مرکب** ساخته می‌شود: `(pId, timestamp)` و `(timestamp, pId)` — برای سرعت کوئری‌های روند و پاک‌سازی.
- Engine: `InnoDB`, Charset: `utf8mb4`, `ROW_FORMAT=DYNAMIC` (⚠️ کامنت کد صراحتاً هشدار می‌دهد `ROW_FORMAT=COMPRESSED` باعث کرش MySQL هنگام حذف بیمار می‌شده).
- اگر جدول از قبل وجود داشته باشد، `updateExistingTableWithoutFK` ستون‌های جدید را با `ALTER TABLE ADD COLUMN` اضافه می‌کند — یعنی **مهاجرت schema خودکار** است، نیازی به migration دستی نیست.

---

## ✍️ جریان نوشتن داده (Insert / Update)

سه الگوی کاملاً متفاوت برای سه نوع داده استفاده می‌شود:

### ۱. Batch دوره‌ای (هر ۱ ثانیه) — برای `patientsetting` و `ttrend`

```mermaid
sequenceDiagram
    participant Sig as AnalogBoard/SigProc
    participant CU
    participant DB as DB::getXxxResultData()
    participant Timer as QTimer (1000ms)
    participant SQL as MariaDB

    Sig->>CU: RepNibpResult / RepEcgParamResult / ...
    CU->>DB: forward via replica
    DB->>DB: _TTrend.setXxx(); _ttrendUpdated=true
    Timer->>DB: timeout() → saveAllDataToDatabase()
    alt بیمار فعال وجود دارد
        DB->>SQL: BEGIN TRANSACTION
        DB->>SQL: INSERT INTO ttrend (...)
        DB->>SQL: COMMIT
    else بیمار فعال نیست
        DB->>DB: skip (داده ذخیره نمی‌شود)
    end
```

مقادیر پارامترهای مختلف (HR از `EcgParamResult`، SpO2 از `SpO2ParamResult`، NIBP از `NibpResult`، دما از `TempResult`، CO2 از `GasParamResult` و ...) در یک آبجکت موقت `_TTrend` جمع می‌شوند و **فقط یک بار در ثانیه** یک‌جا insert می‌شوند — نه با هر پیام جداگانه (برای کاهش فشار I/O روی SD Card).

### ۲. آستانه‌ی حجمی (Threshold-based) — برای `disclosure`

موج پیوسته (ECG، SpO2، Resp، IBP، Gas) در بافرهای حافظه جمع می‌شود تا به آستانه‌ی معادل **~۱ دقیقه داده** برسد، سپس فشرده (`qCompress`) و یک‌جا insert می‌شود:

| سیگنال | Threshold (نمونه) |
|---|---:|
| ECG | 24000 |
| SpO2 | 5279 |
| Resp | 6000 |
| IBP | 12000 |
| Gas | 3000 |

### ۳. رویداد-محور (Event-triggered) — برای `trendeventsignal`

```mermaid
sequenceDiagram
    participant Alarm
    participant DB
    participant Buf as TimeBuffer (16s حلقوی)
    participant SQL as MariaDB

    Alarm->>DB: RepAlarmResult (آلارم جدید فعال شد)
    DB->>Buf: snapshot() → دریافت ۱۶ ثانیه قبل از تریگر
    DB->>DB: QTimer::singleShot(16000ms)
    Note over DB: ۱۶ ثانیه صبر می‌کند تا داده‌ی بعد از آلارم هم جمع شود
    DB->>Buf: snapshot() → ۱۶ ثانیه بعد از تریگر
    DB->>DB: combineSnapshots(before, after) → ۳۲ ثانیه کامل
    DB->>SQL: INSERT INTO trendeventsignal (compressed waveform)
```

هر بار که یک آلارم جدید تریگر شود، یک قطعه‌موج **۳۲ ثانیه‌ای** (۱۶ ثانیه قبل + ۱۶ ثانیه بعد) از سیگنال اصلی مرتبط با آن آلارم (ECG/SpO2/Resp/Gas/IBP1 — بر اساس `findMainSignal`) ذخیره می‌شود.

### ۴. سیگنال خام ECG آلارم (`alarmrawecg`)

برای هر آلارم جدیدِ **دسته‌ی ECG** (ECG / ARR / ST، با همان `findMainSignal` ایونت‌ها) سیگنال خام لید II (`RepEcgRawChosen`) از **۱۲۰ ثانیه قبل تا ۱۰ ثانیه بعد** از آلارم ذخیره می‌شود: یک ردیف با `pId`، `timestamp`، `alarmName` (نام آیتم در `EnumALARM::ALARM_CONDITIONS`، مثلاً `ECG_PHYS_HR_LOW`) و `rawData` (`QVector<quint16>` با `qCompress`). بافر ۱۲۰ ثانیه‌ای در `DB::ecgRawBuffer` است و داده از مسیر `CU ← AnalogBoard` به سرویس DB می‌رسد (`PROP RawEcgRawChosen` در `ipcDB.rep`).

خروجی CSV فقط وقتی ساخته می‌شود که از **Maintenance ← Export** درخواست شود (`RawEcgExporter`): ستون‌های `DateTime,AlarmName,rawData` و یک ردیف برای هر آلارم. تب Export فقط وقتی باز است که منوی Maintenance با رمز سرویس باز شده باشد (`Frontend/qml/extra/OpenMenu.qml`).

### ۵. ضبط دستی سیگنال خام ECG (`RawEcgRecorder`)

از **Maintenance ← Export ← Recording** (فقط با رمز سرویس) کاربر Start می‌زند و سیگنال خام `RepEcgRawChosen` از همان لحظه تا حداکثر **۳۰ دقیقه** (یا تا Stop) در فایل متنی `/home/Monitor/ecg_records/ecg_raw_<تاریخ_ساعت>_<مدت>s_<تعداد>smp.txt` ذخیره می‌شود: فقط عدد، نمونه‌ها با `,` جدا شده‌اند (یک خط). فرکانس نمونه‌برداری = تعداد نمونه ÷ مدت.

فایل‌ها با **Copy to USB** روی `/media/usb/ecg_raw_records/` کپی می‌شوند (کنترل حجم فایل مقصد). سوییچ «Delete from this device after the copy» فقط فایل‌های کپی‌شده‌ی تأییدشده را از دستگاه پاک می‌کند و **Delete recordings** (با تأیید) همه را. ضبط شروع نمی‌شود اگر کمتر از ۲۰۰MB فضای آزاد باشد. پروتکل پیام‌ها در [`rawecgrecorder.h`](rawecgrecorder.h) آمده است؛ کار فلش مشترک با export آلارم‌هاست ([`usbstorage.cpp`](usbstorage.cpp)).

### به‌روزرسانی و ترخیص بیمار

وضعیت بیمار (`RepPatientSetting.status`) سه حالت دارد که در `DB::getPatientSettingData` ([`db.cpp:1350`](db.cpp#L1350)) مدیریت می‌شود:

| وضعیت | عملیات |
|---|---|
| `PATIENT_STATTUS_NEW` | `INSERT` رکورد جدید در `patientsetting`، `currentPatientId` آپدیت می‌شود |
| `PATIENT_STATTUS_UPDATE` | `UPDATE` فیلدهای دموگرافیک بیمار موجود |
| `PATIENT_STATTUS_DISCHARG` | ذخیره‌ی باقیمانده‌ی بافر Disclosure → `UPDATE timeDischarge` → `currentPatientId = -1` (ذخیره‌سازی داده‌ی جدید متوقف می‌شود تا بیمار بعدی ثبت شود) |

حذف بیمار از UI (`Frontend/setting/Patient.qml`) فقط **Soft-Delete** است: ستون `isDelete` با timestamp فعلی پر می‌شود ([`patientlist.cpp:40`](patientlist.cpp#L40)) — حذف فیزیکی به‌عهده‌ی Cleanup Job است (بخش بعد).

---

## 🧹 سیاست نگهداری و پاک‌سازی (Retention & Cleanup)

منطق در [`delete_old_data.sql`](delete_old_data.sql) پیاده‌سازی شده: یک **MySQL EVENT** به نام `delete_old_data` که **هر ۵ دقیقه** به‌صورت خودکار توسط خود سرور MariaDB اجرا می‌شود (نه توسط کد C++ یا cron).

### ⏱️ اعداد دقیق Retention

```
day_keep    = 5     روز
minute_keep = 20    دقیقه
cutoff      = (5 × 24 × 60) + 20 = 7220 دقیقه  ≈  ۵ روز و ۲۰ دقیقه
```

| جدول | قاعده‌ی حذف |
|---|---|
| `ttrend` | برای هر `pId`، رکوردهایی که بیش از **۵ روز و ۲۰ دقیقه** از **آخرین** timestamp همان بیمار قدیمی‌ترند حذف می‌شوند |
| `disclosure` | همان قاعده‌ی بالا |
| `trendeventsignal` | همان قاعده‌ی بالا + یک قید اضافه: حداکثر **۱۰۰ رویداد آخر هر بیمار** نگه داشته می‌شود (با `ROW_NUMBER() OVER (PARTITION BY pId ORDER BY timestamp DESC)`) |
| `alarmrawecg` | همان قاعده‌ی زمانی + حداکثر **۲۰۰ ردیف آخر هر بیمار** (هر ردیف ~۱۳۰ ثانیه سیگنال خام ECG است) |
| `patientsetting` (+ فرزندانش) | بیمارانی که `isDelete IS NOT NULL` (soft-deleted از UI) هستند، **کامل و فیزیکی** حذف می‌شوند (۱ بیمار در هر اجرا، `batch_patient=1`) |

> 📌 نکته‌ی مهم: Cutoff نسبت به **آخرین داده‌ی خود بیمار** حساب می‌شود، نه زمان فعلی سیستم. یعنی اگر بیماری مدت‌هاست داده‌ی جدید دریافت نکرده (مثلاً هنوز روی تخت است ولی سنسور قطع شده)، داده‌های قدیمی‌ترش هم پاک **نمی‌شوند** چون نسبت به آخرین رکورد خودش هنوز «تازه» محسوب می‌شوند.

همه‌ی `DELETE`ها با `LIMIT batch_size` (پیش‌فرض ۵۰۰) اجرا می‌شوند تا جدول برای مدت طولانی قفل نشود — مناسب سخت‌افزار محدود Raspberry Pi.

### 🔄 چرخه‌ی حیات این Event

```mermaid
sequenceDiagram
    participant DB as سرویس Database (startup)
    participant FS as فایل embedded (qrc)
    participant Disk as /home/Monitor/sql/
    participant CLI as mysql CLI
    participant Server as MariaDB Server
    participant Sched as Event Scheduler (هر ۵ دقیقه)

    DB->>FS: deploySqlFile()
    FS->>Disk: کپی delete_old_data.sql
    DB->>CLI: QProcess mysql -u root med_device < delete_old_data.sql
    CLI->>Server: DROP EVENT IF EXISTS + CREATE EVENT
    Note over Server: از این به بعد، اجرای Event به<br/>event_scheduler سرور وابسته است
    loop هر ۵ دقیقه، برای همیشه
        Sched->>Server: اجرای بدنه‌ی Event
        Server->>Server: DELETE FROM ttrend/trendeventsignal/disclosure/patientsetting
    end
```

> ⚠️ **این EVENT فقط زمانی واقعاً اجرا می‌شود که `event_scheduler = ON` باشد.** تابعی در کد که صراحتاً این متغیر را ست می‌کند (`DB::createCleanupEvent()`, [`db.cpp:641`](db.cpp#L641)) فعلاً **کامنت شده** ([`db.cpp:492`](db.cpp#L492)). یعنی صحت پاک‌سازی کاملاً به تنظیمات `my.cnf` روی خود سرور وابسته است — جزئیات تست در بخش [تست و عیب‌یابی](#-تست-و-عیب‌یابی).

---

## 📖 جریان خواندن داده (Fetch)

خواندن هم مثل نوشتن، SQL مستقیم از UI نیست. Frontend یک پیام `RepDBCom` با یک `target` مشخص (enum در [`../SharedLib/enumeration/edb.h`](../SharedLib/enumeration/edb.h)) می‌فرستد، CU آن را به DB می‌رساند، کلاس reader مربوطه SQL می‌زند، و پاسخ را در قالب `RepDBCom` دیگری برمی‌گرداند.

```mermaid
sequenceDiagram
    participant UI as Frontend QML
    participant DSDB as DSDB (dsdb.cpp)
    participant CU
    participant Reader as کلاس Reader مربوطه
    participant SQL as MariaDB

    UI->>DSDB: setDBCom(target=TABULARTRENDS_OPEN)
    DSDB->>CU: sendDBCom
    CU->>Reader: setDBCom (forward)
    Reader->>SQL: SELECT ... FROM ttrend WHERE pId=? AND timestamp BETWEEN ...
    SQL-->>Reader: rows
    Reader->>Reader: format + downsample
    Reader->>CU: emit sendOutDBComData(target=TABULARTRENDS_NOACTION)
    CU->>DSDB: setDBCom (forward به Ui)
    DSDB->>UI: tabularTrendsChanged(value)
```

### جدول کامل Target → Reader → کوئری

| `DBCOMTARGET` | کلاس | کوئری / منطق کلیدی |
|---|---|---|
| `TABULARTRENDS_OPEN` / `CLOSE` / `NOACTION` | `TabularTrends` | `SELECT ... FROM ttrend WHERE pId=? AND timestamp BETWEEN ? AND ? AND MOD(UNIX_TIMESTAMP,interval)=0 LIMIT 80` |
| `GRAPHICALTRENDS_*` | `GraphicalTrends` | همان کوئری، `LIMIT 1000` (چگالی بیشتر برای رسم نمودار) |
| `TrendEventSignal_OPEN` | `TrendEventSignal` | `SELECT * FROM trendeventsignal WHERE pId=?` + `qUncompress` + Down-sampling موج بر اساس نوع سیگنال (`mainSignal`) |
| `Disclosure_OPEN` | `DisclosureReader` | پنجره‌ی ۱۵ دقیقه‌ای حول زمان درخواستی (۵ دقیقه قبل + ۱۰ دقیقه بعد)، هر رکورد معادل ۱ ثانیه |
| `DBCOMTARGET_PATIENTLIST` | `PatientList` | `SELECT * FROM patientsetting WHERE isDelete IS NULL AND timeDischarge IS NOT NULL ORDER BY timeDischarge DESC` |
| `DBCOMTARGET_PATIENTDELET` | `PatientList` | `UPDATE patientsetting SET isDelete=NOW() WHERE id IN (...)` (soft-delete چندتایی) |
| `RawEcgExport_OPEN` | `RawEcgExporter` | خواندن `alarmrawecg` ردیف‌به‌ردیف و نوشتن CSV روی فلش `/media/usb` (در thread جدا) — جواب با `RawEcgExport_NOACTION` |
| (از طریق `NibpResultChanged`) | `Parameterlist` | `SELECT ... FROM ttrend WHERE pId=? AND nibpTime IS NOT NULL ORDER BY nibpTime DESC LIMIT 20` |

### ویژگی Auto-Follow (در `TabularTrends` و `GraphicalTrends`)

وقتی کاربر روی «آخرین لحظه»ی داده‌ی بیمار است، یک `QTimer` هر **۱۰ ثانیه** خودکار رفرش می‌کند (`conditionalRefresh`). به‌محض این‌که کاربر به‌صورت دستی timeline را جابه‌جا کند (بیش از ۵ دقیقه از انتها فاصله بگیرد)، auto-follow خاموش می‌شود.

---

## 🌐 مصرف‌کننده‌های بیرونی

فقط **دو** سرویس دیگر از خروجی Database استفاده می‌کنند:

### 1️⃣ Frontend (BedUI)

مصرف‌کننده‌ی اصلی. از طریق [`../Frontend/backend/models/DatasSource/dsdb.cpp`](../Frontend/backend/models/DatasSource/dsdb.cpp) سیگنال `getDBCom` را می‌گیرد و بر اساس `target` به صفحات QML روت می‌کند:

- `../Frontend/setting/Review/TabularTrends.qml`
- `../Frontend/setting/Review/GraphicalTrends.qml`
- `../Frontend/setting/Review/Disclosure.qml`
- `../Frontend/setting/Review/EventsList.qml`
- `../Frontend/setting/Patient.qml` (لیست/حذف بیمار)

### 2️⃣ Recorder (چاپ روی کاغذ)

فقط یک مسیر مصرف دارد: خروجی `Parameterlist` (آخرین ۲۰ NIBP) را از طریق `DBComChanged → Recorder::getNIBPList` می‌گیرد و برای **چاپ جدول NIBP** استفاده می‌کند (`printNibpTablePage`). این مسیر حتی در CU صراحتاً هارد-کد شده — فقط وقتی `target == DBCOMTARGET_PatientList_NOACTION` باشد، CU علاوه‌بر Ui به Recorder هم پیام را فوروارد می‌کند ([`../Backend/CU/cuDB.cpp:29`](../Backend/CU/cuDB.cpp#L29)).

---

## 🔐 اعتبارنامه‌ها و ملاحظات امنیتی

| کاربر | Host | پسورد | Authentication | استفاده |
|---|---|---|---|---|
| `meduser` | `localhost` | `010203` | `mysql_native_password` | عملیات روزمره‌ی سرویس (`DatabaseManager`) |
| `root` | `localhost` | *(ندارد)* | `unix_socket` | فقط برای اجرای اسکریپت cleanup در startup، از طریق `sudo`/سرویس روت |

> ⚠️ **هشدار امنیتی:** پسورد `meduser/010203` به‌صورت plaintext هم در سورس‌کد ([`databasemanager.cpp:9-10`](databasemanager.cpp#L9-L10)) و هم در همین README هارد-کد شده است. برای یک دستگاه پزشکی که داده‌ی بیمار نگه می‌دارد، توصیه می‌شود:
> - پسورد به یک فایل کانفیگ خارج از git (یا env variable) منتقل شود.
> - دسترسی MySQL محدود به `localhost` باقی بماند (در حال حاضر همین‌طور است — نقطه‌ی مثبت).

---

## ⚙️ نصب و راه‌اندازی

```bash
sudo apt update
sudo apt install mariadb-server
sudo apt install libqt5sql5-mysql
find /usr -name "libqsqlmysql.so"

sudo nano /etc/mysql/mariadb.conf.d/50-server.cnf
sudo systemctl restart mariadb

sudo mariadb -u root -p
```

```sql
CREATE DATABASE med_device;
USE med_device;

CREATE USER 'meduser'@'localhost' IDENTIFIED BY '010203';
GRANT ALL PRIVILEGES ON med_device.* TO 'meduser'@'localhost';
FLUSH PRIVILEGES;
EXIT;
```

> جداول به‌صورت خودکار توسط خود سرویس Database در اولین اجرا ساخته می‌شوند (نیازی به CREATE TABLE دستی نیست — به بخش [مدل داده](#-مدل-داده-schema--تولید-خودکار) مراجعه کنید).

---

## 🧪 تست و عیب‌یابی

### آیا Event Scheduler روشن است؟

```sql
SHOW VARIABLES LIKE 'event_scheduler';   -- باید ON باشد
```

اگر `OFF` بود، در `/etc/mysql/mariadb.conf.d/50-server.cnf` زیر `[mysqld]` اضافه کنید:

```ini
event_scheduler = ON
```

سپس:

```bash
sudo systemctl restart mariadb
sudo systemctl is-enabled mariadb   # باید enabled باشد تا سر بوت رزبری‌پای فعال شود
```

### آیا خود Event ساخته شده؟

```sql
SELECT EVENT_NAME, STATUS, LAST_EXECUTED, INTERVAL_VALUE, INTERVAL_FIELD
FROM information_schema.EVENTS
WHERE EVENT_SCHEMA = 'med_device';
```

### تست end-to-end پاک‌سازی

```sql
USE med_device;

-- یک رکورد تازه برای بیمار تستی (تا cutoff درست حساب شود)
INSERT INTO ttrend (timestamp, pId, hr) VALUES (NOW(), 1, 75);

-- یک رکورد خیلی قدیمی برای همان بیمار
INSERT INTO ttrend (timestamp, pId, hr) VALUES (NOW() - INTERVAL 10 DAY, 1, 80);

-- بعد از ۵-۶ دقیقه صبر، این باید صفر برگردد:
SELECT COUNT(*) FROM ttrend WHERE pId = 1 AND timestamp < NOW() - INTERVAL 7220 MINUTE;
```

### تست حذف کامل بیمار (soft → hard delete)

```sql
UPDATE patientsetting SET isDelete = NOW() WHERE id = <آیدی تستی>;
-- بعد از حداکثر ۵ دقیقه:
SELECT * FROM patientsetting WHERE id = <همان آیدی>;   -- باید خالی برگردد
```

---

## 🗺️ نقشه فایل‌ها

| فایل | خطوط | توضیح |
|---|---:|---|
| [`db.cpp`](db.cpp) / [`db.h`](db.h) | ~۱۹۶۸ / ۲۵۵ | هسته‌ی نویسنده — schema generation، insert، رویدادهای آلارم |
| [`databasemanager.cpp`](databasemanager.cpp) / `.h` | ۳۵۷ / ۹۵ | Singleton مدیریت Connection Pool |
| [`tabulartrends.cpp`](tabulartrends.cpp) / `.h` | ۷۶۳ / ۲۲۷ | خواندن روند جدولی |
| [`graphicaltrends.cpp`](graphicaltrends.cpp) / `.h` | ۷۶۲ / ۲۱۸ | خواندن روند گرافیکی |
| [`disclosurereader.cpp`](disclosurereader.cpp) / `.h` | ۵۸۶ / ۲۱۶ | خواندن پنجره‌ی Disclosure |
| [`trendeventsignal.cpp`](trendeventsignal.cpp) / `.h` | ۴۷۶ / ۳۱۲ | خواندن رویدادهای آلارم |
| [`patientlist.cpp`](patientlist.cpp) / `.h` | ۱۳۲ / ۳۱ | لیست و حذف بیمار |
| [`parameterlist.cpp`](parameterlist.cpp) / `.h` | ۱۵۳ / ۳۳ | آخرین ۲۰ NIBP |
| [`rawecgexporter.cpp`](rawecgexporter.cpp) / `.h` | — | export سیگنال خام ECG آلارم‌ها به CSV روی فلش (Maintenance > Export) |
| [`rawecgrecorder.cpp`](rawecgrecorder.cpp) / `.h` | — | ضبط دستی سیگنال خام ECG (Start/Stop، حداکثر ۳۰ دقیقه) + کپی به فلش و حذف |
| [`usbstorage.cpp`](usbstorage.cpp) / `.h` | — | mount / umount فلش، مشترک بین دو export |
| [`TimeBuffer.h`](TimeBuffer.h) | ۷۳ | بافر حلقوی زمان‌دار برای رویدادهای آلارم |
| [`delete_old_data.sql`](delete_old_data.sql) | ۱۰۳ | تعریف MySQL EVENT پاک‌سازی |
| [`main.cpp`](main.cpp) | ۱۳۱ | نقطه‌ی ورود، wiring تمام سیگنال‌ها |

---

## 🚩 نکات و ریسک‌های شناخته‌شده

- **وابستگی `event_scheduler`**: پاک‌سازی خودکار به تنظیمات خارجی `my.cnf` وابسته است و در کد enforce نمی‌شود (بخش [Retention](#-سیاست-نگهداری-و-پاک‌سازی-retention--cleanup)).
- **Credentials هارد-کد**: پسورد دیتابیس در سورس‌کد plaintext است.
- **مغایرت مستندسازی داخلی**: در `databasemanager.cpp` مقدار لاگ می‌گوید `"Max connections: Write=1, Read=4"` ولی مقدار واقعی `m_readPool.maxConnections` برابر **۲** است ([`databasemanager.cpp:13,16`](databasemanager.cpp#L13)) — یک ناهماهنگی کوچک بین کامنت/لاگ و کد واقعی.
- **`ROW_FORMAT=DYNAMIC`**: طبق کامنت داخل کد، `COMPRESSED` قبلاً باعث کرش MySQL هنگام حذف بیمار می‌شده — این تصمیم عمدی و مستند است، تغییرش نده مگر با تست کامل.
- **Retention نسبی به بیمار، نه زمان مطلق**: اگر بیمار داده‌ی جدید دریافت نکند، داده‌های قدیمی‌اش هم پاک نمی‌شود (به بخش Retention مراجعه شود).
