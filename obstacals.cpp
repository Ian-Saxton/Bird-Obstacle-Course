
/*
 *@author Ian Saxton
 *@course CS302 012
 *@date 4/18/2024
 *
 *@description: implements the obstacle course CLL, which then works with the LLL for the ostrich, and the STL vectos of the other two
 */

#include "flightlessBird.h"
#include "obstacleCourseCLL.h"

//courseNode constructor
courseNode::courseNode(obstacleType type) : type(type), next(nullptr) {}


//courseNode copy constructor 
courseNode::courseNode(const courseNode& source) : type(source.type), next(nullptr) {}

//courseNode destructor
courseNode::~courseNode()
{
	next = nullptr;
}

//courseNode setNext
void courseNode::setNext(courseNode* newNext)
{
	next = newNext;
}

//getNext
courseNode* courseNode::getNext() const
{
	return next;
}

//type of obstacle
obstacleType courseNode::getType() const
{
	return type;
}


//obstacleCourseCLL implementation
//constructor
obstacleCourseCLL::obstacleCourseCLL(): rear(nullptr), courseLength(0) {}

//copy constructor
obstacleCourseCLL::obstacleCourseCLL(const obstacleCourseCLL& obj) : rear(nullptr), courseLength(0)
{
	if (!obj.rear)
	       	return;
	copy(rear, obj.rear->getNext(), obj.rear);
	courseLength = obj.courseLength;
}

//assignment operator
obstacleCourseCLL& obstacleCourseCLL::operator=(const obstacleCourseCLL& obj)
{
	if (this == &obj)
		return *this;

	removeAllObstacles();  //cleans up the existing list
	
	if (!obj.rear)
		return* this;

	copy(rear, obj.rear->getNext(), obj.rear);
	courseLength = obj.courseLength;

	return *this;
}

//obstacle course destructor
obstacleCourseCLL::~obstacleCourseCLL()
{
	removeAllObstacles();
}

//Helper for deep copy
void obstacleCourseCLL::copy(courseNode*& dest, const courseNode* src, const courseNode* src_rear)
{
    if (!src) return;

    courseNode* temp = new courseNode(*src);

    if (!dest) {
	temp->setNext(temp);  // First node points to itself
        dest = temp;
    } 
    else
    {
        temp->setNext(dest->getNext());  // Insert at end
        dest->setNext(temp);             // Link circularly
        dest = temp;                     // Advance dest to new node
    }

    if (src == src_rear) {
        rear = dest;
        return;
    }

    courseNode* next_dest = dest->getNext();
    const courseNode* next_src = src->getNext();
    copy(next_dest, next_src, src_rear);
}


//insert obstacle wrapper
bool obstacleCourseCLL::insertObstacle(obstacleType type)
{
	if (!rear)
	{
		rear = new courseNode(type);		//first node in empty list
	rear->setNext(rear); 		//points to itself
	courseLength++;
	return true;
	}
	courseNode* start = rear->getNext();
	return insertObstacle(start, type);
}

// recursive helper
bool obstacleCourseCLL::insertObstacle(courseNode*& current, obstacleType type)
{
	if (current == rear)
	{
		courseNode* newNode = new courseNode(type);
		newNode->setNext(rear->getNext());  //point to the start of the list
		rear->setNext(newNode); 	//previous points to new
		rear = newNode;			//new node becoemes rear
		courseLength++;
		return true;
	}
	courseNode* next = current->getNext();
	return insertObstacle(next, type);
}


//display course wrapper
void obstacleCourseCLL::displayCourse() const
{
	if (!rear)
	{std::cout << "course is empty!" << std:: endl;
		return;
	}
	displayCourse(rear->getNext());
	std::cout << std::endl;
}

//display course recursive helper
void obstacleCourseCLL::displayCourse(courseNode* current) const
{
	if (current == this->rear)
	{
		std::cout << "Obstacle: " << current->getType();
		return;
	}
	std::cout << "Obstacle: " << current->getType() << "  ->  " << std::endl;
	displayCourse(current->getNext());
}

//remove all wrapper
void obstacleCourseCLL::removeAllObstacles()
{
	if (!rear) return;

	courseNode* start = rear->getNext();
	removeAllObstacles(start);
	rear = nullptr;
	courseLength = 0;
}

//recursive remove all helper
void obstacleCourseCLL::removeAllObstacles(courseNode*& current)
{
	if (current == this->rear)
	{
		delete current;
		return;
	}
	courseNode* temp = current;
	current = current->getNext();
	delete temp;
	removeAllObstacles(current);
}

//removing a single obstacle wrapper
bool obstacleCourseCLL::removeObstacle(int position)
{
	if (position < 0 || position >= courseLength || !rear) 
		return false;
	//remove only one node
	if (courseLength == 1)
	{
		delete rear;
		rear = nullptr;
		courseLength = 0;
		return true;
	}
	int currentPos = 0;
	courseNode* start = rear->getNext();
	return removeObstacle(start, position, currentPos);
}

//remove a single obstacle recursive helper
bool obstacleCourseCLL::removeObstacle(courseNode*& current, int position, int& currentPos)
{
    if (currentPos == position) {
        // If removing rear node, update rear pointer
        if (current == rear) {
            courseNode* prev = current;
            while (prev->getNext() != current) {
                prev = prev->getNext();
            }
            rear = prev;
        }
        
        // Update links
        courseNode* prev = current;
        while (prev->getNext() != current) {
            prev = prev->getNext();
        }
        prev->setNext(current->getNext());
        
        delete current;
        courseLength--;
        return true;
    }
    
    if (current == rear) return false;  // Went full circle, position not found
    
    currentPos++;
    courseNode* next = current->getNext();
    return removeObstacle(next, position, currentPos);
}

//get obstacle type wrapper
obstacleType obstacleCourseCLL::getObstacleType(int position) const {
    if (!rear || position < 0 || position >= courseLength)
        return NO_OBSTACLE; // fallback 

    return getObstacleType(rear->getNext(), position, 0);
}

//get obstacle type recursive helper
obstacleType obstacleCourseCLL::getObstacleType(courseNode* current, int position, int currentPos) const {
    if (!current || currentPos > position)
        return NO_OBSTACLE;

    if (currentPos == position)
        return current->getType();

    return getObstacleType(current->getNext(), position, currentPos + 1);
}


//Ostrich specific run course stuff
// the run course wrapper
bool obstacleCourseCLL::runCourseOstrich(ostrich* competitor) {
    if (!rear || !competitor) return false;
    return runCourseOstrich(rear->getNext(), competitor, true);
}

//run course recursive helper
bool obstacleCourseCLL::runCourseOstrich(courseNode* current, ostrich* competitor, bool isFirst) const {
    if (!current || !competitor) return false;

    switch (current->getType()) {
        case HURDLE:
            competitor->jump(true);
            break;
        case BOULDER:
            competitor->kick(true);
            break;
        case SPEED_ZONE:
            competitor->accelerate(true);
        default:
            std::cout << "Invalid obstacle for ostrich!\n";
            return false;
    }

    if (current == rear)
        return true;

    return runCourseOstrich(current->getNext(), competitor, false);
}
//end of the ostrich specific run stuffs


//penguin specific run course stuff

// the run course wrapper
bool obstacleCourseCLL::runCoursePenguin(penguin* competitor) {
    if (!rear || !competitor) return false;
    return runCoursePenguin(rear->getNext(), competitor, true);
}

//run course recursive helper
bool obstacleCourseCLL::runCoursePenguin(courseNode* current, penguin* competitor, bool isFirst) const {
    if (!current || !competitor) return false;

    switch (current->getType()) {
        case DIVE_POOL:
            competitor->dive(true);
            break;
        case ICE_SLIDE:
            competitor->iceSlide();
            break;
        case AGILITY_ZONE:
            competitor->agileSwimming(true);
        default:
            std::cout << "Invalid obstacle for ostrich!\n";
            return false;
    }

    if (current == rear)
        return true;

    return runCoursePenguin(current->getNext(), competitor, false);
}
//end of the penguin specific run stuffs



//random obstacle course
void obstacleCourseCLL::generateRandomCourse(int numObstacles, int minType, int maxType)
{
    for (int i = 0; i < numObstacles; ++i)
    {
        int randType = (rand() % (maxType - minType + 1)) + minType;
        insertObstacle(static_cast<obstacleType>(randType));
    }
}
















































