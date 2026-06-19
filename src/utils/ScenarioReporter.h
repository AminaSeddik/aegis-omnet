// =============================================================================
// ScenarioReporter - reports active simulation scenario to AEGIS AI server
// Sends one HTTP POST to /scenario-start at sim init, containing:
//   { "scenario": "...", "target_module": "...", "target_zone": "..." }
// Reuses the POSIX socket pattern from NetworkStatsCollector.
// =============================================================================
#ifndef SCENARIO_REPORTER_H_
#define SCENARIO_REPORTER_H_

#include <omnetpp.h>
#include <string>

using namespace omnetpp;

class ScenarioReporter : public cSimpleModule
{
  protected:
    std::string serverAddress;
    int serverPort;
    std::string scenarioName;
    std::string targetModule;
    std::string targetZone;

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

    void sendScenarioStart();
};

#endif
