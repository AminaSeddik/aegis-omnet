#ifndef PACKET_LOGGER_H
#define PACKET_LOGGER_H

#include <omnetpp.h>
#include <fstream>
#include <string>
#include "inet/common/packet/Packet.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/transportlayer/tcp_common/TcpHeader_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

using namespace omnetpp;
using namespace inet;

class PacketLogger : public cSimpleModule
{
  private:
    std::ofstream logFile;
    std::string outputFileName;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    
    void logPacket(Packet *packet);
    std::string getProtocol(Packet *packet);
    std::string getMqttMessageType(Packet *packet);

  public:
    PacketLogger() {}
    virtual ~PacketLogger();
};

#endif
