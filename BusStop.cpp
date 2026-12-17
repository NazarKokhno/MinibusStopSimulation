#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "BusStop.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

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

void BusStop::ArrivePassenger(double arrivalTime, const std::string& stopName)
{
    Passenger passenger(arrivalTime);
    Passengers.push(passenger);
    PassengerCount++;
    MaxQueueLength = std::max(MaxQueueLength,
        static_cast<int>(Passengers.size()));

    std::cout << "[Time " << arrivalTime << "] " << stopName
        << ": passenger arrived. Queue: " << Passengers.size() << std::endl;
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

void BusStop::ArriveMinibus(Minibus& minibus, const std::string& stopName)
{
    double arrivalTime = minibus.GetArrivalTime();
    MinibusCount++;

    int boardedBefore = BoardingCount;

    std::cout << "[Time " << arrivalTime << "] " << stopName
        << ": minibus arrived." << std::endl;

    if (!isTerminal)
    {
        BoardPassengers(minibus);
        std::cout << " Boarded: " << BoardingCount - boardedBefore
            << ", free seats: " << minibus.GetFreeSeats()
            << ", queue: " << Passengers.size() << std::endl;
    }
    else
        std::cout << " Terminal stop: boarding is not available." << std::endl;
}

double BusStop::CalculateAverageWaitingTime() const
{
    if (BoardingCount <= 0)
        throw std::runtime_error("Cannot calculate the average waiting time: no passengers have boarded");

    return TotalWaitingTime / BoardingCount;
}

void BusStop::RunSimulation(BusStop& secondStop, double simulationDuration, double travelTime)
{
    if (simulationDuration <= 0)
        throw std::invalid_argument("Simulation duration must be greater than zero.");

    if (travelTime < 0)
        throw std::invalid_argument("Travel time cannot be negative.");

    if (hasRun)
        throw std::logic_error("Simulation has already been run.");

    hasRun = true;

    enum class Event
    {
        PassengerAtFirstStop,
        PassengerAtSecondStop,
        MinibusAtFirstStop,
        MinibusAtSecondStop
    };

    double nextPassengerAtFirstStop = avg_interarrival_time;
    double nextPassengerAtSecondStop = secondStop.avg_interarrival_time;

    double nextMinibusAtFirstStop = avg_bus_headway;
    double nextMinibusAtSecondStop = avg_bus_headway + travelTime;

    std::queue<int> seatsOnMinibuses;

    while (true)
    {
        double eventTime = simulationDuration + 1;
        Event nextEvent = Event::PassengerAtFirstStop;

        auto considerEvent = [&](double time, Event event)
            {
                if (time < eventTime && time <= simulationDuration)
                {
                    eventTime = time;
                    nextEvent = event;
                }
            };

        considerEvent(nextPassengerAtFirstStop, Event::PassengerAtFirstStop);
        considerEvent(nextPassengerAtSecondStop, Event::PassengerAtSecondStop);
        considerEvent(nextMinibusAtFirstStop, Event::MinibusAtFirstStop);

        if (!seatsOnMinibuses.empty())
            considerEvent(nextMinibusAtSecondStop, Event::MinibusAtSecondStop);

        if (eventTime > simulationDuration)
            break;

        switch (nextEvent)
        {
        case Event::PassengerAtFirstStop:
            ArrivePassenger(eventTime, "Stop 1");
            nextPassengerAtFirstStop += avg_interarrival_time * (0.9 + (rand() % 21) / 100.0);
            break;

        case Event::PassengerAtSecondStop:
            secondStop.ArrivePassenger(eventTime, "Stop 2");
            nextPassengerAtSecondStop += secondStop.avg_interarrival_time * (0.9 + (rand() % 21) / 100.0);
            break;

        case Event::MinibusAtFirstStop:
        {
            Minibus bus(freeSeats, eventTime);
            ArriveMinibus(bus, "Stop 1");

            if (eventTime + travelTime <= simulationDuration)
                seatsOnMinibuses.push(bus.GetFreeSeats());

            nextMinibusAtFirstStop += avg_bus_headway;
            break;
        }

        case Event::MinibusAtSecondStop:
        {
            Minibus bus(seatsOnMinibuses.front(), eventTime);
            seatsOnMinibuses.pop();

            secondStop.ArriveMinibus(bus, "Stop 2");

            nextMinibusAtSecondStop += avg_bus_headway;
            break;
        }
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

void BusStop::DisplayStatistics(const std::string& stopName) const
{
    std::cout << "\n========== " << stopName << " ==========\n";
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

void BusStop::ExportStatisticsToFile(const std::string& filename,const std::string& stopName) const
{
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open())
        throw std::runtime_error("Failed to open file for writing.");

    file << "\n========== " << stopName << " ==========\n";
    file << "Total passengers: " << PassengerCount << std::endl;
    file << "Boarded passengers: " << BoardingCount << std::endl;
    file << "Waiting passengers: " << Passengers.size() << std::endl;

    if (PassengerCount > 0)
    {
        double servedPercentage =
            static_cast<double>(BoardingCount) / PassengerCount * 100.0;
        file << "Served percentage: " << servedPercentage << "%" << std::endl;
    }
    else
    {
        file << "Served percentage: 0%" << std::endl;
    }

    file << "Minibuses arrived: " << MinibusCount << std::endl;
    file << "Maximum queue length: " << MaxQueueLength << std::endl;
    file << "Total waiting time: " << TotalWaitingTime << " minutes" << std::endl;

    if (BoardingCount > 0)
    {
        file << "Average waiting time: "
            << CalculateAverageWaitingTime() << " minutes" << std::endl;
    }
    else
    {
        file << "Average waiting time: N/A (no passengers boarded)" << std::endl;
    }

}
