#pragma once

class Minibus
{
private:
	int freeSeats;
	double arrivalTime;
public:
	Minibus(int freeSeats,double arrivalTime);

	int GetFreeSeats() const;
	double GetArrivalTime() const;

	void UseSeat();
	
	void SetArrivalTime(double arrivalTime)
	{
		if(arrivalTime < 0)
			throw std::invalid_argument("Minibus arrival time cannot be negative");
		this->arrivalTime = arrivalTime;
	}

};