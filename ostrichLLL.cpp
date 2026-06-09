/*
 *@author Ian Saxton
 *@course CS302 012
 *@date 4/19/2025
 *@description: the .cpp of the ostich LLL. Where the LLL will be implementd 
 *Which has basic recurisve funtions for adding and removing and displaying, but also allows for all oscriches to race
 *by working with the ostrich's derived node class
 */ 


#include "flightlessBird.h"
#include "ostrichLLL.h"
#include <iostream>
#include <cstring>

using namespace std;

//constructor
ostrichLLL::ostrichLLL() : head(nullptr){}

//destructor
ostrichLLL::~ostrichLLL()
{
	removeAll(head);
}

//public insert wrapper
bool ostrichLLL::insert(const ostrich& toAdd)
{
	return insert(head, toAdd);
}

//recursive insert
bool ostrichLLL::insert(ostrichNode*& current, const ostrich& toAdd)
{
	if ( !current)
	{
		current = new ostrichNode (toAdd);
		return true;
	}
		return insert(current->getNext(), toAdd);
}

//removal wrapper
bool ostrichLLL::removal(const std::string& name)
{
	return removal(head, name);
}

//recursive removal
bool ostrichLLL::removal(ostrichNode*& current, const std::string&name)
{
	if (!current) return false;

	if (current->hasName(name))
	{
		ostrichNode* temp = current;
		current = current->getNext();
		delete temp;
		return true;
	}
	return removal(current->getNext(),name);
}

//public display wrapper
void ostrichLLL::displayAll()const 
{
	displayAll(head);
}

//recursive display
void ostrichLLL::displayAll(ostrichNode* current) const
{
	if (!current) return;
	current->display();
	displayAll(current->getNext());
}

//public removeAll wrapper
void ostrichLLL::removeAll()
{
	removeAll(head);
	head = nullptr;
}

//recursive removeAll
void ostrichLLL::removeAll(ostrichNode*& current)
{
	if (!current) return;
	removeAll(current->getNext());
	delete current;
	current = nullptr;
}

//public  retrieval wrapper
ostrich* ostrichLLL::retrieval(const std::string& name)
{
	return retrieval(head, name);
}
//recursive retrieval
ostrich* ostrichLLL::retrieval(ostrichNode* current, const std::string& name)
{
	if (!current) return nullptr;
	if (current->hasName(name))
		return current;
	return retrieval(current->getNext(),name);
}

//public raceAll wrapper
void ostrichLLL::raceAll(obstacleCourseCLL& course)
{
	raceAll(head, course);
}

//recursive raceAll
void ostrichLLL::raceAll(ostrichNode* current, obstacleCourseCLL& course) {
    if (!current) return;

    std::cout << "\nNow racing: " << current->getName() << "\n";

    if (course.runCourseOstrich(current)) {
        std::cout << "Great work " << current->getName() << " finished the course!\n";
    } else {
        std::cout << "Sorry " << current->getName() << " failed the course.\n";
    }

    raceAll(current->getNext(), course);
}

