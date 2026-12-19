// SPDX-License-Identifier: BSD-3-Clause

// Prepares the home of the ui_steps test: two saved places, Brno selected, and a stored forecast of five days from
// today for both. The test runs without a network, so the app shows only this stored forecast.
// XDG_CONFIG_HOME and XDG_DATA_HOME of the test point into the build directory; their old content is removed.

#include "weatherdata.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QJsonArray>
#include <QJsonObject>
#include <QSettings>
#include <QStandardPaths>

// Stores the forecast of one day, as it comes from the server. Day 0 is today.
static void store(const QString& city, int cityID, int day, double min, const QString& icon, const QString& text)
{
    const QJsonObject weather { { "icon", icon }, { "description", text } };
    const QJsonObject forecast {
        { "cityName", city },
        { "cityID", cityID },
        { "dt", QDate::currentDate().addDays(day).startOfDay().addSecs(12 * 3600).toSecsSinceEpoch() },
        { "weather", QJsonArray { weather } },
        { "temp", QJsonObject { { "min", min }, { "max", min + 6 } } },
        { "speed", 4.0 },
        { "gust", 7.5 },
        { "deg", 225 }
    };
    WeatherData(0).setData(forecast);
}

int main(int argc, char* argv[])
{
    // Without them, it would remove the places and the forecasts of the user
    if (qEnvironmentVariableIsEmpty("XDG_CONFIG_HOME") || qEnvironmentVariableIsEmpty("XDG_DATA_HOME")) {
        qCritical("XDG_CONFIG_HOME and XDG_DATA_HOME must point into the build directory");
        return 1;
    }
    QCoreApplication app(argc, argv);
    app.setOrganizationName("NemoMobile");
    app.setApplicationName("glacier-weather");

    QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).removeRecursively();
    QSettings settings;
    settings.clear();
    settings.setValue("cities", "[\"Brno\",\"Prague\"]");
    settings.setValue("selectedCity", "Brno");
    settings.setValue("temperatureUnits", 1);
    settings.setValue("windUnits", 1);
    settings.sync();

    // Temperatures in kelvin: 278.15 K is 5 degrees Celsius
    const QStringList icons { "01d", "02d", "04d", "10d", "13d" };
    const QStringList texts { "clear sky", "few clouds", "overcast clouds", "light rain", "snow" };
    for (int day = 0; day < 5; ++day) {
        store("Brno", 3078610, day, 278.15 + day, icons.at(day), texts.at(day));
        store("Prague", 3067696, day, 274.15 - day, icons.at(4 - day), texts.at(4 - day));
    }
    return 0;
}
