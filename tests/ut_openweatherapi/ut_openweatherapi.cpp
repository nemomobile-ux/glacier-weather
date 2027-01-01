/*
 * SPDX-FileCopyrightText: 2026 Nemo Mobile contributors
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "openweatherapi.h"

#include <QGeoCoordinate>
#include <QTest>
#include <QUrlQuery>

// The requests to the weather server; the test sends none
class Ut_OpenWeatherAPI : public QObject {
    Q_OBJECT

private slots:
    // The description of the weather comes in the language of the phone, in the codes of OpenWeather
    void forecastUrl_data()
    {
        QTest::addColumn<QString>("locale");
        QTest::addColumn<QString>("lang");

        QTest::newRow("Czech") << "cs_CZ" << "cz";
        QTest::newRow("English") << "en_US" << "en";
        QTest::newRow("German") << "de_DE" << "de";
        QTest::newRow("Korean") << "ko_KR" << "kr";
        QTest::newRow("Norwegian") << "nb_NO" << "no";
        QTest::newRow("Portuguese") << "pt_PT" << "pt";
        QTest::newRow("Brazilian Portuguese") << "pt_BR" << "pt_br";
        QTest::newRow("Traditional Chinese") << "zh_TW" << "zh_tw";
        QTest::newRow("C") << "C" << "en";
    }

    void forecastUrl()
    {
        QFETCH(QString, locale);
        QFETCH(QString, lang);

        OpenWeatherAPI api;
        const QUrl url = api.forecastUrl("Brno", QLocale(locale));
        QCOMPARE(url.scheme(), QString("https"));
        QCOMPARE(url.host(), QString("api.openweathermap.org"));
        QCOMPARE(url.path(), QString("/data/2.5/forecast/daily"));

        const QUrlQuery query(url);
        QCOMPARE(query.queryItemValue("q"), QString("Brno"));
        QCOMPARE(query.queryItemValue("cnt"), QString("5"));
        QCOMPARE(query.queryItemValue("lang"), lang);
        QVERIFY(query.hasQueryItem("APPID"));
    }

    void cityByCoordUrl()
    {
        OpenWeatherAPI api;
        const QUrl url = api.cityByCoordUrl(QGeoCoordinate(49.195, 16.608));
        QCOMPARE(url.scheme(), QString("https"));
        QCOMPARE(url.host(), QString("api.openweathermap.org"));
        QCOMPARE(url.path(), QString("/geo/1.0/reverse"));

        const QUrlQuery query(url);
        QCOMPARE(query.queryItemValue("lat"), QString("49.195"));
        QCOMPARE(query.queryItemValue("lon"), QString("16.608"));
    }
};

QTEST_GUILESS_MAIN(Ut_OpenWeatherAPI)
#include "ut_openweatherapi.moc"
