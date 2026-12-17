#include "weatherdata.h"
#include "weathermodel.h"

#include <QDateTime>
#include <QDir>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkProxy>
#include <QStandardPaths>
#include <QTest>

class Ut_WeatherModel : public QObject {
    Q_OBJECT

private:
    // Stores the forecast of one day, as it comes from the server. Day 0 is today.
    static void store(const QString& city, int cityID, int day, double min)
    {
        const QJsonObject weather { { "icon", QString("0%1d").arg(day + 1) }, { "description", "clouds" } };
        const QJsonObject forecast {
            { "cityName", city },
            { "cityID", cityID },
            { "dt", QDate::currentDate().addDays(day).startOfDay().addSecs(12 * 3600).toSecsSinceEpoch() },
            { "weather", QJsonArray { weather } },
            { "temp", QJsonObject { { "min", min }, { "max", min + 5 } } },
            { "speed", 3.5 },
            { "gust", 7.5 },
            { "deg", 180 }
        };
        WeatherData(0).setData(forecast);
    }

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).removeRecursively();
        // The model also asks the server: no request leaves this computer
        QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::HttpProxy, "127.0.0.1", 1));

        for (int day = -6; day < 5; ++day) {
            store("Brno", 1, day, 260 + day);
        }
        for (int day = 0; day < 5; ++day) {
            store("Prague", 2, day, 280 + day);
        }
    }

    void unknownCity()
    {
        WeatherModel model;
        QVERIFY(!model.hasValidWeather());
        model.setCity("Nowhere");
        QVERIFY(!model.hasValidWeather());
        QCOMPARE(model.rowCount(), 0);
        QVERIFY(!model.get(0).value("temperatureMin").isValid());
    }

    // Five days from today, also when older days and another city are stored
    void forecastOfTheCity_data()
    {
        QTest::addColumn<QString>("city");
        QTest::addColumn<double>("min");
        QTest::newRow("with older days") << "Brno" << 260.0;
        QTest::newRow("same days as another city") << "Prague" << 280.0;
    }
    void forecastOfTheCity()
    {
        QFETCH(QString, city);
        QFETCH(double, min);
        WeatherModel model;
        model.setCity(city);
        QVERIFY(model.hasValidWeather());
        QCOMPARE(model.rowCount(), 5);
        for (int day = 0; day < 5; ++day) {
            const QVariantMap entry = model.get(day);
            QCOMPARE(entry.value("cityName").toString(), city);
            QCOMPARE(QDateTime::fromSecsSinceEpoch(entry.value("dateTime").toLongLong()).date(),
                QDate::currentDate().addDays(day));
            QCOMPARE(entry.value("temperatureMin").toDouble(), min + day);
            QCOMPARE(entry.value("temperatureMax").toDouble(), min + day + 5);
            QCOMPARE(entry.value("windSpeed").toDouble(), 3.5);
            QCOMPARE(entry.value("windGusts").toDouble(), 7.5);
            QCOMPARE(entry.value("windDirection").toInt(), 180);
            QCOMPARE(entry.value("weatherIcon").toString(), QString("0%1d").arg(day + 1));
        }
    }

    // A new forecast replaces the stored one of the same day
    void updatedForecast()
    {
        store("Prague", 2, 1, 290);
        WeatherModel model;
        model.setCity("Prague");
        QCOMPARE(model.rowCount(), 5);
        QCOMPARE(model.get(1).value("temperatureMin").toDouble(), 290.0);
    }
};

QTEST_GUILESS_MAIN(Ut_WeatherModel)
#include "ut_weathermodel.moc"
