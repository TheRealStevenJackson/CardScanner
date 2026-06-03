#pragma once

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QTimer>
#include <memory>

class QWebSocket;

namespace infrastructure {

/// Shared WebSocket session to the Insta360 Link Controller desktop app.
/// Requires the Insta360 Link Controller to be running. Connect, request control,
/// then send pan/tilt and zoom. Insta360LinkGimbalController and Insta360LinkZoomController use this.
class Insta360LinkSession : public QObject {
    Q_OBJECT
public:
    explicit Insta360LinkSession(QObject* parent = nullptr);
    ~Insta360LinkSession() override;

    static constexpr quint16 defaultPort = 8765;

    void connectToController(const QString& host = QStringLiteral("127.0.0.1"), quint16 port = defaultPort);
    void disconnect();

    bool isConnected() const { return m_connected; }
    bool hasControl() const { return m_hasControl; }
    QString deviceSerialNum() const { return m_deviceSerialNum; }

    int zoomMin() const { return m_zoomMin; }
    int zoomMax() const { return m_zoomMax; }
    int zoomCurrent() const { return m_zoomCurrent; }

    void sendPanTiltRel(int signX, int magnitudeX, int signY, int magnitudeY);
    void sendZoom(int value);

signals:
    void connected();
    void disconnected();
    void controlAcquired();
    void controlLost();
    void errorOccurred(const QString& message);

private Q_SLOTS:
    void onConnected();
    void onDisconnected();
    void onBinaryMessageReceived(const QByteArray& data);
    void onError();
    void sendHeartbeat();

private:
    void requestControl();
    void parseResponse(const QByteArray& data);
    QByteArray encodeControlRequest();
    QByteArray encodeHeartbeatRequest();
    QByteArray encodePanTiltRequest(int signX, int magX, int signY, int magY);
    QByteArray encodeZoomRequest(int value);

    std::unique_ptr<QWebSocket> m_socket;
    QTimer m_heartbeatTimer;
    bool m_connected = false;
    bool m_hasControl = false;
    QString m_deviceSerialNum;
    int m_zoomMin = 100;
    int m_zoomMax = 400;
    int m_zoomCurrent = 100;
};

} // namespace infrastructure
