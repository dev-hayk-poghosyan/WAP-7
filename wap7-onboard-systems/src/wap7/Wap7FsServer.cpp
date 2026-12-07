#include "Wap7FsServer.h"
#include <zmq.hpp>
#include <QDebug>
#include <vector>

Wap7FsServer::Wap7FsServer(std::string const& serverBindPoint, QObject* parent)
    : QObject(parent)
    , m_instructorServer(new ZmqBasicServer(serverBindPoint, serverName(), this))
    , m_lastMessageTs(std::chrono::system_clock::now())
    , m_bindPoint(serverBindPoint)
{
    using namespace std::chrono_literals;
    m_timeoutWatcher.setInterval(1s);

    connect(m_instructorServer, &ZmqBasicServer::messageReceived,
            this, &Wap7FsServer::processIncomingMessage);

    connect(&m_timeoutWatcher, &QTimer::timeout, this, [this]
    {
        static const auto timeout = 10s;
        if (std::chrono::system_clock::now() - m_lastMessageTs > timeout)
        {
            qWarning() << "Wap7FsServer::Timeout via watchdog. Client haven't sent any messages for a long time."
                << " RouteID=" << m_routingId;

            m_routingId = 0;
            m_timeoutWatcher.stop();
            emit disconnected();
        }
    });
}

bool
Wap7FsServer::sendMessage(const proto::wagwap::faultstation::FaultStationOutgoingMessage& msg)
{
    if (m_routingId == 0)
    {
        qWarning() << "Wap7FsServer::Unable to send a message: no routeId,i.e. no client at this time";
        return false;
    }

    try
    {
        proto::TrainSimFromFaultStationMessage wrapper;
        wrapper.set_vehicle_number("WAP7");
        wrapper.set_from_fault_station_bytes(msg.SerializeAsString());

        zmq::message_t zmqMsg(wrapper.ByteSizeLong());
        zmqMsg.set_routing_id(m_routingId);

        wrapper.SerializePartialToArray(zmqMsg.data(), zmqMsg.size());

        m_instructorServer->sendMessage(std::move(zmqMsg));
        return true;
    }
    catch (zmq::error_t const& e)
    {
        if (e.num() == EHOSTUNREACH)
        {
            qWarning() << "Wap7FsServer::Network failure: host unreach" << e.what();

            m_routingId = 0;
            emit disconnected();
        }

        return false;
    }
}

bool
Wap7FsServer::sendMessages(const std::vector<proto::wagwap::faultstation::FaultStationOutgoingMessage>& messages)
{
    if (m_routingId == 0)
    {
        qWarning() << "Wap7FsServer::Unable to send messages: no routeId,i.e. no client at this time";
        return false;
    }

    if (messages.empty())
    {
        return true;
    }

    qDebug() << "Wap7FsServer:sending batch of " << messages.size() << " messages to client " << m_routingId;

    try
    {
        std::vector<zmq::message_t> zmqMessages;
        zmqMessages.reserve(messages.size());

        for (const auto& msg : messages)
        {
            proto::TrainSimFromFaultStationMessage wrapper;
            wrapper.set_vehicle_number("WAP7");
            wrapper.set_from_fault_station_bytes(msg.SerializeAsString());

            zmq::message_t zmqMsg(wrapper.ByteSizeLong());
            zmqMsg.set_routing_id(m_routingId);
            wrapper.SerializePartialToArray(zmqMsg.data(), zmqMsg.size());
            zmqMessages.push_back(std::move(zmqMsg));
        }

        m_instructorServer->sendMessages(std::move(zmqMessages));
        return true;
    }
    catch (zmq::error_t const& e)
    {
        if (e.num() == EHOSTUNREACH)
        {
            qWarning() << "Wap7FsServer::Network failure: host unreach" << e.what();

            m_routingId = 0;
            emit disconnected();
        }

        return false;
    }
}

std::string const&
Wap7FsServer::serverName()
{
    static const std::string name{ "Wap7FsServer" };
    return name;
}

void
Wap7FsServer::processIncomingMessage(zmq::message_t const& zmqMsg, uint32_t routingId)
{
    const bool isNewClient = (m_routingId != routingId);
    if (isNewClient)
    {
        m_routingId = routingId;
        qWarning() << "Wap7FsServer::Client connected. RouteID = " << m_routingId;
    }

    proto::TrainSimToFaultStationMessage wrapper;
    if (wrapper.ParseFromArray(zmqMsg.data(), zmqMsg.size())
        && !wrapper.to_fault_station_bytes().empty())
    {
        proto::wagwap::faultstation::FaultStationIncomingMessage msg;
        if (msg.ParseFromString(wrapper.to_fault_station_bytes()))
        {
            emit messageReceived(msg);
        }
    }

    m_lastMessageTs = std::chrono::system_clock::now();
    if (!m_timeoutWatcher.isActive())
    {
        m_timeoutWatcher.start();
    }

    if (isNewClient)
    {
        emit connected();
    }
}
