import QtQuick 2.15
Item {
    id: root
    property bool isOnline: true
    Rectangle {
        id: statusIndicator
        width: 20
        height: 20
        radius: width / 2
        color: isOnline ? "green" : "red"



        // انیمیشن چشمک‌زن نرم
        SequentialAnimation {
            running: root.visible
            loops: Animation.Infinite // اجرای دائمی

            NumberAnimation {
                target: statusIndicator
                property: "opacity"
                from: 1.0
                to: 0.5
                duration: 700 // تغییر در ۷۰۰ میلی‌ثانیه
                easing.type: Easing.InOutQuad
            }
            NumberAnimation {
                target: statusIndicator
                property: "opacity"
                from: 0.5
                to: 1.0
                duration: 700
                easing.type: Easing.InOutQuad
            }
        }


    }


}
