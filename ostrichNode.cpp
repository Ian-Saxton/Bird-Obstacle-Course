/*
 *@author Ian Saxton
 *@course CS302 012
 *@date 4/ 17/2025
 *@description: The implementation of the ostrichNode that works with the LLL
 */ 




#include "flightlessBird.h"
#include "ostrichLLL.h"
#include <iostream>
#include <cstring>

using namespace std;

//constructor from ostrich
ostrichNode::ostrichNode(const ostrich& obj)
	:ostrich(obj), next(nullptr){}

//copy constructor
ostrichNode::ostrichNode(const ostrichNode& obj) 
	:ostrich(obj), next(nullptr) {}

//assignment operator
ostrichNode& ostrichNode::operator=(const ostrichNode& obj) 
{
	if (this == &obj)
		return *this;
	ostrich::operator=(obj);
	next = nullptr;
	return *this;
}

//destructor
ostrichNode::~ostrichNode()
{
	next = nullptr;
}

//getNext
 ostrichNode*& ostrichNode::getNext()
{
	return next;
}

//setNext
void ostrichNode::setNext(ostrichNode * newNext)
{
	next = newNext;
}
//a bool to check if it has a name
bool ostrichNode::hasName(const std::string& to_check) const
{
	return name == to_check;
}
