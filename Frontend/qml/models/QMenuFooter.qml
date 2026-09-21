import QtQuick 2.15

Row {
    id: footerRow
    width: parent.width
    height: parent.height
   // antialiasing: true
    anchors.left: parent.left
    anchors.leftMargin: 10
    spacing: 10
    layoutDirection: Qt.LeftToRight

   
    function relayout() {
        var s = spacing
        spacing = s + 1
        spacing = s
    }

    function fixOverlap() {
        var items = []
        for (var i = 0; i < children.length; ++i) {
            var c = children[i]
            if (c.visible && c.width > 0)
                items.push(c)
        }
        if (items.length < 2)
            return

        var overlap = false
        for (var a = 0; a < items.length && !overlap; ++a) {
            for (var b = a + 1; b < items.length; ++b) {
                var minW = Math.min(items[a].width, items[b].width)
                if (Math.abs(items[a].x - items[b].x) < minW / 2) {
                    overlap = true
                    break
                }
            }
        }
        if (!overlap)
            return

        var x = 0
        for (var k = 0; k < items.length; ++k) {
            items[k].x = x
            x += items[k].width + spacing
        }
    }

    onChildrenChanged: Qt.callLater(function() {
        relayout()
        fixOverlap()
    })

    Timer {
        interval: 400
        repeat: true
        running: footerRow.visible && footerRow.children.length > 1
        onTriggered: footerRow.fixOverlap()
    }
}
