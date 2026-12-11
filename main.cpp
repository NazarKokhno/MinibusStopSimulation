#include <iostream>
#include <exception>
#include "BusStop.h"

using namespace std;

int main()
{
    try
    {
        double PassengerInterval;
        double MinibusInterval;
        double duration;
        int MinibusCapacity;


        cout << "\n===== MINIBUS STOP SIMULATION =====" << endl;
        cout << "Passenger interval: ";
        if (!(cin >> PassengerInterval))
            throw invalid_argument("Invalid passenger interval.");
        cout << "Minibus interval: ";
        if (!(cin >> MinibusInterval))
            throw invalid_argument("Invalid minibus interval.");
        cout << "Simulation duration: ";
        if (!(cin >> duration))
            throw invalid_argument("Invalid simulation duration.");
        cout << "Minibus capacity: ";
        if (!(cin >> MinibusCapacity))
            throw invalid_argument("Invalid minibus capacity.");
        BusStop stop(PassengerInterval, MinibusInterval, false, MinibusCapacity);

        cout << "\n ===== RESULTS ===== \n";

        stop.RunSimulation(duration);
        stop.DisplayStatistics();
    }
    catch (const exception& error)
    {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}