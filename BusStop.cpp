#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <algorithm>
#include "BusStop.h"



BusStop::BusStop(double avg_interarrival_time,
    double avg_bus_headway, bool isterminal)
    : avg_interarrival_time(avg_interarrival_time),
    avg_bus_headway(avg_bus_headway), isTerminal(isterminal),
    Passengers()
{
    if (avg_interarrival_time <= 0)
        throw std::invalid_argument("The average passenger arrival time must be greater than zero");
    if (avg_bus_headway <= 0)
        throw std::invalid_argument("The average minibus headway must be greater than zero");
}

void BusStop::ArrivePassenger(double arrivalTime)
{
    Passenger passenger(arrivalTime);
    Passengers.push(passenger);
    PassengerCount++;
}

void BusStop::BoardPassengers(Minibus& minibus)
{
    while (!Passengers.empty() && minibus.GetFreeSeats() > 0)
    {
        Passenger& passenger = Passengers.front();
        passenger.SetBoardingTime(minibus.GetArrivalTime());

        TotalWaitingTime +=
            passenger.GetBoardingTime() - passenger.GetArrivalTime();

        Passengers.pop();

        BoardingCount++;

        minibus.UseSeat();
    }
    
}

void BusStop::ArriveMinibus(double arrivalTime)
{
    int freeSeats = std::rand() % 17;

    Minibus minibus(freeSeats,arrivalTime);
    MinibusCount++;

    if (!isTerminal)
    {
        BoardPassengers(minibus);
    }
}

double BusStop::CalculateAverageWaitingTime() const
{
    if (BoardingCount <= 0)
        throw std::runtime_error("Cannot calculate the average waiting time: no passengers have boarded");

    return TotalWaitingTime / BoardingCount;
}

void BusStop::RunSimulation(double simulationDuration)
{
    double currentTime = 0;
    double nextPassengerArrival = avg_interarrival_time;
    double nextMinibusArrival = avg_bus_headway;

    while (std::min(nextPassengerArrival, nextMinibusArrival) <= simulationDuration)
    {
        if (nextPassengerArrival > nextMinibusArrival)
        {
            if (nextMinibusArrival > simulationDuration)
                break;
            
            currentTime = nextMinibusArrival;
            ArriveMinibus(currentTime);
            
            nextMinibusArrival += avg_bus_headway;
        }
        else
        {
            if (nextPassengerArrival > simulationDuration)
                break;
            currentTime = nextPassengerArrival;
            ArrivePassenger(currentTime);

            nextPassengerArrival += avg_interarrival_time;
        }
    }
}

int BusStop::GetPassengerCount() const
{
    return PassengerCount;
}

int BusStop::GetBoardingCount() const
{
    return BoardingCount;
}

int BusStop::GetMinibusCount() const
{
    return MinibusCount;
}

void BusStop::DisplayStatistics() const
{
    std::cout << "Passengers: " << PassengerCount << std::endl;
    std::cout << "Boarded: " << BoardingCount << std::endl;
    std::cout << "Waiting: " << PassengerCount - BoardingCount << std::endl;
    std::cout << "Minibuses: " << MinibusCount << std::endl;
    try
    {
        std::cout << "Average waiting time: "
            << CalculateAverageWaitingTime() << std::endl;
    }
    catch (const std::runtime_error& error)
    {
        std::cout << error.what() << std::endl;
    }
}
