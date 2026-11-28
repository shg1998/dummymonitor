import Bedside.Io.Extra 1.15
import QSetting 1.0
import QtQuick 2.15
import QtQuick.Controls 2.15
import "qrc:/qml/layout"

import "qrc:/qml/pages"
import "qrc:/qml/extra"
import "qrc:/qml/models"
import "qrc:/setting"

SwipeView {
    id: swipeView
    anchors.fill: parent
    interactive: false
    clip: true
    //antialiasing: true
    currentIndex: 0

    property bool _asynchronous: true
    property bool pagesLoaded: false
    property bool _refreshing: false
    property int lastValidPage: Enumerations.PAGE_NORMAL
    readonly property int savedPageAtStart: SettingsManager.getValue("page/currentPage",Enumerations.PAGE_NORMAL,Enumerations.QSETTING_TYPE_INT,"Page")
    // صفحه ذخیره‌شده (یا NORMAL / مقدار نامعتبر) نمایش داده شده است
    property bool savedPageRestored: savedPageAtStart < Enumerations.PAGE_FULL_PARAMETER
                                     || savedPageAtStart > Enumerations.PAGE_ECG_FULLSCREEN

    Component.onCompleted: {
        QDeviceProperty.currentPage = swipeView.currentIndex = Enumerations.PAGE_NORMAL

       // preloadTimer.start()
    }

    onPagesLoadedChanged: {
        if (pagesLoaded) {
            dsDevice.startupMark("QPageView all pages loaded")
            // startup diagnostics (BEDUI_CENSUS / BEDUI_SAMPLE): object census of the finished UI
            if (dsDevice.censusEnabled())
                Qt.callLater(function() { window.runStartupCensus() })
        }
    }

    function censusPages() {
        dsDevice.startupCensus("page NORMAL", [normalLoader.item])
        dsDevice.startupCensus("page FULL_PARAMETER", [fullParameterLoader.item])
        dsDevice.startupCensus("page BIG_NUMERIC", [bigNumericLoader.item])
        dsDevice.startupCensus("page ECG_FULLSCREEN", [ecgLoader.item])
    }

    onCurrentIndexChanged: {

        if (!isPageReady(currentIndex)) {


                modal.loading = true

                if (!modal.visible)
                    modal.open()

                // جلوگیری از رفتن واقعی به صفحه
                Qt.callLater(function() {
                    swipeView.currentIndex = lastValidPage
                })

                return
            }

            if(QDeviceProperty.currentPage !== currentIndex){

                lastValidPage = currentIndex

                dsDevice.resetSignal()
                QDeviceProperty.currentPage = currentIndex

                modal.loading = false
                modal.open()
            }


    }
    Connections {
        target: QDeviceProperty
        function onCurrentPageChanged() {
            if (!_refreshing)
                swipeView.currentIndex = QDeviceProperty.currentPage
        }
    }

    // The Normal page is built at once only when it is the page to show first. When another page was the saved one,
    // Normal is built with the other pages after the UI is revealed (preloadOtherPages): that page is then the only
    // one built before the reveal.
    readonly property bool normalWanted: savedPageAtStart < Enumerations.PAGE_FULL_PARAMETER
                                         || savedPageAtStart > Enumerations.PAGE_ECG_FULLSCREEN

    function pageLoader(page) {
        switch (page) {
        case Enumerations.PAGE_NORMAL:         return normalLoader
        case Enumerations.PAGE_FULL_PARAMETER: return fullParameterLoader
        case Enumerations.PAGE_BIG_NUMERIC:    return bigNumericLoader
        case Enumerations.PAGE_ECG_FULLSCREEN: return ecgLoader
        }
        return null
    }

    function isPageReady(page) {
        var loader = pageLoader(page)
        return loader !== null && loader.status === Loader.Ready
    }

    function handlePageLoaderStatus() {
        if (!savedPageRestored) {
            var loader = pageLoader(savedPageAtStart)
            if (loader.status === Loader.Ready)
                Qt.callLater(restoreSavedPage)
            else if (loader.status === Loader.Error)
                savedPageRestored = true
        }
        checkAllLoaded()
    }

    function checkAllLoaded() {
        if (pagesLoaded) return

        if(dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3){
            if (normalLoader.status === Loader.Ready &&
                    fullParameterLoader.status === Loader.Ready &&
                    bigNumericLoader.status === Loader.Ready
                    ) {
                _asynchronous = false
                pagesLoaded = true
                modal.loading = false
            }
        }else{
            if (normalLoader.status === Loader.Ready &&
                    fullParameterLoader.status === Loader.Ready &&
                    bigNumericLoader.status === Loader.Ready &&
                    ecgLoader.status === Loader.Ready
                    ) {
                _asynchronous = false
                pagesLoaded = true
                modal.loading = false
            }
        }
    }

    // بازگرداندن آخرین صفحه‌ای که کاربر قبل از خاموش شدن/بسته شدن برنامه روی آن بود.
    // صفحه ذخیره‌شده به صورت synchronous و قبل از بقیه لود می‌شود، پس منتظر لود همه صفحات نمی‌مانیم
    function restoreSavedPage() {
        if (savedPageRestored) return
        var savedPage = SettingsManager.getValue("page/currentPage",Enumerations.PAGE_NORMAL,Enumerations.QSETTING_TYPE_INT,"Page")
        if (isPageReady(savedPage) && savedPage !== QDeviceProperty.currentPage) {
            lastValidPage = savedPage
            QDeviceProperty.currentPage = savedPage
        }
        savedPageRestored = true
    }

    // currentPage را دوباره emit می‌کند تا صفحه فعلی ابعاد layout را به بک‌اند بفرستد (بدون جابه‌جایی صفحه)
    function refreshCurrentPage() {
        var page = QDeviceProperty.currentPage
        _refreshing = true
        QDeviceProperty.currentPage = (page === Enumerations.PAGE_NORMAL) ? Enumerations.PAGE_FULL_PARAMETER
                                                                          : Enumerations.PAGE_NORMAL
        _refreshing = false
        QDeviceProperty.currentPage = page
    }

    // The pages other than the saved one are built when preloadOtherPages becomes true (main.qml sets it when the UI
    // is revealed and the menu is built), ONE AT A TIME, in page order: the next page starts when the previous one is
    // ready (or failed). Built right after the window was created, their bindings took most of the event loop
    // between the first frame and the reveal and delayed the replica handshake and `initialize`; built all at once
    // after the reveal they slowed the menu down (it finished after about 6 s instead of about 4 s).
    // The page that was open at the last shutdown is still built at once (restoreSavedPage needs it).
    property bool preloadOtherPages: false

    function pageSettled(page) {
        var loader = pageLoader(page)
        return loader === null || loader.status === Loader.Ready || loader.status === Loader.Error
    }

    // true when `page` may be built now: background loading has started and every earlier page (that is not the
    // saved one, which is built at once) is settled. The bindings of the loaders call this, so the chain follows the
    // statuses of the loaders by itself.
    function canLoadInBackground(page) {
        if (!preloadOtherPages)
            return false
        for (var p = Enumerations.PAGE_NORMAL; p < page; ++p) {
            if (p !== savedPageAtStart && !pageSettled(p))
                return false
        }
        return true
    }

    PageLayout {
        clip: true
        Loader {
            id: normalLoader
            anchors.fill: parent
            active: swipeView.normalWanted || swipeView.canLoadInBackground(Enumerations.PAGE_NORMAL)
            asynchronous: swipeView._asynchronous && !swipeView.normalWanted
            sourceComponent: Normal {
                announceChartArea: swipeView.normalWanted
            }
            onStatusChanged: swipeView.handlePageLoaderStatus()
        }
    }
    Loader {
        id: fullParameterLoader
        active: savedPageAtStart === Enumerations.PAGE_FULL_PARAMETER
                || canLoadInBackground(Enumerations.PAGE_FULL_PARAMETER)
        asynchronous: _asynchronous && savedPageAtStart !== Enumerations.PAGE_FULL_PARAMETER
        sourceComponent: PageLayout {
            clip: true
            FullParameter {}
        }
        onStatusChanged: handlePageLoaderStatus()
    }

    Loader {
        id: bigNumericLoader
        active: savedPageAtStart === Enumerations.PAGE_BIG_NUMERIC
                || canLoadInBackground(Enumerations.PAGE_BIG_NUMERIC)
        asynchronous: _asynchronous && savedPageAtStart !== Enumerations.PAGE_BIG_NUMERIC
        sourceComponent: PageLayout {
            clip: true
            BigNumeric {}
        }
        onStatusChanged: handlePageLoaderStatus()
    }

    Loader {
        id: ecgLoader
        active: savedPageAtStart === Enumerations.PAGE_ECG_FULLSCREEN
                || canLoadInBackground(Enumerations.PAGE_ECG_FULLSCREEN)
        asynchronous: _asynchronous && savedPageAtStart !== Enumerations.PAGE_ECG_FULLSCREEN
        sourceComponent: PageLayout {
            clip: true
            EcgFullScreen {}
        }
        onStatusChanged: handlePageLoaderStatus()
    }

    QPagetitleView {
        id: modal
        model: modelList
        ListModel {
            id: modelList
            ListElement { page: "NORMAL" }
            ListElement { page: "FULL PARAMETER" }
            ListElement { page: "BIG NUMERIC" }
            ListElement { page: "ECG FULLSCREEN" }
        }
    }

}
