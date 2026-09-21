function dropFromList(array, index) {

    if (index > -1) {
        // only splice array when item is found
        array.splice(index, 1) // 2nd parameter means remove one item only

        return array
    }
}

function addZeroPoint(number) {
    return "%1.0".arg(String(number))
}

function hasDecimalPoint(number) {

    return number.toString().match(/\./g) ? true : false
}

function padTo2Digits(num, decimal = 2) {
    return num.toString().padStart(decimal, '0')
}

function timeToString(timestamp) {
    return timestamp.toLocaleTimeString(Qt.locale(),
                                        Locale.LongFormat).split(" ")[0]
}

function dateToString(timestamp) {
    return timestamp.toLocaleDateString(Qt.locale(),
                                        "dddd, MMMM, yyyy").split(",")
}

function fRound(number, decimal = 1) {
    return number.toFixed(decimal)
}

function replace(enum_list, index, value) {
    enum_list[index] = value
    return enum_list
}

function getFormattedDateTime(format) {
    const date = new Date()

    const year = date.getFullYear().toString().padStart(4, "0")
    const month = (date.getMonth() + 1).toString().padStart(2, "0")
    const day = date.getDate().toString().padStart(2, "0")
    const hours = date.getHours().toString().padStart(2, "0")
    const minutes = date.getMinutes().toString().padStart(2, "0")
    const seconds = date.getSeconds().toString().padStart(2, "0")

    // Build the formatted string based on the input format
    let formattedDateTime = ""

    if (format.includes("YYYY")) {
        formattedDateTime += year
        formattedDateTime += "/ "
    }
    if (format.includes("MM")) {
        formattedDateTime += month
        formattedDateTime += "/ "
    }
    if (format.includes("DD")) {
        formattedDateTime += day
        formattedDateTime += "\n"
    }
    if (format.includes("hh")) {
        formattedDateTime += hours % 12 || 12
        formattedDateTime += ":"
    }
    if (format.includes("HH")) {
        formattedDateTime += hours
        formattedDateTime += ":"
    }
    if (format.includes("mm")) {
        formattedDateTime += minutes
        formattedDateTime += ":"
    }
    if (format.includes("ss")) {
        formattedDateTime += seconds
        formattedDateTime += " "
    }
    if (format.includes("A"))
        formattedDateTime += hours >= 12 ? "PM" : "AM"

    return formattedDateTime
}
function findIndexOf(model, predicate) {
    for (var i = 0; i < model.count; ++i) {
        if (predicate(model.get(i))) {
            return i;
        }
    }
    return -1;
}
