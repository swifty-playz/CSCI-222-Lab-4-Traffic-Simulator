// Vehicle.cpp
#include "Vehicle.h"
#include "Road.h"
#include <string>
#include <ctime>
#include <cstdlib>
#include <vector>

// Vehicle methods
Vehicle::Vehicle(float w, float s, char l, int len)
{
	weight = w;
	speed = s;
	logo = l;
	length = len;
}
char Vehicle::getLogo() const
{
	return logo;
}
void Vehicle::setLocation(Place* loco) 
{ 
	places.push_back(loco); 
}
Place* Vehicle::getLocation() const 
{ 
	if (places.empty())
	{ return nullptr; }
	else { return places[0]; }
}
void Vehicle::setDirection(char d) 
{ 
	direction = d; 
}
char Vehicle::getDirection() const 
{ 
	return direction; 
}
void Vehicle::Move()
{
	if (places[0]->FreeToMove(direction))
	{
		Place* nextFront = places[0]->Next(direction);
		places.back()->occupant = nullptr;
		
		// Shift the places vector back by 1
		for (int i = places.size() - 1; i > 0; i--)
		{
			places[i] = places[i - 1];
		}
		places[0] = nextFront;
		nextFront->occupant = this;
	}
}
void Vehicle::exitStep()
{
	if (!places.empty())
	{
		places.back()->occupant = nullptr;
		places.pop_back();
	}
}
bool Vehicle::isExited() const
{ 
	return places.empty();
}
int Vehicle::getLength() const
{ 
	return length; 
}
Vehicle:: ~Vehicle() {}

// Car methods
Car::Car(float w, float s) : Vehicle(w, s, 'c', 2)	// Takes 2 road places
{
	setcolor();	// Automatically assign a random color from list of 12 colors
}
void Car::setcolor()
{
	vector<string> colors = {"red", "orange", "yellow", "green", "blue", "purple",
							"black", "grey", "white", "pink", "brown", "neon-green"};
	int random_num = rand() % colors.size();	// Picks 0 to 11
	color = colors[random_num];
}

// Truck methods
Truck::Truck(float w, float s, float cw, string d) : Vehicle(w, s, 't', 5)	// Takes 5 road places
{
	setcolor();	// Automatically assign a random color from list of 12 colors
	cargo_weight = cw;
	destination = d;
}
void Truck::setcolor()
{
	vector<string> colors = {"red", "orange", "yellow", "green", "blue", "purple",
							"black", "grey", "white", "pink", "brown", "neon-green"};
	int random_num = rand() % colors.size();	// Picks 0 to 11
	color = colors[random_num];
}

// Bus methods
Bus::Bus(float w, float s, int nop, string n) : Vehicle(w, s, 'b', 4)	// Takes 4 road places
{
	num_of_passengers = nop;
	name = n;
}

// Motorcycle methods
Motorcycle::Motorcycle(float w, float s, string n) : Vehicle(w, s, 'm', 1)	// Takes 1 road place
{
	brand_name = n;
}












