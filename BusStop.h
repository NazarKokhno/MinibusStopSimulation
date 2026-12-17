#pragma once
#include <queue>
#include "Passenger.h"
#include "Minibus.h"
#include <string>

class BusStop
{
private:
    std::queue<Passenger> Passengers;
    double avg_interarrival_time;
    double avg_bus_headway;
    int freeSeats;
    
    int PassengerCount = 0;
    int BoardingCount = 0;
    int MinibusCount = 0;
    double TotalWaitingTime = 0;
    int MaxQueueLength = 0;

    bool isTerminal;
    bool hasRun = false;
public:
    BusStop(double avg_interarrival_time,
        double avg_bus_headway, bool isterminal,int freeSeats);
    BusStop& operator=(const BusStop&) = delete;
    BusStop(const BusStop&) = delete;
    
    void ArrivePassenger(double arrivalTime, const std::string& stopName);

    void BoardPassengers(Minibus& minibus);

    void ArriveMinibus(Minibus& minibus, const std::string& stopName);
  
    double CalculateAverageWaitingTime() const;
    
    void RunSimulation(BusStop& secondStop, double simulationDuration,double travelTime);

    int GetPassengerCount() const;
    int GetBoardingCount() const;
    int GetMinibusCount() const;

    void DisplayStatistics(const std::string& stopName) const;

    void ExportStatisticsToFile(const std::string& filename,const std::string& stopName) const;
        

};