import QtQuick
import QtTest

import WeatherInfo

import "../../src/qml/components"

TestCase {
    id: testCase
    name: "WeatherSettings"

    Component {
        id: settingsComponent
        WeatherSettings { }
    }

    function create(cities, selectedCity) {
        Stored.values = { cities: JSON.stringify(cities), selectedCity: selectedCity }
        return createTemporaryObject(settingsComponent, testCase)
    }

    function test_firstStart() {
        Stored.values = {}
        const settings = createTemporaryObject(settingsComponent, testCase)
        compare(settings.settingsReady, true)
        compare(settings.selectedCity, "")
        compare(settings.places.count, 1)
    }

    function test_selectedCityIsLoaded() {
        compare(create(["Brno", "Prague"], "Prague").selectedCity, "Prague")
    }

    // Older versions stored the label, and the server was asked for a city with this name
    function test_labelOfThePositionIsNoCity() {
        compare(create(["Brno"], "Current position").selectedCity, "")
    }

    function test_selectPlaces() {
        const settings = create(["Brno", "Prague"], "Brno")
        settings.selectNextPlace()
        compare(settings.selectedCity, "Prague")
        compare(Stored.values.selectedCity, "Prague")
        settings.selectNextPlace()
        compare(settings.selectedCity, "")
        settings.selectNextPlace()
        compare(settings.selectedCity, "Brno")
    }

    // The units chosen in the drawer of the main page stay for the next start
    function test_unitsAreStored() {
        const settings = create(["Brno"], "Brno")
        compare(settings.temperatureUnits, 1)
        settings.temperatureUnits = 2
        settings.windUnits = 3
        compare(Stored.values.temperatureUnits, 2)
        compare(Stored.values.windUnits, 3)
        const nextStart = createTemporaryObject(settingsComponent, testCase)
        compare(nextStart.temperatureUnits, 2)
        compare(nextStart.windUnits, 3)
    }

    // The server doesn't know the city
    function test_removeCity() {
        const settings = create(["Brno", "Pragge", "Plzen"], "Pragge")
        settings.removeCity("Pragge")
        compare(settings.selectedCity, "")
        compare(JSON.parse(Stored.values.cities), ["Brno", "Plzen"])
        compare(settings.places.count, 3)
        settings.removeCity("Elsewhere")
        compare(settings.places.count, 3)
    }
}
