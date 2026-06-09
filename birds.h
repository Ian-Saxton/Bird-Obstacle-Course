/*
 * Author: Ian Saxton
 * course: CS302 012
 * Date: 4/6/2025
 *
 *
 * Description:   This .h has by base class of flightlessBirds, derived classes of that base class (ostrich, penguin,
 * and peacock,as well as the ostrichNode and a judge class
 * class.
 */

#ifndef FLIGHTLESSBIRD_H
#define FLIGHTLESSBIRD_H

#include <iostream>
#include <cstring>
#include <string>

/*
 * class flightlessBird
 *
 * This class is for the flightless birds that will be competeing in the obstical courses, it is the base class for
 * its derived classes, ostrich, penguin, and peacock.
 * it has dynamically allocated bird type char*
 */
class flightlessBird
{
public:
        flightlessBird(const char* type);  //constructor with a argument
        flightlessBird(const flightlessBird&);  //copy constructor
        flightlessBird& operator = (const flightlessBird&);  //assignment op
        ~flightlessBird();  //deconstructor

        //This will//This will print out the bird type which is stored in char* birdType print out the bird type which is stored in char* birdType
        void display();
        //This function will be use up the stamina of the birds as they use actions to do the obstical courses
        void staminaUse(const int& cost);
	//I had to use a getter :(
	std::string getName() const;

protected:
        char* birdType;  //pointer to the bird type.  Bird is the word
        int stamina;    //a varible to keep track of the birds capacity to do neat lil actions.
	int length;  //variable for constructor.
	std::string name;   //a member for naming all these suckers

};


/*The first of the derived classes from flightlessBird.  The ostrich class will have funtions
 * void display
 * void staminaUse
 * bool jump
 * int accelerate
 * bool kick
*/
class ostrich : public flightlessBird
{
public:
        ostrich(const std::string& newName);  //consructor with a newname argument
        ostrich(const ostrich&);  //copy constructor
        ostrich& operator = (const ostrich&);   //assignment op
        ~ostrich();     //destructor
	//a method that will use stamina so the ostrich can jump over a hurdle, can use endurance to increase chances of success, returns a bool
	bool jump(const bool& useEndurance);
        //a method that will use stamina, and will speed up the ostrich, can use endurance to increase chances of success returns a bool
        int accelerate (const bool & useEndurance);
        // a method that will cost stamina, and the ostric can kick boulder obsticals can use endurance to increase chances of success returns a bool
        bool kick(const bool& useEndurance);
protected:
	int topSpeed;  // a make level the ostrich can accelerate. 
        int endurance;   //a member used for a stamina use modifier
	int recovery;  //A counter limit of how many times the ostrich can recover from a failed kick or jump before it is discqualified. 
};

//The class for the ostrichNode tht allows the ostrich to work with the LLL
class ostrichNode : public ostrich
{
public:
	ostrichNode(const ostrich&);
	ostrichNode(const ostrichNode&);
	ostrichNode& operator = (const ostrichNode&);
	~ostrichNode();
	
	ostrichNode*& getNext();
	void setNext(ostrichNode* newNext);

	bool hasName(const std::string& to_check) const;

private:
	ostrichNode* next;
};


/*
 *the second class of the derived class, the penguin
 *int dive
 *int iceSlide
 *int agileSwime
 */
class penguin: public flightlessBird
{
public:
        penguin(const std::string& newName);  //constructor
        penguin(const penguin&);        //copy constructor
        penguin& operator = (const penguin&);   //assignment op
        ~penguin();     //deconstructor 
        // a method that will allow the penguin to dive deep, uses determination to try again if it fails for no stamina returns a varying level of succuess
        int dive(const bool& useDetermined);
        // a method that ues stamina to have the penguin slip and slide on ice parts of the obstical course, can only fail so many times before the judge calls it. Score is returned as a varying level of success
        int iceSlide();
        // a method that uses stamina to swim super gracully through the course it can use its determination to try again, returns a score in varying levels of success
        int agileSwimming(const bool& useDetermined);
protected:
	int determined;  //A int of how many times a penguin can be determined.  Which is a reroll of a obsticale for no extra stamina. 
	int lungCapacity;       // a member that represents how long a penguin can dive
	bool offTrack = true;		//this bool will be for the iceslide method. to see if the penguin slips off the icetrack.
};

/*
 *This class is for the peacock
 *void display
 *void staminaUse
 *bool strut
 *int pose
 *bool oleRazzleDazzle
 *This was my other class with a char*, I didnt get to getting the STL set up for it
 */
class peacock: public flightlessBird    //peacocks can actaully fly, Just not long distances.  Up to like trees to roast, so I'm going to use it, because they are fancy.
{
public:
        peacock(const std::string& newName, const char* trait);      //constructor
        peacock(const peacock&);        //copy constructor
        peacock& operator = (const peacock&);   //assignment op
        ~peacock();     //destructor
        // this method will use stamina, to strut through the course
        bool strut();
        // this method will use stamina to strike a pose and impres the judge
        int pose();
        //this method uses stamina to hit em with the ole razzle dazzle.
        bool oleRazzleDazzle();
protected:
        char* personality; 	//is your pecock a diva, regal, mean?  
	int temper;     //a memeber that is a stamina use modifier
	int uneasy;  //A value that if is reached by failed actions show that the peacock is uneasy and embarressed.  
};

/*
 *This is where my judge class was going to go who would take the results of all the courses obsticals 
 *find sum of scores
 *decide 1st, 2nd, and 3rd
 *display resluts
 */



#endif

