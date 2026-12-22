import QtQuick
import Nemo
import Nemo.Controls

import "../components"

Page {
    id: mainPage

    headerTools: HeaderToolsLayout {
        id: tools
        title: qsTr("Weather")

        tools: [
            // Opens the drawer with the units, which a tap on the header opens too
            ToolButton {
                id: unitsButton
                iconSource: "image://theme/thermometer-half"
                active: window.isUiPortrait ? window.header.y !== window.header.closedY
                                            : window.header.x !== window.header.closedX
                onClicked: window.header.slideDrawerTo(active ? window.header.closedCoord : 0)
            },
            ToolButton {
                id: placesButton
                iconSource: "image://theme/map"
                onClicked: {
                    window.pageStack.push(Qt.resolvedUrl("PlacesPage.qml"), {settingsObject: settings})
                }
            }
        ]
        // The units, in the drawer that a tap on the header opens
        drawerLevels: [
            Item {
                width: temperatureUnits.width + 2 * Theme.itemSpacingMedium
                height: Theme.itemHeightLarge
                ButtonRow {
                    id: temperatureUnits
                    anchors.centerIn: parent
                    currentIndex: settings.temperatureUnits
                    model: settings.temperatureUnitsOptions
                    onCurrentIndexChanged: settings.temperatureUnits = currentIndex
                }
            },
            Item {
                width: windUnits.width + 2 * Theme.itemSpacingMedium
                height: Theme.itemHeightLarge
                ButtonRow {
                    id: windUnits
                    anchors.centerIn: parent
                    currentIndex: settings.windUnits
                    model: settings.speedUnitsOptions
                    onCurrentIndexChanged: settings.windUnits = currentIndex
                }
            }
        ]
    }

    Item {
        id: main
        anchors.fill: parent

        Spinner {
            id: spinner
            width: Theme.itemHeightHuge
            height: Theme.itemHeightHuge
            enabled: !weatherModel.hasValidWeather
            anchors.centerIn: parent
        }

        Label {
            width: parent.width - 2 * Theme.itemSpacingLarge
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: spinner.bottom
            anchors.topMargin: Theme.itemSpacingLarge
            visible: weatherModel.city === ""
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: qsTr("Waiting for the position. You can also choose a place.")
        }

        Column {
            spacing: Theme.itemSpacingExtraSmall
            visible: weatherModel.hasValidWeather

            anchors {
                fill: parent
                margins: Theme.itemSpacingExtraSmall
            }

            Item {
                width: parent.width
                height: Theme.itemHeightHuge

                Text {
                    text: (weatherModel.hasValidWeather ? weatherModel.city : qsTr("Search location"))
                    anchors.fill: parent
                    anchors.margins: Theme.itemSpacingLarge

                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    color: Theme.textColor
                    font.pixelSize: Theme.fontSizeExtraLarge

                }

                MouseArea {
                    id: placeNameMouse
                    anchors.fill: parent
                    onClicked: {
                        settings.selectNextPlace()
                    }
                }
            }

            BigForecastIcon {
                id: current

                width: main.width -12

                height: 2 * (main.height - Theme.itemHeightHuge ) / 3 - 10

                weatherIcon: weatherModel.hasValidWeather ? weatherModel.get(0).weatherIcon : "01d"
                temperatureMin: weatherModel.hasValidWeather ? weatherModel.get(0).temperatureMin : 0
                temperatureMax: weatherModel.hasValidWeather ? weatherModel.get(0).temperatureMax : 0
                windDirection: (weatherModel.hasValidWeather ? weatherModel.get(0).windDirection : 0)
                windSpeed: (weatherModel.hasValidWeather ?  weatherModel.get(0).windSpeed : 0)
                bottomText: (weatherModel.hasValidWeather ? weatherModel.get(0).weatherDescription : qsTr("No weather data"))

                pressed: bigForecastIconMouse.pressed

                MouseArea {
                    id: bigForecastIconMouse;
                    anchors.fill: parent
                    onClicked: {
                        weatherModel.loadWeatherFromAPI()
                    }
                }
            }

            Row {
                id: iconRow
                spacing: 6

                width: main.width - 12
                height: (main.height - Theme.itemHeightHuge) / 3

                property real iconWidth: iconRow.width / 4 - 10
                property real iconHeight: iconRow.height * 0.75

                // The days after today
                Repeater {
                    model: weatherModel.hasValidWeather ? weatherModel.rowCount() - 1 : 0
                    delegate: ForecastIcon {
                        readonly property var day: weatherModel.hasValidWeather ? weatherModel.get(index + 1) : ({})

                        width: iconRow.iconWidth
                        height: iconRow.iconHeight

                        timestamp: day.dateTime || 0
                        temperatureMin: day.temperatureMin || 0
                        temperatureMax: day.temperatureMax || 0
                        weatherIcon: day.weatherIcon || "01d"
                    }
                }
            }
        }
    }
}
