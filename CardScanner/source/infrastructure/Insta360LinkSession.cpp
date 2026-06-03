#include "Insta360LinkSession.h"
#include <QtWebSockets/QWebSocket>
#include <QUrl>

namespace {

// Protobuf wire helpers (minimal encoding for Insta360 Link protocol)
void appendVarint(QByteArray& buf, quint64 value) {
    while (value > 0x7Fu) {
        buf.append(static_cast<char>((value & 0x7Fu) | 0x80u));
        value >>= 7;
    }
    buf.append(static_cast<char>(value & 0x7Fu));
}

void appendTag(QByteArray& buf, int fieldNumber, int wireType) {
    appendVarint(buf, (fieldNumber << 3) | wireType);
}

void appendFieldVarint(QByteArray& buf, int fieldNumber, quint64 value) {
    appendTag(buf, fieldNumber, 0);
    appendVarint(buf, value);
}

void appendFieldInt64(QByteArray& buf, int fieldNumber, qint64 value) {
    appendTag(buf, fieldNumber, 0);
    quint64 u = static_cast<quint64>(value);
    appendVarint(buf, u);
}

void appendFieldLengthDelimited(QByteArray& buf, int fieldNumber, const QByteArray& data) {
    appendTag(buf, fieldNumber, 2);
    appendVarint(buf, data.size());
    buf.append(data);
}

void appendFieldString(QByteArray& buf, int fieldNumber, const QString& str) {
    QByteArray utf8 = str.toUtf8();
    appendTag(buf, fieldNumber, 2);
    appendVarint(buf, utf8.size());
    buf.append(utf8);
}

// Parse varint from data at offset; return value and new offset
bool parseVarint(const QByteArray& data, int& offset, quint64& out) {
    out = 0;
    int shift = 0;
    while (offset < data.size()) {
        quint8 b = static_cast<quint8>(data[offset++]);
        out |= static_cast<quint64>(b & 0x7Fu) << shift;
        if ((b & 0x80u) == 0)
            return true;
        shift += 7;
        if (shift >= 64)
            return false;
    }
    return false;
}

// Skip a field (wire type 0 = varint, 2 = length-delimited)
bool skipField(const QByteArray& data, int& offset, int wireType) {
    if (wireType == 0) {
        quint64 v;
        return parseVarint(data, offset, v);
    }
    if (wireType == 2) {
        quint64 len;
        if (!parseVarint(data, offset, len) || offset + static_cast<int>(len) > data.size())
            return false;
        offset += static_cast<int>(len);
        return true;
    }
    return false;
}

} // namespace

namespace infrastructure {

Insta360LinkSession::Insta360LinkSession(QObject* parent)
    : QObject(parent)
{
    m_heartbeatTimer.setInterval(3000);
    m_heartbeatTimer.setSingleShot(false);
    connect(&m_heartbeatTimer, &QTimer::timeout, this, &Insta360LinkSession::sendHeartbeat);
}

Insta360LinkSession::~Insta360LinkSession()
{
    disconnect();
}

void Insta360LinkSession::connectToController(const QString& host, quint16 port)
{
    if (m_socket && m_socket->state() == QAbstractSocket::ConnectedState)
        return;
    disconnect();
    m_socket = std::make_unique<QWebSocket>();
    connect(m_socket.get(), &QWebSocket::connected, this, &Insta360LinkSession::onConnected);
    connect(m_socket.get(), &QWebSocket::disconnected, this, &Insta360LinkSession::onDisconnected);
    connect(m_socket.get(), &QWebSocket::binaryMessageReceived, this, &Insta360LinkSession::onBinaryMessageReceived);
    connect(m_socket.get(), QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::errorOccurred), this, &Insta360LinkSession::onError);
    QUrl url;
    url.setScheme(QStringLiteral("ws"));
    url.setHost(host);
    url.setPort(port);
    m_socket->open(url);
}

void Insta360LinkSession::disconnect()
{
    m_heartbeatTimer.stop();
    if (m_socket) {
        m_socket->close();
        m_socket.reset();
    }
    if (m_connected || m_hasControl) {
        m_connected = false;
        m_hasControl = false;
        m_deviceSerialNum.clear();
        emit controlLost();
        emit disconnected();
    }
}

void Insta360LinkSession::onConnected()
{
    m_connected = true;
    emit connected();
    requestControl();
}

void Insta360LinkSession::onDisconnected()
{
    disconnect();
}

void Insta360LinkSession::onBinaryMessageReceived(const QByteArray& data)
{
    parseResponse(data);
}

void Insta360LinkSession::onError()
{
    if (m_socket)
        emit errorOccurred(m_socket->errorString());
}

void Insta360LinkSession::sendHeartbeat()
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState)
        return;
    m_socket->sendBinaryMessage(encodeHeartbeatRequest());
}

void Insta360LinkSession::requestControl()
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState)
        return;
    m_socket->sendBinaryMessage(encodeControlRequest());
}

QByteArray Insta360LinkSession::encodeControlRequest()
{
    QByteArray controlReq;
    appendFieldString(controlReq, 1, QStringLiteral("CardScanner"));
    QByteArray req;
    appendFieldLengthDelimited(req, 13, controlReq);
    return req;
}

QByteArray Insta360LinkSession::encodeHeartbeatRequest()
{
    QByteArray heartbeatReq;
    QByteArray req;
    appendFieldLengthDelimited(req, 14, heartbeatReq);
    return req;
}

QByteArray Insta360LinkSession::encodePanTiltRequest(int signX, int magX, int signY, int magY)
{
    QByteArray ext;
    appendFieldString(ext, 1, m_deviceSerialNum);
    appendFieldVarint(ext, 2, 12);  // PARAM_PAN_TILT_RELATIVE
    appendFieldVarint(ext, 3, 22); // XU_PANTILT_RELATIVE_CONTROL
    QByteArray packedData;
    appendVarint(packedData, static_cast<quint32>(signX & 0xFF));
    appendVarint(packedData, static_cast<quint32>(magX & 0xFF));
    appendVarint(packedData, static_cast<quint32>(signY & 0xFF));
    appendVarint(packedData, static_cast<quint32>(magY & 0xFF));
    appendTag(ext, 4, 2);
    appendVarint(ext, packedData.size());
    ext.append(packedData);
    appendFieldInt64(ext, 5, -1);
    QByteArray req;
    appendFieldLengthDelimited(req, 11, ext);
    return req;
}

QByteArray Insta360LinkSession::encodeZoomRequest(int value)
{
    QByteArray uvc;
    appendFieldString(uvc, 1, m_deviceSerialNum);
    appendFieldVarint(uvc, 2, 1);  // PARAM_ZOOM
    appendFieldInt64(uvc, 3, value);
    QByteArray req;
    appendFieldLengthDelimited(req, 10, uvc);
    return req;
}

void Insta360LinkSession::parseResponse(const QByteArray& data)
{
    int offset = 0;
    while (offset < data.size()) {
        quint64 tag;
        if (!parseVarint(data, offset, tag))
            break;
        int fieldNumber = static_cast<int>(tag >> 3);
        int wireType = static_cast<int>(tag & 7);
        switch (fieldNumber) {
        case 12: { // controlResponse
            if (wireType != 2) break;
            quint64 len;
            if (!parseVarint(data, offset, len)) break;
            int start = offset;
            offset += static_cast<int>(len);
            int sub = start;
            while (sub < start + static_cast<int>(len)) {
                quint64 subTag;
                if (!parseVarint(data, sub, subTag)) break;
                int subField = static_cast<int>(subTag >> 3);
                int subWire = static_cast<int>(subTag & 7);
                if (subField == 1 && subWire == 0) {
                    quint64 success;
                    if (parseVarint(data, sub, success)) {
                        m_hasControl = (success != 0);
                        if (m_hasControl) {
                            m_heartbeatTimer.start();
                            emit controlAcquired();
                        }
                    }
                    break;
                }
                if (!skipField(data, sub, subWire)) break;
            }
            break;
        }
        case 10: { // deviceInfoNotify
            if (wireType != 2) break;
            quint64 len;
            if (!parseVarint(data, offset, len)) break;
            int start = offset;
            offset += static_cast<int>(len);
            int sub = start;
            QString serialNum;
            while (sub < start + static_cast<int>(len)) {
                quint64 subTag;
                if (!parseVarint(data, sub, subTag)) break;
                int subField = static_cast<int>(subTag >> 3);
                int subWire = static_cast<int>(subTag & 7);
                if (subField == 1 && subWire == 2) {
                    quint64 strLen;
                    if (parseVarint(data, sub, strLen) && sub + static_cast<int>(strLen) <= start + static_cast<int>(len)) {
                        serialNum = QString::fromUtf8(data.mid(sub, static_cast<int>(strLen)));
                        sub += static_cast<int>(strLen);
                        if (!serialNum.isEmpty())
                            m_deviceSerialNum = serialNum;
                    }
                } else if (subField == 2 && subWire == 2) {
                    quint64 msgLen;
                    if (!parseVarint(data, sub, msgLen)) break;
                    int devStart = sub;
                    sub += static_cast<int>(msgLen);
                    int d = devStart;
                    while (d < devStart + static_cast<int>(msgLen)) {
                        quint64 dTag;
                        if (!parseVarint(data, d, dTag)) break;
                        int dField = static_cast<int>(dTag >> 3);
                        int dWire = static_cast<int>(dTag & 7);
                        if (dField == 2 && dWire == 2) {
                            quint64 l;
                            if (parseVarint(data, d, l) && d + static_cast<int>(l) <= devStart + static_cast<int>(msgLen))
                                serialNum = QString::fromUtf8(data.mid(d, static_cast<int>(l)));
                        } else if (dField == 3 && dWire == 2) {
                            quint64 zoomLen;
                            if (!parseVarint(data, d, zoomLen)) break;
                            int zStart = d;
                            d += static_cast<int>(zoomLen);
                            int z = zStart;
                            while (z < zStart + static_cast<int>(zoomLen)) {
                                quint64 zTag;
                                if (!parseVarint(data, z, zTag)) break;
                                int zField = static_cast<int>(zTag >> 3);
                                int zWire = static_cast<int>(zTag & 7);
                                if (zWire == 0) {
                                    quint64 v;
                                    if (parseVarint(data, z, v)) {
                                        if (zField == 1) m_zoomCurrent = static_cast<int>(v);
                                        else if (zField == 2) m_zoomMin = static_cast<int>(v);
                                        else if (zField == 3) m_zoomMax = static_cast<int>(v);
                                    }
                                } else if (!skipField(data, z, zWire)) break;
                            }
                        } else if (!skipField(data, d, dWire)) break;
                    }
                } else if (!skipField(data, sub, subWire)) break;
            }
            break;
        }
        case 14:
            if (wireType == 2) {
                quint64 len;
                if (parseVarint(data, offset, len))
                    offset += static_cast<int>(len);
            }
            break;
        default:
            if (!skipField(data, offset, wireType))
                return;
            break;
        }
    }
}

void Insta360LinkSession::sendPanTiltRel(int signX, int magnitudeX, int signY, int magnitudeY)
{
    if (!m_hasControl || m_deviceSerialNum.isEmpty() || !m_socket || m_socket->state() != QAbstractSocket::ConnectedState)
        return;
    m_socket->sendBinaryMessage(encodePanTiltRequest(signX, magnitudeX, signY, magnitudeY));
}

void Insta360LinkSession::sendZoom(int value)
{
    if (!m_hasControl || m_deviceSerialNum.isEmpty() || !m_socket || m_socket->state() != QAbstractSocket::ConnectedState)
        return;
    int clamped = qBound(m_zoomMin, value, m_zoomMax);
    m_zoomCurrent = clamped;
    m_socket->sendBinaryMessage(encodeZoomRequest(clamped));
}

} // namespace infrastructure
