#include <iostream>
#include "hash.hpp"
#include "PriorityQueue.hpp"
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;
using namespace std::chrono;

void displayMenu() // do not modify
{
    cout << "------------------" << endl;
    cout << "1: Build the data structure (execute this option one time)" << endl;
    cout << "2: Add a review" << endl;
    cout << "3: Retrieve most recent review for a restaurant" << endl;
    cout << "4: Pop most recent review for a restaurant" << endl;
    cout << "5: Print reviews for a restaurant" << endl;
    cout << "6: Display number of collisions" << endl;
    cout << "7: Display table results" << endl;
    cout << "8: Exit" << endl;
    cout << "------------------" << endl;
}

int main(int argc, char* argv[])
{
    if (argc <3)
    {
        cout<<"need correct number of arguments"<<endl;
    }
	bool setup = false;
    string fname = argv[1];
    int tableSize = stoi(argv[2]);
    int ch = 0;
    string chs;
    HashTable ht(5);
	
    while(ch!=8)
    {
        displayMenu();
        cout << "Enter your choice >>";
        getline(cin, chs);
        ch = stoi(chs);
        switch (ch)
        {
            case 1:
			{
                if(setup == false)
                {
                    ht.setup(fname);
                    setup = true;
                }
                else
                {
                    cout << "Data structure has already been built." << endl;
                }
				break;
            }
            case 2:
			{
                //
                ReviewInfo r;
                cout << "Enter the restaurant name: ";
                getline(cin, r.restaurantName);
                cout << endl << "Enter your review: ";
                getline(cin, r.review);
                cout << endl << "Enter your name: ";
                getline(cin, r.customer);
                cout << endl << "Enter the time: ";
                cin >> r.time;
                ht.insertItem(r);
                cin.ignore();
				break;
            }
            case 3:
			{
                cout << "Enter the restaurant name: ";
                string restaurantName;
                getline(cin, restaurantName);
                cout << endl;
                if(ht.searchItem(restaurantName)){
                    cout << "Most recent review for " << restaurantName << " is: ";
                    ht.searchItem(restaurantName)->pq.peek();
                    cout << endl;
                } else {
                    cout << "Restaurant not found." << endl;
                }
				break;
            }
            case 4:
			{
                cout << "Enter the restaurant name: ";
                string restaurantName;
                getline(cin, restaurantName);
                cout << endl;
                if(ht.searchItem(restaurantName)){
                    ht.searchItem(restaurantName)->pq.pop();
                    cout << "Most recent review for " << restaurantName << " has been removed." << endl;
                } else {
                    cout << "Restaurant not found." << endl;
                }
                //
				break;
            }
            case 5:
			{
                cout << "Enter the restaurant name: ";
                string restaurantName;
                getline(cin, restaurantName);
                cout << endl;
                if(ht.searchItem(restaurantName)){
                    ht.searchItem(restaurantName)->pq.print();
                } else {
                    cout << "Restaurant not found." << endl;
                }
				break;
			}
            case 6:
            {    //
                if(ht.getNumCollision() == 0){
                    cout << "No record found." << endl;
                } else {
                    cout << "Number of collisions: " << ht.getNumCollision() << endl;
                }
                break;
            }
            case 7:
                ht.displayTable();
                break;
            case 8:
				break;
            default:
                cout << "Enter a valid option." << endl;
                break;
        }
    }
}
