import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 800
    height: 600

    Canvas {
        id: chartCanvas
        width: parent.width
        height: parent.height
        onPaint: {
            var ctx = chartCanvas.getContext('2d')
            ctx.clearRect(0, 0, width, height)

            if (data.length === 0)
                return

            ctx.strokeStyle = "blue"
            ctx.beginPath()
            for (var i = 0; i < data.length; ++i) {
                let x = (i / data.length) * width
                let y = height - (data[i][0] / 160) * height

                if (i === 0) {
                    ctx.moveTo(x, y)
                } else {
                    ctx.lineTo(x, y)
                }
            }
            ctx.stroke()
        }
    }

    Connections {
        target: dsEcg
        function onSTBufferUpdated(data) {
            chartCanvas.data = data
            chartCanvas.requestPaint()
        }
    }
}
