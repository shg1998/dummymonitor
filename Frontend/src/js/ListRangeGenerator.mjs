WorkerScript.onMessage = function (message) {
    var rangelist = Array(Math.ceil(
                              (message.max - message.min) / message.step)).fill(
                message.min).map((x, y) => x + y * message.step)

    WorkerScript.sendMessage({
                                 "model": rangelist
                             })
}
