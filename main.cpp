#include <iostream>
#include <exception>
#include "BusStop.h"

using namespace std;

int main()
{
    cout << "\n========== MINIBUS STOP SIMULATION ==========\n";

    int choice;

    do
    {
        try
        {
            cout << "1. New simulation" << endl;
            cout << "0. Exit" << endl;
            cout << "Your choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                {
                    double PassengerInterval;
                    double MinibusInterval;
                    double duration;
                    int MinibusCapacity;

                    cout << "Passenger arrival interval: ";
                    if (!(cin >> PassengerInterval))
                        throw invalid_argument("Invalid passenger interval.");
                    cout << "Minibus arrival interval: ";
                    if (!(cin >> MinibusInterval))
                        throw invalid_argument("Invalid minibus interval.");
                    cout << "Simulation duration: ";
                    if (!(cin >> duration))
                        throw invalid_argument("Invalid simulation duration.");
                    cout << "Minibus capacity: ";
                    if (!(cin >> MinibusCapacity))
                        throw invalid_argument("Invalid minibus capacity.");
                    BusStop stop(PassengerInterval, MinibusInterval, false, MinibusCapacity);

                    
                    int choice2;
                    cout << "\n1. Show results" << endl;
                    cout << "0. Back to main menu" << endl;
                    cout << "Your choice: ";
                    if (!(cin >> choice2))
                        throw invalid_argument("Invalid menu choice.");

                    switch (choice2)
                    {
                        case 1:
                        {
                            cout << "\n========== SIMULATION EVENTS ==========\n";
                            stop.RunSimulation(duration);
                            stop.RunSimulation(duration);
                            stop.DisplayStatistics();
                            break;
                        }

                        case 0:
                        {
                            break;
                        }
                        default:
                        {
                            cout << "Invalid choice. Please try again." << endl;
                            break;
                        }
                    }

                    break;
                }
                
                case 0:
                {
                    cout << "Goodbye!" << endl;
                    break;
                }
                
                default:
                {
                    cout << "Invalid choice. Please try again." << endl;
                    break;
                }
            }
        }
        catch (const exception& error)
        {
            cerr << "Error: " << error.what() << '\n';
            return 1;
        }
    } while (choice != 0);

    return 0;
}