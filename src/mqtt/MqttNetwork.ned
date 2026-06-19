//
// MQTT Test Network
//

package medicaliotnetwork.mqtt;

import medicaliotnetwork.mqtt.broker.MqttBroker;
import medicaliotnetwork.mqtt.client.MqttClient;

network MqttNetwork
{
    submodules:
        broker: MqttBroker {
            @display("p=200,100");
        }

        client1: MqttClient {
            @display("p=100,200");
        }

        client2: MqttClient {
            @display("p=300,200");
        }

    connections:
        client1.gate <--> {delay = 10ms;} <--> broker.gate++;
        client2.gate <--> {delay = 10ms;} <--> broker.gate++;
}