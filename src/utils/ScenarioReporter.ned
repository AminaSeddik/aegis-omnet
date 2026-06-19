package medicaliotnetwork.utils;

simple ScenarioReporter
{
    parameters:
        string serverAddress = default("127.0.0.1");
        int    serverPort    = default(8000);
        string scenarioName  = default("Benign");
        string targetModule  = default("");
        string targetZone    = default("Unknown");
        @display("i=block/control");
}
