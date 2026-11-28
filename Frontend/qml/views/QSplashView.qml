import QtQuick 2.15


Item {
    id: root

    property string logoSource: "qrc:/icons/iconpack/about/company-logo.svg"
    property string slogan: "WE MONITOR LIFE"
    property string statusText: "Starting up"
    property color accent: "#2DD4BF"
    property bool running: visible

    // ساعت دیواری (ms since epoch). تمام حرکت‌ها تابعی از آن‌اند (نه از زمان شروع انیمیشن)،
    // با همان فرمول‌های splash داخل WaveEngine (BedUIS)، تا هنگام جابجایی بین دو پنجره هم‌فاز بمانند.
    property real t: Date.now()

    Timer {
        interval: 16
        repeat: true
        running: root.running
        onTriggered: root.t = Date.now()
    }

    function easeInOutQuad(x) {
        return x < 0.5 ? 2 * x * x : 1 - Math.pow(-2 * x + 2, 2) / 2
    }

    // ضریب مقیاس نسبت به 1920x1080
    readonly property real u: Math.max(0.5, Math.min(width / 1920, height / 1080))

    // ─── پس‌زمینه ─────────────────────────────────────────────────────────
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#0C0C10" }
            GradientStop { position: 1.0; color: "#0B1220" }
        }
    }

    // هاله‌ی نرم پشت لوگو (تنفس)
    Rectangle {
        id: halo
        width: 620 * root.u
        height: width
        radius: width / 2
        anchors.centerIn: stack
        anchors.verticalCenterOffset: (150 - 272) * root.u
        color: root.accent
        opacity: 0.065 + 0.025 * Math.sin(2 * Math.PI * (root.t % 3600) / 3600)
    }

    // ─── محتوا ────────────────────────────────────────────────────────────
    Item {
        id: stack
        width: root.width
        height: 544 * root.u
        anchors.centerIn: parent

        // حلقه + لوگو
        Item {
            id: ringBox
            width: 300 * root.u
            height: width
            anchors.horizontalCenter: parent.horizontalCenter
            y: 0

            Canvas {
                id: ring
                anchors.fill: parent
                transformOrigin: Item.Center
                rotation: 360 * (root.t % 2600) / 2600

                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()

                onPaint: {
                    var ctx = getContext("2d")
                    ctx.reset()
                    if (width <= 0)
                        return
                    var cx = width / 2
                    var cy = height / 2
                    var r = width / 2 - 8 * root.u
                    ctx.lineCap = "round"

                    // حلقه‌ی کم‌رنگ زیرین
                    ctx.beginPath()
                    ctx.arc(cx, cy, r, 0, 2 * Math.PI)
                    ctx.lineWidth = 2 * root.u
                    ctx.strokeStyle = Qt.rgba(1, 1, 1, 0.07)
                    ctx.stroke()

                    // دنباله‌ی دنباله‌دار (comet) به‌صورت ۷۲ قطعه با شفافیت و ضخامت افزایشی
                    var segs = 72
                    var span = Math.PI * 1.25
                    for (var i = 0; i < segs; ++i) {
                        var t = (i + 1) / segs
                        var a0 = -span + i * span / segs
                        var a1 = -span + (i + 1) * span / segs + 0.012
                        ctx.beginPath()
                        ctx.arc(cx, cy, r, a0, a1)
                        ctx.lineWidth = (1.5 + 4.5 * t) * root.u
                        ctx.strokeStyle = Qt.rgba(root.accent.r, root.accent.g, root.accent.b, t * t)
                        ctx.stroke()
                    }

                    // سر دنباله
                    ctx.beginPath()
                    ctx.arc(cx + r, cy, 5.5 * root.u, 0, 2 * Math.PI)
                    ctx.fillStyle = "#FFFFFF"
                    ctx.fill()
                }

            }

            Item {
                id: logoBox
                width: 172 * root.u
                height: width
                anchors.centerIn: parent

                scale: 1.025 - 0.025 * Math.cos(2 * Math.PI * (root.t % 2200) / 2200)

                Image {
                    id: logoImage
                    anchors.fill: parent
                    source: root.logoSource
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                    mipmap: true
                    asynchronous: false
                    sourceSize.width: 512
                    sourceSize.height: 512
                    visible: status === Image.Ready
                }

                Canvas {
                    id: fallbackMark
                    anchors.fill: parent
                    visible: logoImage.status !== Image.Ready

                    onWidthChanged: requestPaint()
                    onHeightChanged: requestPaint()

                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.reset()
                        if (width <= 0)
                            return
                        var s = width / 512
                        ctx.scale(s, s)

                        var g = ctx.createLinearGradient(0, 0, 512, 512)
                        g.addColorStop(0, "#5EEAD4")
                        g.addColorStop(1, "#0EA5E9")

                        ctx.lineJoin = "round"
                        ctx.lineCap = "round"

                        ctx.beginPath()
                        ctx.moveTo(256, 440)
                        ctx.bezierCurveTo(120, 330, 60, 262, 60, 182)
                        ctx.bezierCurveTo(60, 128, 102, 90, 154, 90)
                        ctx.bezierCurveTo(194, 90, 232, 112, 256, 150)
                        ctx.bezierCurveTo(280, 112, 318, 90, 358, 90)
                        ctx.bezierCurveTo(410, 90, 452, 128, 452, 182)
                        ctx.bezierCurveTo(452, 262, 392, 330, 256, 440)
                        ctx.closePath()
                        ctx.lineWidth = 26
                        ctx.strokeStyle = g
                        ctx.stroke()

                        ctx.beginPath()
                        ctx.moveTo(96, 258)
                        ctx.lineTo(190, 258)
                        ctx.lineTo(222, 190)
                        ctx.lineTo(266, 344)
                        ctx.lineTo(306, 226)
                        ctx.lineTo(326, 258)
                        ctx.lineTo(416, 258)
                        ctx.lineWidth = 20
                        ctx.strokeStyle = "#FFFFFF"
                        ctx.stroke()
                    }
                }
            }
        }

        Row {
            id: sloganRow
            anchors.horizontalCenter: parent.horizontalCenter
            y: 336 * root.u
            spacing: 28 * root.u

            Rectangle {
                width: 96 * root.u
                height: Math.max(1, 2 * root.u)
                anchors.verticalCenter: parent.verticalCenter
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0.0; color: "transparent" }
                    GradientStop { position: 1.0; color: root.accent }
                }
            }

            Text {
                text: root.slogan
                color: "#E8F1F8"
                font.family: "Ubuntu Condensed"
                font.pixelSize: Math.round(36 * root.u)
                font.letterSpacing: 9 * root.u
                anchors.verticalCenter: parent.verticalCenter
            }

            Rectangle {
                width: 96 * root.u
                height: Math.max(1, 2 * root.u)
                anchors.verticalCenter: parent.verticalCenter
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0.0; color: root.accent }
                    GradientStop { position: 1.0; color: "transparent" }
                }
            }
        }

        Item {
            id: traceBox
            width: 440 * root.u
            height: 76 * root.u
            anchors.horizontalCenter: parent.horizontalCenter
            y: 420 * root.u

            Canvas {
                id: traceDim
                anchors.fill: parent
                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()
                onPaint: root.drawTrace(traceDim, Qt.rgba(root.accent.r, root.accent.g, root.accent.b, 0.22), 2.5 * root.u, false)
            }

            // فاز جاروب: ۰..۱۹۰۰ حرکت، ۱۹۰۰..۲۱۵۰ مکث، ۲۱۵۰..۲۵۰۰ محو شدن
            readonly property real sweepPhase: root.t % 2500

            Item {
                id: sweepClip
                height: parent.height
                width: traceBox.sweepPhase < 1900
                       ? traceBox.width * root.easeInOutQuad(traceBox.sweepPhase / 1900)
                       : (traceBox.sweepPhase < 2500 ? traceBox.width : 0)
                opacity: traceBox.sweepPhase < 2150 ? 1 : Math.max(0, 1 - (traceBox.sweepPhase - 2150) / 350)
                clip: true

                Canvas {
                    id: traceBright
                    width: traceBox.width
                    height: traceBox.height
                    onWidthChanged: requestPaint()
                    onHeightChanged: requestPaint()
                    onPaint: root.drawTrace(traceBright, root.accent, 3 * root.u, true)
                }
            }

            Rectangle {
                width: 10 * root.u
                height: traceBox.height
                x: sweepClip.width - width / 2
                radius: width / 2
                color: root.accent
                opacity: (sweepClip.width > 2 && sweepClip.width < traceBox.width - 2) ? 0.18 : 0
            }
            Rectangle {
                width: Math.max(2, 3 * root.u)
                height: traceBox.height * 0.92
                x: sweepClip.width - width / 2
                anchors.verticalCenter: parent.verticalCenter
                radius: width / 2
                color: "#FFFFFF"
                opacity: (sweepClip.width > 2 && sweepClip.width < traceBox.width - 2) ? 0.9 : 0
            }

        }

        Text {
            id: statusLabel
            anchors.horizontalCenter: parent.horizontalCenter
            y: 518 * root.u
            readonly property int dots: Math.floor(root.t / 420) % 4
            text: root.statusText + new Array(dots + 1).join(".")
            color: "#7C8A99"
            font.family: "Ubuntu Condensed"
            font.pixelSize: Math.round(20 * root.u)
            font.letterSpacing: 3 * root.u
        }
    }

    function drawTrace(canvas, col, lineW, glow) {
        var ctx = canvas.getContext("2d")
        ctx.reset()
        var w = canvas.width
        var h = canvas.height
        if (w <= 0 || h <= 0)
            return

        var beat = [[0, 0], [0.18, 0], [0.21, -0.08], [0.23, -0.14], [0.25, -0.14], [0.27, -0.08], [0.30, 0], [0.38, 0], [0.41, 0.12], [0.44, -1], [0.47, 0.25], [0.52, 0], [0.58, 0], [0.61, -0.10], [0.64, -0.20], [0.66, -0.20], [0.69, -0.10], [0.72, 0], [1, 0]]
        var mid = h * 0.58
        var amp = h * 0.42

        ctx.lineWidth = lineW
        ctx.lineJoin = "round"
        ctx.lineCap = "round"
        ctx.strokeStyle = col
        if (glow) {
            ctx.shadowColor = col
            ctx.shadowBlur = 12 * root.u
        }

        ctx.beginPath()
        for (var b = 0; b < 2; ++b) {
            for (var i = 0; i < beat.length; ++i) {
                var x = (b + beat[i][0]) / 2 * w
                var y = mid + beat[i][1] * amp
                if (b === 0 && i === 0)
                    ctx.moveTo(x, y)
                else
                    ctx.lineTo(x, y)
            }
        }
        ctx.stroke()
    }
}
