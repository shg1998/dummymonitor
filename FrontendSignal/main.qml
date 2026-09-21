import QtCharts 2.15
import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.impl 2.15
import QtQuick.Dialogs 1.3
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15

import "qrc:/qml/scopeview"

ApplicationWindow {
    // id: window
    flags: Qt.FramelessWindowHint
    visibility: Window.FullScreen
    visible: true
    color: "#0C0C10"
    width: screen.width
    height: screen.height



    Init {
        id: initView
        anchors.fill:parent
        anchors.topMargin: parent.height * 0.15
        visible: !dsSignal.initialized
    }


    QScopeView {
        id: scopeViewID
    }

}
