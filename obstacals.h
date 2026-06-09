/*
 *@author Ian Saxton
 @course CS302 012
 *@date 4/17/2025
 *
 * @description: this is for the obsticale course CLL and the node for it to interact with my judge class
 */

#ifndef OBSTACLECOURSECLL_H
#define OBSTACLECOURSECLL_H

#include "flightlessBird.h"
#include <iostream>
#include <cstring>
#include <string>

// Define obstacle types that match each bird's abilities
enum obstacleType {
    // Ostrich obstacles
    NO_OBSTACLE = 0,  //a fallback return
    HURDLE = 1,     // requires jump()
    BOULDER = 2,    // requires kick()
    SPEED_ZONE = 3, // requires accelerate()
    
    // Penguin obstacles
    DIVE_POOL = 4,  // requires dive()
    ICE_SLIDE = 5,  // requires iceSlide()
    AGILITY_ZONE = 6, // requires agileSwimming()
    
    // Peacock obstacles
    STRUT_ZONE = 7,  // requires strut()
    POSE_PLATFORM = 8, // requires pose()
    RAZZLE_ZONE = 9   // requires oleRazzleDazzle()
};

// Node for the circular linked list
class courseNode 
{
public:
    courseNode(obstacleType type);
    courseNode(const courseNode& obj);  // Copy constructor
    ~courseNode();
    void setNext(courseNode* next);
    courseNode* getNext() const;
    obstacleType getType() const;
    
private: 
    obstacleType type;
    courseNode* next;
};

// Circular Linked List for the obstacle course
class obstacleCourseCLL 
{
public:
    // Constructors and destructor
    obstacleCourseCLL();
    obstacleCourseCLL(const obstacleCourseCLL& obj);  // Copy constructor
    ~obstacleCourseCLL();

    // Assignment operator
    obstacleCourseCLL& operator=(const obstacleCourseCLL& obj);

    //the insert obstical method
    bool insertObstacle(obstacleType type);
    //remove obstacle wrapper
    bool removeObstacle(int position);
    //display course wrapper
    void displayCourse() const;
    //remove all the obstacles wrapper
    void removeAllObstacles();
    obstacleType getObstacleType(int position) const;
    
    // Competition functions
    //ostrich
    bool runCourseOstrich(ostrich* competitor);
    //penguin
    bool runCoursePenguin(penguin* competitor);
    void generateRandomCourse(int numObstacles, int minType = 1, int maxType = 3);
    
private:
    courseNode* rear{nullptr};
    int courseLength;  //length of course
    // Recursive helper functions
    void copy(courseNode*& dest, const courseNode* src, const courseNode* src_rear);
    void displayCourse(courseNode* current) const;
    void removeAllObstacles(courseNode*& current);
    bool removeObstacle(courseNode*& current, int position, int& currentPos);
    obstacleType getObstacleType(courseNode* current, int position, int currentPos) const;
    //ostrich
    bool runCourseOstrich(courseNode* current, ostrich* competitor, bool isFirst) const;
    //penguin
    bool runCoursePenguin(courseNode* current, penguin* competitor, bool isFirst) const;
    bool insertObstacle(courseNode*& current, obstacleType type);
};

#endif


