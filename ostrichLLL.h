/*
 *@author Ian Saxton
 *@course CS302 012
 *@date 4/19/2025
 *@description: The .h for the ostrich LLL which has basic LLL recurive funtions like insert remove and display
 *but also allows for the CLL to race many ostriches
 */ 


#ifndef OSTRICHLLL_H
#define OSTRICHLLL_H


#include "flightlessBird.h"
#include "obstacleCourseCLL.h"
#include <iostream>
#include <cstring>

class ostrichLLL
{
public:
	ostrichLLL();
	~ostrichLLL();
	//wrappers of the classics
	bool insert(const ostrich& toAdd);
	bool removal(const std::string& name);
	void displayAll() const;
	void removeAll();

	ostrich* retrieval( const std::string& name);
	// the method that lets the CLL race all the ostriches intered in the event
	void raceAll(obstacleCourseCLL& course);

private:
	ostrichNode* head;

	//recursive helpers
	bool insert(ostrichNode*& current, const ostrich& toAdd);
	bool removal(ostrichNode*& current, const std::string& name);
	void displayAll(ostrichNode* current) const;
	void removeAll(ostrichNode* & current);
	ostrich* retrieval(ostrichNode* current, const std::string& name);
	void raceAll(ostrichNode* current, obstacleCourseCLL& course);
};


#endif
