import QtQuick
import Nemo
import Nemo.Controls
import Nemo.Dialogs

import WeatherInfo

import "../components"

Page {
    id: mainPage

    property variant settingsObject

    headerTools: HeaderToolsLayout {
        id: tools
        title: qsTr("Places")
        showBackButton: true;
        tools: [
            ToolButton {
                id: addPlaceButton
                iconSource: "image://theme/plus"
                onClicked: {
                    // The position search of the last time is over
                    addTextField.placeholderText = qsTr("Enter name of city")
                    addDialog.open()
                    addTextField.forceActiveFocus()
                }
            }
        ]

    }

    Rectangle {
        anchors.fill: parent;
        color: "transparent"
    }


    CustomDialog {
        id: addDialog
        inline: false
        icon: "image://theme/map-marked"
        iconColorized: true
        headingText: qsTr("Add place")
        visible: false;
        acceptText: qsTr("Ok")
        cancelText: qsTr("Cancel")
        acceptEnabled: addTextField.text.length >= 2
        content: [
            TextField {
                id: addTextField
                placeholderText: qsTr("Enter name of city");
                width: parent.width - gpsIcon.width - Theme.itemSpacingLarge
                onAccepted: {
                    addDialog.accepted();
                }
            },
            NemoIcon {
                id: gpsIcon
                anchors.right: parent.right;
                height: addTextField.height
                width: height
                source: "image://theme/satellite"
                color:  gpsIconMouse.pressed ? Theme.accentColor : Theme.textColor
                MouseArea {
                    id: gpsIconMouse
                    anchors.fill:parent;
                    onClicked: {
                        addTextField.text = ""
                        addTextField.placeholderText = qsTr("Trying to get position ...")
                        placesModel.searchByLocation()
                        addTextField.forceActiveFocus()
                    }
                }
            }

        ]

        onAccepted: {
            if (!settingsObject.hasCity(addTextField.text)) {
                settingsObject.places.insert(0, {city: addTextField.text, useGps: false})
            }
            settingsObject.selectedCity = addTextField.text
            addDialog.close()
        }
        onCanceled: {
            addDialog.close()
        }

    }

    Connections {
        target: placesModel
        function onGeoCityReady(city) {
            addTextField.text = city
        }
    }

    ListView {
        id: placesList
        anchors.fill: parent;
        model: settingsObject.places
        delegate: ListViewItemWithActions {
            id: placeItem
            label: city;
            icon: useGps ? "image://theme/satellite" : "image://theme/map-marker-alt"
            showNext: true
            actions:[
                ActionButton {
                    iconSource: "image://theme/trash"
                    visible: !useGps
                    onClicked: {
                        settingsObject.places.remove(index)
                    }
                }
            ]
            onClicked: {
                settingsObject.select(model);
                window.pageStack.pop();
            }

        }

    }
}
