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

#include "weathermodel.h"

WeatherModel::WeatherModel(QObject* parent)
    : QAbstractListModel(parent)
    , m_weatherAPI(new WeatherAPI())
{
    m_hash.insert(Qt::UserRole, QByteArray("cityName"));
    m_hash.insert(Qt::UserRole + 1, QByteArray("cityID"));
    m_hash.insert(Qt::UserRole + 2, QByteArray("dateTime"));
    m_hash.insert(Qt::UserRole + 3, QByteArray("weatherIcon"));
    m_hash.insert(Qt::UserRole + 4, QByteArray("weatherDescription"));
    m_hash.insert(Qt::UserRole + 5, QByteArray("temperatureMin"));
    m_hash.insert(Qt::UserRole + 6, QByteArray("temperatureMax"));
    m_hash.insert(Qt::UserRole + 7, QByteArray("windSpeed"));
    m_hash.insert(Qt::UserRole + 8, QByteArray("windGusts"));
    m_hash.insert(Qt::UserRole + 9, QByteArray("windDirection"));

    connect(this, &WeatherModel::cityChanged, this, &WeatherModel::loadWeatherFromDB);
    connect(this, &WeatherModel::cityChanged, this, &WeatherModel::loadWeatherFromAPI);
    connect(m_weatherAPI.get(), &WeatherAPI::weatherChanged, this, &WeatherModel::loadWeatherFromDB);
    connect(m_weatherAPI.get(), &WeatherAPI::cityNotFound, this, &WeatherModel::cityNotFound);
}

int WeatherModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_weatcherList.count();
}

QVariant WeatherModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
        return QVariant();

    if (index.row() >= m_weatcherList.size())
        return QVariant();

    const WeatherData item = m_weatcherList.at(index.row());
    switch (role) {
    case Qt::UserRole:
        return item.cityName();
    case Qt::UserRole + 1:
        return item.cityID();
    case Qt::UserRole + 2:
        return item.dateTime();
    case Qt::UserRole + 3:
        return item.weatherIcon();
    case Qt::UserRole + 4:
        return item.weatherDescription();
    case Qt::UserRole + 5:
        return item.temperatureMin();
    case Qt::UserRole + 6:
        return item.temperatureMax();
    case Qt::UserRole + 7:
        return item.windSpeed();
    case Qt::UserRole + 8:
        return item.windGusts();
    case Qt::UserRole + 9:
        return item.windDirection();
    default:
        return QVariant();
    }
}

void WeatherModel::setCity(QString city)
{
    if (city != m_city) {
        m_city = city;
        emit cityChanged();
    }
}

QVariantMap WeatherModel::get(int row) const
{
    QVariantMap res;
    QHash<int, QByteArray> names = roleNames();
    QHashIterator<int, QByteArray> i(names);
    QModelIndex idx = index(row, 0);
    while (i.hasNext()) {
        i.next();
        QVariant data = idx.data(i.key());
        res[i.value()] = data;
    }

    return res;
}

bool WeatherModel::hasValidWeather()
{
    return !m_weatcherList.isEmpty();
}

QString WeatherModel::niceTemperatureString(int temperatureUnits, double t)
{
    double fh;
    switch (temperatureUnits) {
    case 2: // farnheit
        fh = (t - ZERO_KELVIN) * 1.8 + 32;
        return QString::number(qRound(fh));
    case 1: // celsius
        return QString::number(qRound(t - ZERO_KELVIN));
    case 0: // kelvin
    default:
        return QString::number(qRound(t));
        break;
    }
}

double WeatherModel::speedConvert(int units, double s)
{
    switch (units) {
    case 0: // Mph
        return s * 2.23693629;
    case 2: // km/h
        return s * 3.6;
        ;
    case 3: // kt
        return s * 1.94384449;
    default:
    case 1: // m/s
        return s;
    }
}

void WeatherModel::loadWeatherFromDB()
{
    if (m_city.isEmpty()) {
        qWarning() << "City is empty";
    }

    beginResetModel();
    m_weatcherList = m_weatherAPI->localCityWatcher(m_city);
    endResetModel();
    emit hasValidWeatherChanged();
}

void WeatherModel::loadWeatherFromAPI()
{
    m_weatherAPI->refreshWeather(m_city);
}
