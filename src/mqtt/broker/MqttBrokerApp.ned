//
// INET-Compatible MQTT Broker Application
//
package medicaliotnetwork.mqtt.broker;

import inet.applications.contract.IApp;

simple MqttBrokerApp like IApp
{
    parameters:
        int port = default(1883);
        
        @display("i=block/network2");
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
        @signal[numClients](type=long);
        @statistic[packetSent](title="packets sent"; record=count,"sum(packetBytes)","vector(packetBytes)");
        @statistic[packetReceived](title="packets received"; record=count,"sum(packetBytes)","vector(packetBytes)");
        @statistic[numClients](title="number of clients"; record=vector);
        
    gates:
        input socketIn;
        output socketOut;
}
