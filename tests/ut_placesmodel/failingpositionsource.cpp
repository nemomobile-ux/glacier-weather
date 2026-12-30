#include <QGeoPositionInfoSourceFactory>

// A position source whose first startUpdates() times out; the next one delivers a position
class FailingPositionSource : public QGeoPositionInfoSource {
    Q_OBJECT

public:
    explicit FailingPositionSource(QObject* parent)
        : QGeoPositionInfoSource(parent)
    {
    }

    QGeoPositionInfo lastKnownPosition(bool fromSatellitePositioningMethodsOnly = false) const override
    {
        Q_UNUSED(fromSatellitePositioningMethodsOnly);
        return QGeoPositionInfo();
    }
    PositioningMethods supportedPositioningMethods() const override { return AllPositioningMethods; }
    int minimumUpdateInterval() const override { return 1000; }
    Error error() const override { return NoError; }
    void startUpdates() override
    {
        if (m_firstStart) {
            m_firstStart = false;
            emit errorOccurred(UpdateTimeoutError);
            return;
        }
        emit positionUpdated(QGeoPositionInfo(QGeoCoordinate(49.2, 16.6), QDateTime::currentDateTime()));
    }
    void stopUpdates() override { }
    void requestUpdate(int timeout = 0) override
    {
        Q_UNUSED(timeout);
        emit errorOccurred(UpdateTimeoutError);
    }

private:
    bool m_firstStart = true;
};

class FailingPositionSourceFactory : public QObject, public QGeoPositionInfoSourceFactory {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.qt-project.qt.position.sourcefactory/6.0" FILE "failingpositionsource.json")
    Q_INTERFACES(QGeoPositionInfoSourceFactory)

public:
    QGeoPositionInfoSource* positionInfoSource(QObject* parent, const QVariantMap& parameters) override
    {
        Q_UNUSED(parameters);
        return new FailingPositionSource(parent);
    }
    QGeoSatelliteInfoSource* satelliteInfoSource(QObject* parent, const QVariantMap& parameters) override
    {
        Q_UNUSED(parent);
        Q_UNUSED(parameters);
        return nullptr;
    }
    QGeoAreaMonitorSource* areaMonitor(QObject* parent, const QVariantMap& parameters) override
    {
        Q_UNUSED(parent);
        Q_UNUSED(parameters);
        return nullptr;
    }
};

#include "failingpositionsource.moc"
