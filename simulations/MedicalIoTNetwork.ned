package medicaliotnetwork.simulations;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import inet.node.inet.WirelessHost;
import inet.node.wireless.AccessPoint;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;
import inet.node.ethernet.Eth100M;
import inet.node.ethernet.Eth1G;
import medicaliotnetwork.utils.NetworkStatsCollector;

network MedicalIoTNetwork
{
    parameters:
        @display("bgb=1400,900;bgg=100,1,grey95");

    submodules:
        // Network Stats Collector - sends data to AI server
        networkStatsCollector: NetworkStatsCollector {
            @display("p=100,150");
        }

        // Network Configurator
        configurator: Ipv4NetworkConfigurator {
            @display("p=100,50");
        }

        // Radio Medium for Wireless Communication
        radioMedium: Ieee80211ScalarRadioMedium {
            @display("p=100,250");
        }

        // === Wireless Medical IoT Devices (7 devices) ===
        heartRateMonitor: WirelessHost {
            @display("p=200,400");
        }

        bloodPressureMonitor: WirelessHost {
            @display("p=300,400");
        }

        oxygenSensor: WirelessHost {
            @display("p=400,400");
        }

        ecgMonitor: WirelessHost {
            @display("p=500,400");
        }

        temperatureSensor: WirelessHost {
            @display("p=600,400");
        }

        glucoseMonitor: WirelessHost {
            @display("p=700,400");
        }

        respirationSensor: WirelessHost {
            @display("p=800,400");
        }

        // === Wired Medical IoT Devices (6 devices) ===
        infusionPump: StandardHost {
            @display("p=200,600");
        }

        ventilator: StandardHost {
            @display("p=300,600");
        }

        patientMonitor: StandardHost {
            @display("p=400,600");
        }

        mriScanner: StandardHost {
            @display("p=500,600");
        }

        xrayMachine: StandardHost {
            @display("p=600,600");
        }

        ultrasoundDevice: StandardHost {
            @display("p=700,600");
        }

        // === Network Infrastructure ===
        accessPoint: AccessPoint {
            @display("p=500,300");
        }

        iotGateway: Router {
            @display("p=500,500");
        }

        firewall: Router {
            @display("p=700,500");
        }

        coreRouter: Router {
            @display("p=900,500");
        }

        // === Backend Servers ===
        medicalServer: StandardHost {
            @display("p=1100,400");
        }

        mqttBroker: StandardHost {
            @display("p=1100,300;i=block/network2");
        }

        databaseServer: StandardHost {
            @display("p=1100,600");
        }

        // === Attacker Nodes ===
        insideAttacker: WirelessHost {
            @display("p=900,400;i=status/excl");
        }

        outsideAttacker: StandardHost {
            @display("p=1100,200;i=status/stop");
        }

    connections:
        accessPoint.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        infusionPump.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        ventilator.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        patientMonitor.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        mriScanner.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        xrayMachine.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        ultrasoundDevice.ethg++ <--> Eth100M <--> iotGateway.ethg++;
        iotGateway.ethg++ <--> Eth1G <--> firewall.ethg++;
        firewall.ethg++ <--> Eth1G <--> coreRouter.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> medicalServer.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> mqttBroker.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> databaseServer.ethg++;
        outsideAttacker.ethg++ <--> Eth100M <--> coreRouter.ethg++;
}
