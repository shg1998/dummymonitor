USE med_device;
DELIMITER $$

DROP EVENT IF EXISTS delete_old_data $$
CREATE EVENT delete_old_data
ON SCHEDULE EVERY 5 MINUTE
STARTS CURRENT_TIMESTAMP
ON COMPLETION PRESERVE
DO
BEGIN
  DECLARE batch_patient INT DEFAULT 1;
  DECLARE batch_size INT DEFAULT 500;
  DECLARE day_keep INT DEFAULT 5;
  DECLARE minute_keep INT DEFAULT 20;
  SET @cutoff_minutes = day_keep * 24 * 60 + minute_keep;

  DELETE e
  FROM ttrend e
  JOIN (
    SELECT e.id AS id
    FROM ttrend e
    JOIN (
      SELECT pId, DATE_SUB(MAX(`timestamp`), INTERVAL @cutoff_minutes MINUTE) AS cutoff
      FROM ttrend
      GROUP BY pId
    ) t ON e.pId = t.pId
    WHERE e.`timestamp` < t.cutoff
    LIMIT batch_size
  ) AS tmp ON e.id = tmp.id;

  DELETE tes
  FROM trendeventsignal tes
  JOIN (
    SELECT id
    FROM trendeventsignal
    JOIN (
      SELECT pId, DATE_SUB(MAX(`timestamp`), INTERVAL @cutoff_minutes MINUTE) AS cutoff
      FROM trendeventsignal
      GROUP BY pId
    ) t2 ON trendeventsignal.pId = t2.pId
    WHERE trendeventsignal.timestamp < t2.cutoff
    LIMIT batch_size
  ) AS old_time ON tes.id = old_time.id;

  DELETE tes2
  FROM trendeventsignal tes2
  JOIN (
      SELECT id FROM (
          SELECT id,
                 ROW_NUMBER() OVER (PARTITION BY pId ORDER BY `timestamp` DESC) AS rn
          FROM trendeventsignal
      ) grouped
      WHERE grouped.rn > 100
  ) AS old_count ON tes2.id = old_count.id;

  -- raw ECG of ECG alarms (Maintenance > Export): same time window as the other tables ...
  DELETE ar
  FROM alarmrawecg ar
  JOIN (
    SELECT id
    FROM alarmrawecg
    JOIN (
      SELECT pId, DATE_SUB(MAX(`timestamp`), INTERVAL @cutoff_minutes MINUTE) AS cutoff
      FROM alarmrawecg
      GROUP BY pId
    ) t4 ON alarmrawecg.pId = t4.pId
    WHERE alarmrawecg.timestamp < t4.cutoff
    LIMIT batch_size
  ) AS old_raw_time ON ar.id = old_raw_time.id;

  -- ... plus a cap on the number of rows per patient (each row is ~130 s of raw ECG, up to a few hundred KB)
  DELETE ar2
  FROM alarmrawecg ar2
  JOIN (
      SELECT id FROM (
          SELECT id,
                 ROW_NUMBER() OVER (PARTITION BY pId ORDER BY `timestamp` DESC, id DESC) AS rn
          FROM alarmrawecg
      ) grouped_raw
      WHERE grouped_raw.rn > 200
  ) AS old_raw_count ON ar2.id = old_raw_count.id;

DELETE d
FROM disclosure d
JOIN (
  SELECT id
  FROM disclosure
  JOIN (
    SELECT pId, DATE_SUB(MAX(`timestamp`), INTERVAL @cutoff_minutes MINUTE) AS cutoff
    FROM disclosure
    GROUP BY pId
  ) t3 ON disclosure.pId = t3.pId
  WHERE disclosure.timestamp < t3.cutoff
  LIMIT batch_size
) AS old_disclosure ON d.id = old_disclosure.id;



-- حذف آروم بیماران حذف‌شده
DROP TEMPORARY TABLE IF EXISTS tmp_deleted_patients;

CREATE TEMPORARY TABLE tmp_deleted_patients
SELECT id
FROM patientsetting
WHERE isDelete IS NOT NULL
LIMIT batch_patient;
  
  -- ttrend
  DELETE FROM ttrend
  WHERE pId IN (SELECT id FROM tmp_deleted_patients)
  LIMIT batch_size;

  -- trendeventsignal
  DELETE FROM trendeventsignal
  WHERE pId IN (SELECT id FROM tmp_deleted_patients)
  LIMIT batch_size;

  -- alarmrawecg
  DELETE FROM alarmrawecg
  WHERE pId IN (SELECT id FROM tmp_deleted_patients)
  LIMIT batch_size;

  -- disclosure
  DELETE FROM disclosure
  WHERE pId IN (SELECT id FROM tmp_deleted_patients)
  LIMIT batch_size;

  -- اگر child ها خالی شدن
  DELETE FROM patientsetting
  WHERE id IN (SELECT id FROM tmp_deleted_patients);


END $$
DELIMITER ;
