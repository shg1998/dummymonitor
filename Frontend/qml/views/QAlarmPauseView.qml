import QtQuick 2.15
import QtQuick.Controls 2.15
import QtGraphicalEffects 1.15
import Bedside.Io.Qml 1.15
import QtQuick.Controls.impl 2.15

import "qrc:/qml/extra"
import "qrc:/qml/style"
import "qrc:/qml/models"
import "qrc:/qml/layout"
import "qrc:/setting"

Rectangle {
    id: root
    visible: false
    anchors.top: parent.top
    radius: 10
    color: "red"
    property string name
    property int buttonWidth: width * 0.8
    property int buttonHeight: height * 0.8


    IconLabel {
        id: pauseicon
        color: "transparent"            // پس‌زمینه‌ی خود label
        display: AbstractButton.IconOnly
        width: root.buttonWidth
        height: root.buttonHeight
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter

        // تنظیم تراز محتوای داخلی
      //  horizontalAlignment: Text.AlignHCenter
      //  verticalAlignment: Text.AlignVCenter

        // حذف padding پیش‌فرض (مقادیر رو بسته به نیاز تنظیم کن)
        leftPadding: -2
        rightPadding: 0
        topPadding: 5
        bottomPadding: 0
        spacing: 0

        icon.name: root.name
        icon.color: "white"             // اگر می‌خوای رنگ آیکون رو مشخص کنی
        icon.width: width * 0.7         // اندازه‌ی آیکون (اختیاری)
        icon.height: height * 0.7
        visible: true
    }

}
