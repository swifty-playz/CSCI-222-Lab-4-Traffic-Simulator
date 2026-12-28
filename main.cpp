#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <list>
#include <ctime>
#include <cstdlib>
#include "Vehicle.h"
#include "Road.h"
#include <thread>
#include <chrono>
using namespace std;

const int ROWS = 20;
const int COLUMNS = 20;

class Place;
Vehicle* createRandomVehicle();

class TrafficLight
{
public:
	TrafficLight(Place* northEntry, Place* southEntry, Place* eastEntry, Place* westEntry);
	void Update();
	string getState() const;
	void applyGates();
private:
	vector<string> states;
	int stateIndex = 0;
	Place* nPlace;
	Place* sPlace;
	Place* ePlace;
	Place* wPlace;
};
TrafficLight::TrafficLight(Place* northEntry, Place* southEntry, Place* eastEntry, Place* westEntry)
{
	nPlace = northEntry;
	sPlace = southEntry;
	ePlace = eastEntry;
	wPlace = westEntry;
	
	const int YELLOW_TICKS = 6;
	int nsGreen = 0;
	int ewGreen = 0;
	
	cout << "Enter North/South green duration (suggested 8): ";
	cin >> nsGreen;
	cout << "Enter East/West green duration (suggested 8): ";
	cin >> ewGreen;
	
	for (int i = 0; i < nsGreen; i++)
	{ states.push_back("GR"); }
	for (int i = 0; i < YELLOW_TICKS; i++)
	{ states.push_back("YR"); }
	for (int i = 0; i < ewGreen; i++)
	{ states.push_back("RG"); }
	for (int i = 0; i < YELLOW_TICKS; i++)
	{ states.push_back("RY"); }
	
	applyGates();
}
void TrafficLight::Update()
{
	stateIndex = (stateIndex + 1) % states.size();
	applyGates();
}
string TrafficLight::getState() const
{ 
	return states[stateIndex]; 
}
void TrafficLight::applyGates()
{
	string curr = states[stateIndex];
	bool nsOpen = (curr[0] == 'G');
	bool ewOpen = (curr[1] == 'G');
	
	if (nPlace != nullptr)
	{ nPlace->isOpen = nsOpen; }
	if (sPlace != nullptr)
	{ sPlace->isOpen = nsOpen; }
	if (ePlace != nullptr)
	{ ePlace->isOpen = ewOpen; }
	if (wPlace != nullptr)
	{ wPlace->isOpen = ewOpen; }
}

class VehicleQueue
{
public:
	void updateAll(Road& road, int arrivalProb);	// Loops from head to tail to move cars
	bool isEmpty() const;
	int getExitedCount() const;
	~VehicleQueue();
private:
	void enqueue(Vehicle* v);	// Adds new vehicle at the tail
	Vehicle* dequeue();	// Removes vehicle from the head when it exits
	bool spawnVehicle(Road& road, Vehicle* v);

	queue<Vehicle*> vehicles;	// Queue for the vehicles (required)
	int exitedCount = 0;
};
void VehicleQueue::enqueue(Vehicle* v)
{
	vehicles.push(v);
}
Vehicle* VehicleQueue::dequeue()
{
	if (vehicles.empty())
	{
		return nullptr;
	}
	
	Vehicle* head = vehicles.front();	// Get the head (front of the queue)
	vehicles.pop();	// Remove the head from the queue
	return head;
}
void VehicleQueue::updateAll(Road& road, int arrivalProb)
{
	int count = vehicles.size();
	
	for (int i = 0; i < count; i++)
	{
		Vehicle* v = dequeue();	// Gets the vehicle at the front of the queue (removed)
		Place* curr = v->getLocation();	// Front bumper: places[0]
		
		if (curr == nullptr)
		{ 
			enqueue(v);
			continue; 
		}
		
		char direction = v->getDirection();
		Place* next = curr->Next(direction);
		
		// End of the road case: front bumper hits exit
		if (next == nullptr)
		{
			v->exitStep();	// Slides tail forward 
			
			// Only remove and delete once all places of the vehicle have exited
			if (v->isExited())
			{
				delete v;
				exitedCount++;
				continue;
			}
		}
		else
		{
			v->Move();
		}
		
		enqueue(v);
	}
	
	// Chance to spawn car
	// 1:n arrival roll independently on each lane
	if (rand() % arrivalProb == 0)
	{
		spawnVehicle(road, createRandomVehicle());
	}
}
int VehicleQueue::getExitedCount() const
{
	return exitedCount;
}
VehicleQueue::~VehicleQueue()
{
	while (!vehicles.empty())
	{
		delete vehicles.front();
		vehicles.pop();
	}
}
bool VehicleQueue::spawnVehicle(Road& road, Vehicle* v)
{
	if (v == nullptr) return false;
	
	char dir = road.getDirection();
	int len = v->getLength();
	
	// Gather the starting Places from entry forward
	vector<Place*> startSquares;
	Place* curr = road.getEntry();
	for (int i = 0; i < len; i++)
	{
		// Entrance is blocked or too short
		if (curr == nullptr || curr->occupant != nullptr)
		{
			delete v;
			return false;
		}
		startSquares.push_back(curr);
		curr = curr->Next(dir);
	}
	
	// Claims the squares for that vehicle
	v->setDirection(dir);
	for (Place* spot : startSquares)
	{
		spot->occupant = v;
	}
	
	// Add to car's places vector in front to back order
	for (int i = len - 1; i >= 0; i--)
	{
		v->setLocation(startSquares[i]);
	}
	
	// Add to the road's queue
	enqueue(v);
	
	return true;
}

void printGrid(const Road& n, const Road& s, const Road& e, const Road& w, const TrafficLight& light)
{
	vector<string> grid(ROWS, string(COLUMNS, ' '));
	
	n.drawToGrid(grid);
	s.drawToGrid(grid);
	e.drawToGrid(grid);
	w.drawToGrid(grid);
	
	string state = light.getState();	// "GR", "YR", "RG", or "RY"
	char nsChar = state[0];
	char ewChar = state[1];
	
	grid[8][8] = nsChar;	// Southbound
	grid[11][11] = nsChar;	// Northbound
	grid[11][8] = ewChar;	// Eastbound
	grid[8][11] = ewChar;	// Westbound
	
	for (const string& row : grid)
	{
		cout << row << endl;
	}
	
	cout << "==================================" << endl;
}

Vehicle* createRandomVehicle()
{
	int roll = rand() % 100;	// 0 to 99
	
	if (roll < 50)	// 50% Car (higher)
	{ 
		float carWeight = 2000.0f + (rand() % 2501);	// 2,000 to 4,500 lbs
		float carSpeed = 45.0f + (rand() % 21);	// 45 to 65
	
		return new Car(carWeight, carSpeed); 
	}
	if (roll < 75)	// 25% Motorcycle (medium)
	{ 
		// Pick random motorcycle brand name
		vector<string> motorcycleNames = {"Harley-Davidson", "Kawasaki", "Honda", "Yamaha", "Suzuki",
											"Ducati", "BMW", "Triumph", "KTM", "Indian"};
		string pickedBrand = motorcycleNames[rand() % motorcycleNames.size()];
		
		float motorcycleWeight = 350.0f + (rand() % 301);	// 350 to 650 lbs
		float motorcycleSpeed = 65.0f + (rand() % 11);	// 65-75
		
		return new Motorcycle(motorcycleWeight, motorcycleSpeed, pickedBrand); 
	}
	if (roll < 88)	// 13% Bus (lower)
	{ 
		// Get random school name or MBTA for bus, and the number of passengers
		vector<string> busNames = {"MBTA", "Palomar College", "MiraCosta College", "MSJC", "CSUSM", "SDSU",
									"UC San Diego", "UCLA", "MIT", "Boston University"};
		string pickedName = busNames[rand() % busNames.size()];
		int passengers = rand() % 41;	// 0 to 40 passengers
		
		float busWeight = 25000.0f + (rand() % 10001);	// 25,000 to 35,000 lbs
		float busSpeed = 30.0f + (rand() % 16);	// 30 to 45)
		
		return new Bus(busWeight, busSpeed, passengers, pickedName); 
	}
	// 12% Truck (lower)
	float truckWeight = 15000.0f + (rand() % 5001);	// 15,000 to 20,000
	float truckSpeed = 25.0f + (rand() % 16);	// 25 to 40
	float cargoWeight = 0.0f + (rand() % 45001);	// 0 to 45000
	
	vector<string> destinations = {"San Diego", "Los Angeles", "Riverside", "Murrieta", "Temecula",
									"San Marcos", "Phoenix", "Las Vegas", "Boston", "Seattle"};
	string pickedDestination = destinations[rand() % destinations.size()];
	
	return new Truck(truckWeight, truckSpeed, cargoWeight, pickedDestination);
}
	
int main()
{
	// Randomize
	srand(time(0));
	
	// Builds roads (and there Place nodes) and creates there VehicleQueues
	Road southRoad(20, 0, 9, 'S');
	VehicleQueue southQueue;
	Road northRoad(20, 19, 10, 'N');
	VehicleQueue northQueue;
	Road eastRoad(20, 10, 0, 'E');
	VehicleQueue eastQueue;
	Road westRoad(20, 9, 19, 'W');
	VehicleQueue westQueue;
	
	// Merge
	westRoad.replacePlace(10, southRoad.getPlace(9));
	eastRoad.replacePlace(9, southRoad.getPlace(10));
	eastRoad.replacePlace(10, northRoad.getPlace(9));
	westRoad.replacePlace(9, northRoad.getPlace(10));
	
	// Initialize the Traffic Light
	TrafficLight light(northRoad.getPlace(8), southRoad.getPlace(8), eastRoad.getPlace(8), westRoad.getPlace(8));
	
	int arrivalProbability = 6;	// Recommended chance
	cout << "Enter arrival probability n for 1:n per lane (suggested 6): ";
	cin >> arrivalProbability;
	if (arrivalProbability < 1)
	{
		arrivalProbability = 1;	// Guard against <= 0
	}
	
	int totalTicks;
	cout << "Enter total simulation ticks: ";
	cin >> totalTicks;
	
	// Run the Traffic Simulation for n ticks
	for (int tick = 0; tick < totalTicks; tick++)
	{
		cout << "Tick " << (tick + 1) << " | Light State (NS/EW): " << light.getState() << endl;
		
		printGrid(northRoad, southRoad, eastRoad, westRoad, light);
		
		// Tiny delay to make visuals easier to see and track
		this_thread::sleep_for(chrono::milliseconds(500));	// 500ms == half second
		cout << "\033[2J\033[H";	// Clear screen & jump cursor to top-left
		
		northQueue.updateAll(northRoad, arrivalProbability);
		southQueue.updateAll(southRoad, arrivalProbability);
		eastQueue.updateAll(eastRoad, arrivalProbability);
		westQueue.updateAll(westRoad, arrivalProbability);
		light.Update();
	}
	
	// Print the collected data of vehicles exiting each road (queue)
	cout << endl << "--- Vehicle Exited ---" << endl;
	cout << "Northbound: " << northQueue.getExitedCount() << endl;
	cout << "Southbound: " << southQueue.getExitedCount() << endl;
	cout << "Eastbound: " << eastQueue.getExitedCount() << endl;
	cout << "Westbound: " << westQueue.getExitedCount() << endl;
	
	return 0;
}
















