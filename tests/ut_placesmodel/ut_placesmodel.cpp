#include "placesmodel.h"

#include <QCoreApplication>
#include <QDir>
#include <QNetworkProxy>
#include <QStandardPaths>
#include <QTest>

class Ut_PlacesModel : public QObject {
    Q_OBJECT

private slots:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).removeRecursively();
        QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::HttpProxy, "127.0.0.1", 1));
        // PLUGIN_DIR/position holds the failing position source
        QCoreApplication::addLibraryPath(PLUGIN_DIR);
    }

    // The model handles the error of the source, and a second search after a timeout uses the source again
    void positionError()
    {
        QTest::failOnWarning(QRegularExpression("No such signal"));
        PlacesModel model;
        QTest::ignoreMessage(QtWarningMsg, "Position source error. Falling back to simulation mode.");
        model.searchByLocation();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        QVERIFY(!model.useLocation());
        model.searchByLocation();
        QVERIFY(model.useLocation());
    }
};

QTEST_GUILESS_MAIN(Ut_PlacesModel)
#include "ut_placesmodel.moc"
