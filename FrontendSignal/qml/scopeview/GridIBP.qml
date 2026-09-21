import QtQuick 2.15
import QtCharts 2.15

Item {
    id: root
    required property ChartView chartRef

    property int scaleHeight: 100
    property int offsetY: 0




    property string txtHScale1: "HScale1"
    property string txtHScale2: "HScale2"
    property string txtMScale1: "MScale1"
    property string txtMScale2: "MScale2"
    property string txtLScale1: "LScale1"
    property string txtLScale2: "LScale2"

    onScaleHeightChanged: canvas.requestPaint()
    onTxtHScale1Changed: canvas.requestPaint()
    onTxtHScale2Changed: canvas.requestPaint()
    onTxtMScale1Changed: canvas.requestPaint()
    onTxtMScale2Changed: canvas.requestPaint()
    onTxtLScale1Changed: canvas.requestPaint()
    onTxtLScale2Changed: canvas.requestPaint()

    anchors.fill: parent

    Canvas {
        id: canvas
        anchors.fill: parent
        onPaint: {
            //   console.log("scaleHeight: "+scaleHeight)
            //    console.log("ibp1Setting: "+dsSignal.ibp1Setting.highScale)
            const ctx = getContext("2d")
            ctx.clearRect(0,0,width,height)

            ctx.setLineDash([10,5])
            ctx.lineWidth   = 1
            ctx.strokeStyle = "lightgray"
            ctx.font        = "14px sans-serif"
            ctx.fillStyle   = "gray"

            const startX = 100
            const endX   = 1300
            const sh = root.scaleHeight / 2
            const labels = [
                             { top: root.txtHScale1, bottom: root.txtHScale2, y: 2 * sh + root.offsetY },
                             { top: root.txtMScale1, bottom: root.txtMScale2, y: 1 * sh + root.offsetY},
                             { top: root.txtLScale1, bottom: root.txtLScale2, y: 1 + root.offsetY}
                         ]
            const ox = 5, oy = 4

            for (let i = 0; i < labels.length; i++) {
                const item = labels[i]
                const p0 = root.chartRef.mapToPosition(Qt.point(startX, item.y), root.chartRef.plotArea)
                const p1 = root.chartRef.mapToPosition(Qt.point(endX,   item.y), root.chartRef.plotArea)

                ctx.beginPath()
                ctx.moveTo(p0.x, p0.y); ctx.lineTo(p1.x, p1.y); ctx.stroke()

                const w = ctx.measureText(item.top).width
                if (i === 0) {
                    // 🔹 فقط برای خط بالا (txtHScale)
                    ctx.fillText(item.top, p0.x - w - ox, p0.y + oy + 10)
                    ctx.fillText(item.bottom, p1.x + ox, p1.y + oy + 10)
                } else {
                    // 🔹 بقیه مثل قبل بالای خط
                    ctx.fillText(item.top, p0.x - w - ox, p0.y - oy)
                    ctx.fillText(item.bottom, p1.x + ox, p1.y - oy)
                }
            }
        }
    }
}
