/*
 *@author: Ian Saxton
 *@date: 4/12/2025
 *@course: CS302 012
 *@discripion: this is the file where the derived class penguin will be implemented
 *it has three methods, dive, iceSlide, and agileSwimming.
 */


#include "flightlessBird.h"
#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>

using namespace std;

//Penguin implmentaion
//constructor initialization list
penguin::penguin(const std::string& newName)
		:flightlessBird("penguin"), determined(8), lungCapacity(80), offTrack(false)
{
		name = newName;
		stamina = 80;
}	

//copy constructor
penguin::penguin(const penguin& obj)
	: flightlessBird(obj), determined(obj.determined), lungCapacity(obj.lungCapacity), offTrack(obj.offTrack)
{}

//assignment operator
penguin& penguin::operator = (const penguin& obj)
{
	if (this == &obj)
		return *this;

	flightlessBird::operator=(obj);

	determined = obj.determined;
	lungCapacity = obj.lungCapacity;
	offTrack = obj.offTrack;

	return *this;
}

//destructor
penguin::~penguin()
{}

//int dive
int penguin::dive(const bool& useDetermined)
{
	std::cout << "A dive contest is coming up in the obsticale course\n";
	if ( stamina < 2) 
	{
		std::cout << name << " is too tired to dive.\n";
		return 0;
	} 

	int depth = 0;

	for ( int i = 0; i < 5; ++i)
	{
		int chance = rand() % 100;
		if (chance < lungCapacity)
		{
			depth++;
		}
		else if (useDetermined && determined)
		{
			std::cout << name << " uses its determination to try again!\n";
			determined--;

			//reroll attempt
			if (chance < lungCapacity)
		       	{
				depth++;
			}
		}
	}
	std::cout << name << " dove to a depth level of " << depth << "00 out of 500 meters!\n";
	return depth;
}

//int iceslide
int penguin::iceSlide()
{

	std::cout << "A ice track has come up in the course, how will " << name << " fair?\n";
	if (stamina < 2)
	{
		std::cout << name << " is too tired to slide through the obsticale. \n";
		return 0; 
	}

	staminaUse(2);

	std::string directions[] = {"left", "straight", "right"};
	int maxMistakes = offTrack;
	int requiredChoices = offTrack + 2;	//challenge length
	int mistakeCount = 0;

	std::cout << name << " begins the dark tunnel ice slide...\n";

	for (int i = 0; i < requiredChoices; ++i) 
	{
		std::string badPath = directions[rand() % 3];
		std::string choice = directions[rand() % 3];  

		if (choice == badPath)
		{
			mistakeCount++;
		}
		else
		{}
		if ( mistakeCount > maxMistakes)
		{
			std::cout << name << " failed the slide after " << mistakeCount << " off-track turns.\n";
			return 0;
		}
	}
	int goodScore = (requiredChoices - mistakeCount) * (100/requiredChoices);
	std::cout << name << " completed the slide with with getting off track " << mistakeCount << "times, with a score of " << goodScore << endl;
		return goodScore;
}

//agileSwimming
int penguin::agileSwimming(const bool& useDetermined)
{

	std::cout << name << " comes up to a agile swimming test.\n";
	if (stamina < 2 )
	{
		std::cout << name << " is too tired to preform the swimcourse.\n";
		return 0;
	}
	
	staminaUse(2);

	const int totalSegments =5;
	int successCount = 0;

	std::cout << "\n" << name << " begins an elegan, agile swim through the obsticale course...\n";
	for (int i = 0; i < totalSegments; ++i)
	{
		int chance = rand() % 100;

		if (chance < 65)
		{
			std::cout << "Segment " << (i+1) << endl;
			successCount++;
			continue;
		}

		if (useDetermined && determined > 0)
		{
			std::cout << "Segent " << (i+1) << " :Sloppy, but " << name << " uses its determination to try again!\n";
			determined--;

			chance = rand() % 100;
			if (chance < 65)
			{
				std::cout << "The retry was successful!  What a comeback!\n";
				successCount++;
				continue;
			}
			else
			{
				std::cout << "Segment " << (i+1) << " : lacked grace.  No recovery. \n";
			}
		}
	}

		std::cout << name << " completed the swim with " << successCount << "out of " << totalSegments << " graceful segments. ";

		if ( successCount == totalSegments)
			std::cout << "Flawless!\n";
		else if (successCount >= 3)
			std::cout << "A decent swim\n";
		else
			std::cout << "Too clumsy, the judges are not impressed...\n";

		return successCount;
}








