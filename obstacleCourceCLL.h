/*
 *@author Ian Saxton
 *@date 4/17/2025
 *
 * @discription: this is for the obsticale course CLL and the node from it to interact with my judge class
 */

#ifndef OBSTACLECOURSECLL_H
#define OBSTACLECOURSECLL_H

#include "flightlessBird.h"
#include "judge.h"
#include <iostream>
#include <cstring>
#include <string>

clasl courseNode {
public:
	courseNode(int type);
	~courseNode();
 	void setNext(courseNode* next);
	courseNode* getNext();
	int getType() const;
private: 
	int type;		//1= hurdle for a jump, 2 = kick for boulder
	courseNode* next;
};	

class obstacleCourceCLL
{
public:
	obstacleCourseCLL();
	~obstacleCourseCLL();

	bool insertObstacle( int obstacleType);  //1= jump, 2 = kick, etc
	


#endif

