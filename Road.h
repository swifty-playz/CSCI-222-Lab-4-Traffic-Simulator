// Road.h
#ifndef ROAD_H
#define ROAD_H
#include <string>
#include <list>
#include <vector>
using namespace std;

class Vehicle;	// Forward declaration

class Place
{
public:
	Place(int prow, int pcol);
	Place* Next(char direction) const;
	bool FreeToMove(char direction) const;
	
	Vehicle* occupant = nullptr;
	int row, col;
	bool isOpen = true;
private:
	Place* north;
	Place* south;
	Place* east;
	Place* west;
	
	friend class Road;
};

class Road
{
public:
	Road(int length, int startRow, int startCol, char dir);
	Place* getEntry() const;	// First place where a car enters
	Place* getPlace(int index) const;	// Returns pointer to a specified place
	void print_road() const;
	char getDirection() const;
	void drawToGrid(vector<string>& grid) const;
	void replacePlace(int index, Place* shared);
	~Road();	// Destructor
private:
	list<Place*> road;
	char direction;
};

#endif
