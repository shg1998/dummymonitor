import QtQuick 2.15
import QtQuick.Controls 2.15

Page {
  //  antialiasing: true
    Behavior on scale {
        ScaleAnimator {
            duration: 200
        }
    }
    background: Rectangle {
   //     antialiasing: true
        color: "transparent"
        radius: 10
    }
}
