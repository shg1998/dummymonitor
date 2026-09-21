import QtQuick 2.15

DragHandler {
    id: drag
    // فقط وقتی دقیقاً ۲ انگشت باشد فعال شود:
    minimumPointCount: 2
    maximumPointCount: 2

    target: null

    property bool swipeHandled: false
    readonly property real threshold: 50

    onTranslationChanged:{
        if (swipeHandled)
            return

        if (Math.abs(translation.x) > threshold) {
            swipeHandled = true
            if (translation.x < 0 && swipeView.currentIndex < swipeView.count - 1)
                swipeView.currentIndex++
            else if (translation.x > 0 && swipeView.currentIndex > 0)
                swipeView.currentIndex--
        }
    }
    onActiveChanged: {
        if (!active)
            swipeHandled = false
    }
}

