#include "array_double.hpp"
#include <sstream>

/**
 * Reads the input file line by line, takes in the
 * query params along with reference of the passengers array
 */
void parseFile(ifstream& input, string queryParams[], AirlinePassenger *&passengers, int &arrCapacity, int &recordIdx, int &doublingCounter) {
    //TODO
    string line;
    stringstream ss;
    string name;
    string location;
    string airline;
    string age;
    AirlinePassenger temp;
    recordIdx = 0;
    
    while(getline(input, line))
    {
        stringstream ss(line);

        getline(ss, temp.name, ','); 
        getline(ss, temp.airline, ',');
        getline(ss, temp.location, ',');
        getline(ss, age, ',');
        temp.age = stoi(age);
        
        if(isPassengerQueried(temp, queryParams[1], queryParams[2], stoi(queryParams[3]), stoi(queryParams[4])))
        {
            addPassenger(passengers, temp, arrCapacity, recordIdx, doublingCounter);
        }
    }
    sortPassengers(passengers, arrCapacity);
    cout << "Array doubled: " << doublingCounter << endl;
    cout << "Total number of passengers returned after the query: " << recordIdx << endl;
    printQueriedPassengers(passengers, recordIdx);
}

/**
 * Checks if the current passenger has their age in 
 * the queried age range, and their location and 
 * the airline matching with the queried ones.
 */
bool isPassengerQueried(AirlinePassenger passenger, string queryLocation, string queryAirline, int startAge, int endAge) {
    if(passenger.airline == queryAirline && passenger.location == queryLocation && passenger.age >= startAge && passenger.age <= endAge)
        {
            return true;
        }
    return false;
}

/**
 * Takes in a reference to an array of structs (passengers) 
 * and the current arrayCapacity. It doubles the size 
 * of the array by making a new array of size the current
 * size and copying the elements of the old one. 
 */
void resizeArr(AirlinePassenger *&passengers, int *arraySize) {

   int NewarraySize = *arraySize * 2;
   AirlinePassenger *newPassengers = new AirlinePassenger[NewarraySize];
   for(int i = 0; i < *arraySize; i++)
   {
        newPassengers[i] = passengers[i];
   }
   delete[] passengers;
   *arraySize = *arraySize * 2;
   passengers = newPassengers;
}

/**
 * Append the new record to the passengers array. Here we double the 
 * array capacity whenever it is full. Assuming that the passenger to
 * be added is already checked if it satisfies the query params.
 */
void addPassenger(AirlinePassenger *&passengers, AirlinePassenger airlinePassenger, int &arrCapacity, int &recordIdx, int &doublingCounter) {
   //TODO
   if(recordIdx == arrCapacity)
   {
        resizeArr(passengers, &arrCapacity);
        doublingCounter++;
        passengers[recordIdx] = airlinePassenger;
        recordIdx++;
   }
   else{
        passengers[recordIdx] = airlinePassenger;
        recordIdx++;
   }
}

/**
 * Sorting the array of structs in descending order of age.
 * Tie breaker: Alphabetical order of names.
 */
void sortPassengers(AirlinePassenger *passengers, int length) {
    for(int i = 0; i < length; i++)
    {
        
        for(int j = i; j < length; j++)
        {
            if(!(passengers[i].age == 0 || passengers[j].age == 0))
            {
                if(passengers[i].age < passengers[j].age)
                {
                    AirlinePassenger temp1 = passengers[i];
                    passengers[i] = passengers[j];
                    passengers[j] = temp1;
                }
                else if(passengers[i].age == passengers[j].age)
                {
                    AirlinePassenger temp = passengers[i];
                    if(passengers[i].name[0] > passengers[j].name[0])
                    {
                        passengers[i] = passengers[j];
                        passengers[j] = temp;
                    }
                }
                
            }
        }
    }
}

/**
 * Call the sortPassenger function and print the name and the age of the passenger.
 */
void printQueriedPassengers(AirlinePassenger *passengers, int numOfRecords) {
    cout << "Queried Passengers\n---------------------------------------" << endl;
    for(int i = 0; i < numOfRecords; i++)
    {
        cout << passengers[i].name << " " << passengers[i].age << endl;
    }
        
}
