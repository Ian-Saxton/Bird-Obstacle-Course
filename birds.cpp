/*
 *@author: Ian Saxton
 *@course CS302
 *@date: 4/9/2025
 *@description: This is the .cpp where the base class flightlessBirds, will be 
 *initialized there is the constructor and initilization list, the copy constructor,
 *destructor assign opp, and destructor.  The special methods are display(), staminaUse() and getName()
 */


#include "flightlessBird.h"
#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

//flightlessBird class initilization. 
//constructor, and initilization list
flightlessBird::flightlessBird(const char* type)
{
	
	length = strlen(type);		//get lengthi
	birdType = new char[length+1];	//allocate memory for char +1 null term
	strcpy(birdType, type);			//copy string into memory
	stamina = 50;		//default stamina
	name = "Not named yet";		//default name
}

//copy constructor
flightlessBird::flightlessBird(const flightlessBird& obj)
{
	length = obj.length;		// get length
	birdType = new char[length + 1];	//dynamically allocate
	strcpy(birdType, obj.birdType);	//copy name into space
	
	stamina = obj.stamina; 	//copy stamina
	name = obj.name;	//copy name
}

//assignment operator
flightlessBird& flightlessBird::operator = (const flightlessBird& obj)
{
	if (this == &obj)		// check for self assignment
		return *this;
	if (birdType) 		//current object has a value
		delete[] birdType; //deallocate any dynamic memory

	length = obj.length;
	birdType = new char[length + 1];
	strcpy(birdType, obj.birdType);

	stamina = obj.stamina;
	name = obj.name;

	return *this;
}

//destructor
flightlessBird::~flightlessBird()
{
	if (birdType)
	{
		delete[] birdType;
		birdType = nullptr;
	}
}

//void display()
void flightlessBird::display()			
{
	std::cout << "Bird type: " << birdType << endl;
	std::cout << "Name    : " << name << endl;
	std::cout << "Stamina   : " << stamina << endl;
}

//void staminaUse()
void flightlessBird::staminaUse(const int& cost)
{
	stamina -= cost;

	if (stamina < 0)
		stamina = 0;
	std::cout << name << " used " << cost << " stamina.  Remaining stamina: " << stamina << endl;
}

//getName
std::string flightlessBird::getName() const 
{
	return name;
}


