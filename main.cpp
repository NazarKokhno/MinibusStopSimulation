#include <iostream>
#include <exception>
#include "BusStop.h"

using namespace std;

int main()
{
    srand(time(nullptr));

    cout << "\n========== MINIBUS STOP SIMULATION ==========\n";
    int choice;

    do
    {
        try
        {
            cout << "\n1. New simulation" << endl;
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
                    double travelTime;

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
                    cout << "Travel time between stops: ";
                    if (!(cin >> travelTime))
                        throw invalid_argument("Invalid travel time.");
                   if (travelTime > duration)
                       throw invalid_argument("Travel time must not exceed simulation duration.");


                    BusStop stop1(PassengerInterval, MinibusInterval, false, MinibusCapacity);
                    BusStop stop2(PassengerInterval, MinibusInterval, false, MinibusCapacity);


                    int choice2;
                    cout << "\n1. Show results" << endl;
                    cout << "2. Export results to file" << endl;
                    cout << "0. Back to main menu" << endl;
                    cout << "Your choice: ";
                    if (!(cin >> choice2))
                        throw invalid_argument("Invalid menu choice.");

                    switch (choice2)
                    {
                        case 1:
                        {
                            cout << "\n========== SIMULATION EVENTS ==========\n";
                            stop1.RunSimulation(stop2, duration, travelTime);
                            stop1.DisplayStatistics("Stop 1");
                            stop2.DisplayStatistics("Stop 2");
                            break;
                        }
                        case 2:
                        {
                            stop1.RunSimulation(stop2, duration, travelTime);
                            stop1.ExportStatisticsToFile("statistics.txt", "Stop 1");
                            stop2.ExportStatisticsToFile("statistics.txt", "Stop 2");
                            cout << "Statistics saved to statistics.txt" << endl;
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