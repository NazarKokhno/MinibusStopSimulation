#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "BusStop.h"

BusStop::BusStop(double avg_interarrival_time,
    double avg_bus_headway, bool isterminal,int freeSeats)
    : avg_interarrival_time(avg_interarrival_time),
    avg_bus_headway(avg_bus_headway), isTerminal(isterminal),freeSeats(freeSeats),
    Passengers()
{
    if (avg_interarrival_time <= 0)
        throw std::invalid_argument("The average passenger arrival time must be greater than zero");
    if (avg_bus_headway <= 0)
        throw std::invalid_argument("The average minibus headway must be greater than zero");
    if (freeSeats < 0)
        throw std::invalid_argument("The minibus capacity cannot be negative");
}

void BusStop::ArrivePassenger(double arrivalTime)
{
    Passenger passenger(arrivalTime);
    Passengers.push(passenger);
    PassengerCount++;
    MaxQueueLength = std::max(MaxQueueLength,
        static_cast<int>(Passengers.size()));

    std::cout << "[Time " << arrivalTime << "] Passenger arrived. Waiting: "
        << Passengers.size() << std::endl;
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
    Minibus minibus(freeSeats, arrivalTime);
    MinibusCount++;
    
    int BoardedPassengers = BoardingCount;

    std::cout << "[Time " << arrivalTime << "] Minibus arrived." << std::endl;

    if (!isTerminal)
    {
        BoardPassengers(minibus);
        std::cout << "  Boarded: "
            << BoardingCount - BoardedPassengers << std::endl;
        std::cout << "  Still waiting: " << Passengers.size() << std::endl;
    }
    else
        std::cout << "  Terminal stop: boarding is not available." << std::endl;
}

double BusStop::CalculateAverageWaitingTime() const
{
    if (BoardingCount <= 0)
        throw std::runtime_error("Cannot calculate the average waiting time: no passengers have boarded");

    return TotalWaitingTime / BoardingCount;
}

void BusStop::RunSimulation(double simulationDuration)
{
    if (simulationDuration <= 0)
        throw std::invalid_argument("Simulation duration must be greater than zero.");

    if (hasRun)
        throw std::logic_error("Simulation has already been run.");

    hasRun = true;
    
    if (simulationDuration <= 0)
        throw std::invalid_argument("Simulation duration must be greater than zero.");

    double nextPassengerArrival = avg_interarrival_time;
    double nextMinibusArrival = avg_bus_headway;

    while (std::min(nextPassengerArrival, nextMinibusArrival) <= simulationDuration)
    {
        if (nextPassengerArrival > nextMinibusArrival)
        {
            if (nextMinibusArrival > simulationDuration)
                break;
            
            ArriveMinibus(nextMinibusArrival);
            
            nextMinibusArrival += avg_bus_headway;
        }
        else
        {
            if (nextPassengerArrival > simulationDuration)
                break;
            ArrivePassenger(nextPassengerArrival);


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
    std::cout << "\n========== SIMULATION RESULTS ==========\n";
    std::cout << "Total passengers: " << PassengerCount << std::endl;
    std::cout << "Boarded passengers: " << BoardingCount << std::endl;
    std::cout << "Waiting passengers: " << Passengers.size() << std::endl;

    if (PassengerCount > 0)
    {
        double servedPercentage =
            static_cast<double>(BoardingCount) / PassengerCount * 100.0;
        std::cout << "Served percentage: " << servedPercentage << "%" << std::endl;
    }
    else
    {
        std::cout << "Served percentage: 0%" << std::endl;
    }

    std::cout << "Minibuses arrived: " << MinibusCount << std::endl;
    std::cout << "Maximum queue length: " << MaxQueueLength << std::endl;
    std::cout << "Total waiting time: " << TotalWaitingTime << " minutes" << std::endl;

    if (BoardingCount > 0)
    {
        std::cout << "Average waiting time: "
            << CalculateAverageWaitingTime() << " minutes" << std::endl;
    }
    else
    {
        std::cout << "Average waiting time: N/A (no passengers boarded)" << std::endl;
    }
}
