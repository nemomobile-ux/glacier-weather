import QtQuick

// Keeps the values in the object stored, which all instances share
QtObject {
    function value(key, defaultValue) {
        return key in Stored.values ? Stored.values[key] : defaultValue
    }
    function setValue(key, value) {
        Stored.values[key] = value
    }
}
