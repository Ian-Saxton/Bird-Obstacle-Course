/*
 *@author Ian Saxton
 *@course CS302 012
 *@date 4/18/2025
 *
 *@description: The declariation of my penguinVector 
 */
 
#ifndef PENGUIN_VECTOR_H
#define PENGUIN_VECTOR_H


#include "flightlessBird.h"
#include "obstacleCourseCLL.h"
#include <vector>
#include <string>
#include <iostream>

class penguinVector 
{
public:
	penguinVector();	 //constructor
	~penguinVector(); 	//destructor

	void insert(const penguin& toAdd);		//insert a new penguin
	void displayAll() const;		//wrapper to display penguin
	void remove(const std::string& name);	//wrapper for remove
	void removeAll();			//wrapper for remove all
	void runAll(obstacleCourseCLL& course);  //wrapper for the run all penguins through the course
private:
	std::vector<penguin*> competitors;

	//recurisve helpers
	void displayAll(size_t index) const;
	void remove(size_t index, const std::string& name);
	void removeAll(size_t index);
	void runAll(size_t index, obstacleCourseCLL& course);
};	

#endif
