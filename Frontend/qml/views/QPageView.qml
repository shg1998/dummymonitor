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
    property int lastValidPage: Enumerations.PAGE_NORMAL
    readonly property int savedPageAtStart: SettingsManager.getValue("page/currentPage",Enumerations.PAGE_NORMAL,Enumerations.QSETTING_TYPE_INT,"Page")

    Component.onCompleted: {
        QDeviceProperty.currentPage = swipeView.currentIndex = Enumerations.PAGE_NORMAL

       // preloadTimer.start()
    }

    onCurrentIndexChanged: {

        if (!pagesLoaded) {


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
            swipeView.currentIndex = QDeviceProperty.currentPage
        }
    }

    function checkAllLoaded() {
        if (pagesLoaded) return

        if(dsEcg.ecgSetting.wire === Enumerations.ECG_WIRE_3){
            if (fullParameterLoader.status === Loader.Ready &&
                    bigNumericLoader.status === Loader.Ready
                    ) {
                _asynchronous = false
                pagesLoaded = true
                modal.loading = false
                restoreSavedPage()
            }
        }else{
            if (fullParameterLoader.status === Loader.Ready &&
                    bigNumericLoader.status === Loader.Ready &&
                    ecgLoader.status === Loader.Ready
                    ) {
                _asynchronous = false
                pagesLoaded = true
                modal.loading = false
                restoreSavedPage()
            }
        }
    }

    // بازگرداندن آخرین صفحه‌ای که کاربر قبل از خاموش شدن/بسته شدن برنامه روی آن بود
    function restoreSavedPage() {
        var savedPage = SettingsManager.getValue("page/currentPage",Enumerations.PAGE_NORMAL,Enumerations.QSETTING_TYPE_INT,"Page")
        if (savedPage !== QDeviceProperty.currentPage)
            QDeviceProperty.currentPage = savedPage
    }

    PageLayout {
        clip: true
        Normal {}
        Component.onCompleted: {
            fullParameterLoader.active = true
            bigNumericLoader.active    = true
            ecgLoader.active           = true
        }
    }
    Loader {
        id: fullParameterLoader
        active: false
        asynchronous: _asynchronous
        sourceComponent: PageLayout {
            clip: true
            FullParameter {}
        }
        onStatusChanged: checkAllLoaded()
    }

    Loader {
        id: bigNumericLoader
        active: false
        asynchronous: _asynchronous
        sourceComponent: PageLayout {
            clip: true
            BigNumeric {}
        }
        onStatusChanged: checkAllLoaded()
    }

    Loader {
        id: ecgLoader
        active: false
        asynchronous: _asynchronous
        sourceComponent: PageLayout {
            clip: true
            EcgFullScreen {}
        }
        onStatusChanged: checkAllLoaded()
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
