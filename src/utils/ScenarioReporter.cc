// ScenarioReporter.cc - emits {scenario, target, zone} to AI server on startup
#include "ScenarioReporter.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sstream>

Define_Module(ScenarioReporter);

void ScenarioReporter::initialize()
{
    serverAddress = par("serverAddress").stdstringValue();
    serverPort    = par("serverPort").intValue();
    scenarioName  = par("scenarioName").stdstringValue();
    targetModule  = par("targetModule").stdstringValue();
    targetZone    = par("targetZone").stdstringValue();

    scheduleAt(simTime() + 0.5, new cMessage("sendScenarioStart"));
}

void ScenarioReporter::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        sendScenarioStart();
        delete msg;
    }
}

void ScenarioReporter::sendScenarioStart()
{
    std::ostringstream json;
    json << "{";
    json << "\"scenario\":\""      << scenarioName  << "\",";
    json << "\"target_module\":\"" << targetModule  << "\",";
    json << "\"target_zone\":\""   << targetZone    << "\"";
    json << "}";
    std::string body = json.str();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        EV_WARN << "ScenarioReporter: socket() failed" << endl;
        return;
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverAddress.c_str(), &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        EV_WARN << "ScenarioReporter: connect() failed (is AI server running?)" << endl;
        close(sock);
        return;
    }

    std::ostringstream request;
    request << "POST /scenario-start HTTP/1.1\r\n";
    request << "Host: " << serverAddress << ":" << serverPort << "\r\n";
    request << "Content-Type: application/json\r\n";
    request << "Content-Length: " << body.length() << "\r\n";
    request << "Connection: close\r\n\r\n";
    request << body;

    ::send(sock, request.str().c_str(), request.str().length(), 0);
    char buffer[1024] = {0};
    read(sock, buffer, 1024);
    close(sock);

    EV_INFO << "ScenarioReporter: reported scenario=" << scenarioName
            << " target=" << targetModule
            << " zone=" << targetZone << endl;
}
