/*
 *@author: Ian Saxton
 *@date: 4/9/2025
 *@course: CS302 012
 *@description: This is the file where the derived class ostrich, will be
 *initialized
 */


#include "flightlessBird.h"
#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>
using namespace std;


                  
//ostrich derived class implementaion.
//
ostrich::ostrich(const std::string& newName)
        :flightlessBird("ostrich"), topSpeed(40), endurance(5), recovery(5)  //initialization list
{
        name = newName;
        stamina = 80;
}

//copy constructor
ostrich::ostrich(const ostrich& obj)
        : flightlessBird(obj), topSpeed(obj.topSpeed), endurance(obj.endurance), recovery(obj.recovery)
{}

//assignmenet operator
ostrich& ostrich::operator=(const ostrich& obj)
{
        if (this == &obj)
                return *this;

        flightlessBird::operator=(obj);

        topSpeed = obj.topSpeed;
        endurance = obj.endurance;
        recovery = obj.recovery;

        return *this;
}

//destructor
ostrich::~ostrich()
{}

//bool jump
bool ostrich::jump(const bool& useEndurance)
{

	std::cout << "A large hurdle is coming up in the track,\n";

        if (stamina < 10)
        {
                std::cout << name << " is too tired to jump. \n";
                return false;
        }

        int successChance = 80;

        if (useEndurance && endurance > 0)              //use endurance if you have it
        {
                std::cout << name << " digs into their well of endurance to power their jump!\n";
                successChance += 10;                    //increase the chance of making the jump
                endurance--;                    //burn a endurance point.
        }

        int chance = rand()% 100;
        if (chance < successChance)
	{
      
                std::cout << name << " jumps over the obstcale! \nAwesome!\n";
                staminaUse(10);
                return true;
        }
                else
                {
                        std::cout << name << " totally tripped up on that jump!\n";
                        staminaUse(10);
                        recovery--;
                        return false;
                }
}      


//bool kick
bool ostrich::kick(const bool& useEndurance)
{
	std::cout << "A large boulder is coming up in the track,\n";

        if(stamina < 2)
        {
                std::cout << name << " is too tired to kick.\n";
                return false;
        }

	staminaUse(2);

                int successChance = 50;

        if (useEndurance && endurance > 0)              //use endurance if you have it
        {
                std::cout << name << " digs into their well of endurance to power their kick!\n";
                successChance += 10;                    //increase the chance of making the jump
                endurance--;                    //burn a endurance point.
        }

        int chance = rand() % 100;
        if (chance < successChance)
        {
                std::cout << name << " delivers a super powerful kick, that sunders the boulder!\n";
                staminaUse(15);
                return true;
        }
        else
        {
                std::cout << name << "'s kick bounces off the boulder and the judges are not impressed...\n";
                        staminaUse(15);
                        recovery--;
                        return false;
        }
}

//accelerate
int ostrich::accelerate(const bool & useEndurance)
{
	std::cout << "A track filled with traps is coming up on the track, how many can " << name << " avoid??\n";

        if (stamina < 2)
        {
                std::cout << name << "it is too tired to accelerate through the traps.\n";
		return 0;
        }

	staminaUse(2);

        int trapTokens = 0;
        int bonus = 0;

        if (useEndurance && endurance > 0)		//use endurance if you have it
        {
                std::cout << name << " channels their endurance for a speed burst!\n";
                bonus = 10;
                endurance--;
        }
        //5 traps in the tunnel to avoid
        for ( int i = 0; i < 5; ++i)
        {
                int chance = rand() % 100;
                int passThreshold = topSpeed + bonus;

                if (chance > passThreshold) {
                        trapTokens++;   //failed the check
                }
        }

        //score calculation
        int score = 100 - (trapTokens * 20); //0, 20, 40, 60, 80, 100
        if (score < 0) score = 0;               //just incase theres any sillyness

        std::cout << name << " finishes the tunnel with " << trapTokens << " traps activated.  Score: " << score << endl;
        return score;
}

