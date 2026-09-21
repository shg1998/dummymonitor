import QtQuick 2.15

Text {
    property bool anton: font.family === QConst.T_FONT_ANTON

    text: qsTr("custom text")+ mytrans.emptyString
    color: "white"
    font.letterSpacing: 1.2
    font.pixelSize: 22
    font.bold: true
    font.family: QConst.T_FONT_DEFAULT

   font.weight: anton ? Font.Light : Font.Bold
}
