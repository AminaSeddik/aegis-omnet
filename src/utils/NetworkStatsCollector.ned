package medicaliotnetwork.utils;

simple NetworkStatsCollector
{
    parameters:
        string serverAddress = default("127.0.0.1");
        int serverPort = default(8000);
        double collectionInterval @unit(s) = default(1s);
        @display("i=block/cogwheel");
}
