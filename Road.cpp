// Road.cpp
#include "Road.h"
#include "Vehicle.h"
#include <string>
#include <iostream>
#include <vector>

Place::Place(int prow, int pcol) 
{ 
	row = prow;
	col = pcol;
	north = nullptr;
	south = nullptr;
	east = nullptr;
	west = nullptr;
}
Place* Place::Next(char direction) const
{
	if (direction == 'N') return north;
	else if (direction == 'S') return south;
	else if (direction == 'E') return east;
	else if (direction == 'W') return west;
	return nullptr;
}
bool Place::FreeToMove(char direction) const
{
	Place* target = Next(direction);
	
	if (target == nullptr)
	{ 
		return false; 
	}
	
	return (target->occupant == nullptr && target->isOpen);
}


Road::Road(int length, int startRow, int startCol, char dir)
{
	direction = dir;
	Place* prev = nullptr;
	
	for (int i = 0; i < length; i++)
	{
		Place* p = nullptr;
		if (dir == 'N')
		{ p = new Place(startRow - i, startCol); }
		else if (dir == 'S')
		{ p = new Place(startRow + i, startCol); }
		else if (dir == 'E')
		{ p = new Place(startRow, startCol + i); }
		else if (dir == 'W')
		{ p = new Place(startRow, startCol - i); }
		
		// Link the previous Place's directional pointer to this new Place
		if (prev != nullptr)
		{
			if (dir == 'N')
			{ prev->north = p; }
			else if (dir == 'S')
			{ prev->south = p; }
			else if (dir == 'E')
			{ prev->east = p; }
			else if (dir == 'W')
			{ prev->west = p; }
		}
		
		road.push_back(p);
		prev = p;
	}
}
Place* Road::getEntry() const 
{ 
	return road.front(); 
}
Place* Road::getPlace(int index) const
{	
	auto it = road.begin();
	advance(it, index);	// Moves iterator forward by 'index' steps
	return *it;
}
void Road::print_road() const
{
	for (const auto& spot : road)
	{
		if (spot->occupant != nullptr)
		{
			cout << spot->occupant->getLogo();
		}
		else
		{
			cout << "-";
		}
	}
	cout << endl;
}
char Road::getDirection() const
{
	return direction;
}
void Road::drawToGrid(vector<string>& grid) const
{
	for (Place* spot : road)
	{
		if (spot->occupant != nullptr)
		{
			grid[spot->row][spot->col] = spot->occupant->getLogo();
		}
		else if (grid[spot->row][spot->col] == ' ')
		{
			grid[spot->row][spot->col] = '.';	// Empty asphalt square
		}
	}
}
void Road::replacePlace(int index, Place* shared)
{
	auto it = road.begin();
	advance(it, index);
	
	Place* oldPlace = *it;
	Place* prev = getPlace(index - 1);
	Place* next = getPlace(index + 1);
	
	if (direction == 'N')
	{
		prev->north = shared;
		shared->north = next;
	}
	else if (direction == 'S')
	{
		prev->south = shared;
		shared->south = next;
	}
	else if (direction == 'E')
	{
		prev->east = shared;
		shared->east = next;
	}
	else if (direction == 'W')
	{
		prev->west = shared;
		shared->west = next;
	}
	
	*it = shared;
	delete oldPlace;
}
// Destructor
Road::~Road()
{
	for (Place* spot : road)
	{
		if (spot == nullptr)
		{
			continue;
		}
		
		int outgoingLinks = (spot->north != nullptr) +
							(spot->south != nullptr) +
							(spot->east != nullptr) +
							(spot->west != nullptr);
		
		if (outgoingLinks > 1)
		{
			if (direction == 'N')
			{ spot->north = nullptr; }
			else if (direction == 'S')
			{ spot->south = nullptr; }
			else if (direction == 'E')
			{ spot->east = nullptr; }
			else if (direction == 'W')
			{ spot->west = nullptr; }
		}
		else
		{
			delete spot;
		}
	}
	
	road.clear();
}
