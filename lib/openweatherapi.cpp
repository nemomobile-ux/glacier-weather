/****************************************************************************************
**
** Copyright (C) 2025 Chupligin Sergey <neochapay@gmail.com>
** All rights reserved.
**
** You may use this file under the terms of BSD license as follows:
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are met:
**     * Redistributions of source code must retain the above copyright
**       notice, this list of conditions and the following disclaimer.
**     * Redistributions in binary form must reproduce the above copyright
**       notice, this list of conditions and the following disclaimer in the
**       documentation and/or other materials provided with the distribution.
**     * Neither the name of the author nor the
**       names of its contributors may be used to endorse or promote products
**       derived from this software without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
** ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
** WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE FOR
** ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
** (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
** ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
** SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************************/

#include "openweatherapi.h"
#include "weatherdata.h"

#include <QElapsedTimer>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QStringList>
#include <QTimer>
#include <QUrlQuery>

/*
 *This application uses http://openweathermap.org/api
 **/

// OpenWeather language codes that differ from the language of the locale, from the list "Multilingual support" in
// https://openweathermap.org/forecast16. Other languages use the language of the locale, e.g. "de" for de_DE.
static const QHash<QString, QString> openWeatherLanguages = {
    { "C", "en" },
    { "cs", "cz" },
    { "ko", "kr" },
    { "lv", "la" },
    { "nb", "no" },
    { "nn", "no" },
    { "pt_BR", "pt_br" },
    { "zh_CN", "zh_cn" },
    { "zh_TW", "zh_tw" },
};

static QString openWeatherLanguage(const QLocale& locale)
{
    const QString name = locale.name(); // e.g. "cs_CZ"
    if (openWeatherLanguages.contains(name)) {
        return openWeatherLanguages.value(name);
    }
    const QString language = name.section('_', 0, 0);
    return openWeatherLanguages.value(language, language);
}

OpenWeatherAPI::OpenWeatherAPI(QObject* parent)
    : QObject(parent)
    , m_temperatureUnits(0)
    , m_windUnits(0)
{
    m_requestNewWeatherTimer.setSingleShot(false);
    m_requestNewWeatherTimer.setInterval(20 * 60 * 1000); // 20 min
    m_requestNewWeatherTimer.start();

    m_nam = new QNetworkAccessManager(this);
}

OpenWeatherAPI::~OpenWeatherAPI()
{
}

void OpenWeatherAPI::refreshWeather(const QString& city)
{
    if (city.isEmpty()) {
        qDebug() << "refreshing weather skipped (no city)";
        return;
    }
    qDebug() << "refreshing weather";

    QNetworkReply* rep = m_nam->get(QNetworkRequest(forecastUrl(city, QLocale())));
    // connect up the signal right away
    connect(rep, &QNetworkReply::finished,
        this, [this, rep, city]() { handleForecastNetworkData(rep, city); });
}

QUrl OpenWeatherAPI::forecastUrl(const QString& city, const QLocale& locale) const
{
    QUrl url("https://api.openweathermap.org/data/2.5/forecast/daily");
    QUrlQuery query;

    query.addQueryItem("q", city);
    query.addQueryItem("mode", "json");
    query.addQueryItem("cnt", "5");
    // The description of the weather in the language of the phone
    query.addQueryItem("lang", openWeatherLanguage(locale));
    query.addQueryItem("APPID", m_appIdent);
    url.setQuery(query);
    return url;
}

void OpenWeatherAPI::handleForecastNetworkData(QNetworkReply* networkReply, QString forecastCityName)
{
    qDebug() << "got forecast";
    if (!networkReply) {
        qDebug() << "no network reply";
        return;
    }

    if (!networkReply->error()) {
        QJsonDocument document = QJsonDocument::fromJson(networkReply->readAll());

        QJsonValue jv;
        QJsonObject root = document.object();

        QJsonObject jaCity = root.value("city").toObject();
        int forecastCityId = jaCity.value("id").toInt();

        if (forecastCityId == 0 || forecastCityName.isEmpty()) {
            qWarning() << "unknow city";
            return;
        }

        jv = root.value(QStringLiteral("list"));
        if (!jv.isArray()) {
            qWarning() << "Invalid forecast object";
            return;
        }

        QJsonArray ja = jv.toArray();
        // we need 4 days of forecast -> first entry is today
        if (ja.count() != 5) {
            qWarning() << "Invalid forecast object";
            return;
        }

        for (int i = 0; i < ja.count(); i++) {
            WeatherData forecastEntry(0);

            QJsonObject subtree = ja.at(i).toObject();
            subtree.insert("cityID", forecastCityId);
            subtree.insert("cityName", forecastCityName);

            forecastEntry.setData(subtree);
        }

        emit weatherChanged();
    } else {
        qDebug() << "some error" << networkReply->errorString();
        emit networkDataError(forecastCityName, networkReply->errorString());

        if (networkReply->errorString().contains("Not Found")) {
            emit cityNotFound(forecastCityName);
        }
    }

    networkReply->deleteLater();
}

void OpenWeatherAPI::handleGeoNetworkData(QNetworkReply* networkReply)
{
    if (!networkReply) {
        return;
    }

    if (!networkReply->error()) {
        QJsonDocument document = QJsonDocument::fromJson(networkReply->readAll());
        const QString city = document.array().at(0).toObject().value("name").toString();
        qDebug() << "got city: " << city;

        emit findCitybyGeo(city);
    }

    networkReply->deleteLater();
}

int OpenWeatherAPI::temperatureUnits()
{
    return m_temperatureUnits;
}

void OpenWeatherAPI::setTemperatureUnits(int& value)
{
    m_temperatureUnits = value;
    emit temperatureUnitsChanged();
}

int OpenWeatherAPI::windUnits()
{
    return m_windUnits;
}

void OpenWeatherAPI::setWindUnits(int& value)
{
    m_windUnits = value;
    emit windUnitsChanged();
}

void OpenWeatherAPI::searchCityByCoord(QGeoCoordinate coord)
{
    qDebug() << "requested query of city";

    qDebug() << "submitting request";

    QNetworkReply* rep = m_nam->get(QNetworkRequest(cityByCoordUrl(coord)));
    // connect up the signal right away
    connect(rep, &QNetworkReply::finished,
        this, [this, rep]() { handleGeoNetworkData(rep); });
}

QUrl OpenWeatherAPI::cityByCoordUrl(const QGeoCoordinate& coord) const
{
    QString latitude, longitude;
    longitude.setNum(coord.longitude());
    latitude.setNum(coord.latitude());

    QUrl url("https://api.openweathermap.org/geo/1.0/reverse");
    QUrlQuery query;
    query.addQueryItem("lat", latitude);
    query.addQueryItem("lon", longitude);
    query.addQueryItem("mode", "json");
    query.addQueryItem("APPID", m_appIdent);
    url.setQuery(query);
    return url;
}
