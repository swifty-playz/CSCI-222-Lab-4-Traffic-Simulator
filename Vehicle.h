// Vehicle.h
#ifndef VEHICLE_H
#define VEHICLE_H
#include "Road.h"
#include <string>
#include <vector>
using namespace std;

// Vehicle class
class Vehicle
{
public:
	Vehicle(float w, float s, char l, int len);
	
	void setweight(float w);
	void setspeed(float s);
	
	float getweight() const;
	float getspeed() const;
	
	char getLogo() const;
	
	void setLocation(Place* loco);
	Place* getLocation() const;
	
	void setDirection(char d);
	char getDirection() const;
	
	void Move();
	
	void exitStep();
	bool isExited() const;
	
	int getLength() const;
	
	virtual ~Vehicle();
private:
	//Place* location = nullptr;
	vector<Place*> places;	// places[0] = front, places[length - 1] = back
	int length;
	float speed;
	float weight;
	char logo;
	char direction;
};

// Car class
class Car : public Vehicle
{
public:
	Car(float w, float s);
	void setcolor();
private:
	string color;
};

// Truck class
class Truck : public Vehicle
{
public:
	Truck(float w, float s, float cw, string d);
	void setcolor();
private:
	string color;
	float cargo_weight;
	string destination;
};

// Bus class
class Bus : public Vehicle
{
public:
	Bus(float w, float s, int nop, string n);
private:
	string name;
	int num_of_passengers;
};

// Motorcycle class
class Motorcycle : public Vehicle
{
public:
	Motorcycle(float w, float s, string n);
private:
	string brand_name;
};

#endif
