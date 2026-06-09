/*@author: Ian Saxton
 *@course CS 302 012
 *@date: 4/13/2025
 *discription: The implementation for the derived class for peacock
 */


#include "flightlessBird.h"
#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>

using namespace std;

//constructor and intialization list
peacock::peacock(const std::string& newName, const char* trait)
	:flightlessBird("peacock"), temper(0), uneasy(0)
{
	name = newName;
	stamina = 0;
	personality = new char[strlen(trait) + 1];
	strcpy(personality, trait);
}

//copy constructor
peacock::peacock(const peacock& obj)
	:flightlessBird(obj), temper(obj.temper), uneasy(obj.uneasy)
{
	personality = new char[strlen(obj.personality) + 1];
	strcpy(personality, obj.personality);
}

//assignment operator
peacock& peacock::operator=(const peacock& obj) 
{
	if( this == &obj)
		return *this;

	flightlessBird::operator=(obj);
	temper = obj.temper;
	uneasy = obj.uneasy;

	delete[] personality;
	personality = new char[strlen(obj.personality) +1];
	strcpy(personality, obj.personality);

	return *this;
}
//destructor
peacock::~peacock()
{
	delete[] personality;
	personality = nullptr;
} 

//strut
bool peacock::strut() 
{ 
	std::cout << name << " approaches the runway, lets see them strut their stuff!\n"; 

       if (stamina < 2)
       {
       	std::cout << name << " is to tired to strut.\n";
	uneasy++;
	return false;
       }
	staminaUse(2);
	
	int baseChance = 60;
	int successChance = baseChance + temper * 5; 	//temper giving a success roll modifier

	int stumble = rand() % 100;
	if (stumble < successChance)
	{
		std::cout << name << " struts with dazzling confidence across the arena!\n";
		return true;
	}
	else
	{
		std::cout << name << " stumbles awkawardly during their strut... \n";
		uneasy++;
		return false;
	}
}

//pose
int peacock::pose()
{
	std::cout << "How well will " << name << " fair under the pose competition?\n"; 
	if ( stamina < 5)
	{
		std::cout << name << " is too tired to pose.\n";
		uneasy++;
		return 0;
	}

	staminaUse(5);

	int baseScore = rand() % 11; 			
	int finalScore = baseScore + temper;

	if ( finalScore > 10)
	finalScore = 10;
	
	std::cout << name << " strikes a pose!  The judges score it: " << finalScore << "/10\n";

	if (finalScore < 5)
	{
		std::cout << "The judges looked unimpressed...\n";
		uneasy++;
	}
	else if (finalScore >= 9) 
	{
		std::cout << "Thunderous applause!\n";
	}
	else
	{
		std::cout << name << " did okay.  A decent pose.\n";
	}
	return finalScore;
}

//oleRazzleDazzle
bool peacock::oleRazzleDazzle()
{

	std::cout << "When peacocks spread their feathers it is called a train-rattling, lets see how " << name << " does in a train display!\n";
	if (stamina < 3)
	{
		std::cout << name << " is too tired to hit em with the ole razzle dazzle.\n";
		uneasy++;
	}

	staminaUse(3);

	int baseChance = 40;
	int successChance = baseChance + (temper * 5);

	int roll = rand() % 100;

	std::cout << name << " attempts to hit the judges with the ole razzle dazzle in the Feather Flare obsticale!\n";

	if (roll < successChance)
	{
		std::cout << name << " nails it and flares their feathers perfectly!\n";
		return true;
	}
	else 
	{
		std::cout << name << " missteps during the flare, and feathers fall, the judges GASPED!\n";
		return false;
	}
}








































