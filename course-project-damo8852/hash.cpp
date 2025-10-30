// CPP program to implement hashing with chaining
#include <iostream>
#include "hash.hpp"
#include <sstream>

using namespace std;

node* HashTable::createNode(string restaurantName, node* next)
{  
    return new node{restaurantName, PriorityQ(50), next};
}

HashTable::HashTable(int bsize)
{
    tableSize = bsize;
    table = new node*[tableSize];
    for(int i = 0; i < tableSize; i++)
    {   
        table[i] = NULL;
    }
    numCollision = 0;
    
}

HashTable::~HashTable()
{
    node* temp;
    for(int i = 0; i < tableSize; i++)
    {
        while(table[i])
        {
            temp = table[i];
            table[i] = table[i]->next;
            delete temp;
        }
    }
    
    delete[] table;
}

void HashTable::displayTable()
{
    for(int i = 0; i < tableSize; i++)
    {
        node* temp = table[i];
        cout << i << " | ";
        while(temp != NULL)
        {
            cout << temp->restaurantName << "-->";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
}

unsigned int HashTable::hashFunction(string restaurantName)
{
    int sum = 0;
    int position;
    for(int i = 0; i < restaurantName.size(); i++)
    {
        sum += restaurantName[i];
    }
    position = sum % tableSize;
    return position;
}

node* HashTable::searchItem(string restaurantName)
{
    int position = hashFunction(restaurantName);
    node* temp = table[position];
    while(temp != NULL) {
        if(temp->restaurantName == restaurantName) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void HashTable::insertItem(ReviewInfo restaurant)
{
    node* existingNode = searchItem(restaurant.restaurantName);
    int position = hashFunction(restaurant.restaurantName);
    node* temp = table[position];
    if(existingNode) {
        existingNode->pq.insertElement(restaurant);
    } else {
        node* newNode = createNode(restaurant.restaurantName, NULL);
        newNode->pq.insertElement(restaurant);
        if(table[position] == NULL) {
            table[position] = newNode;
        } else {
            table[position] = newNode;
            newNode->next = temp;
            numCollision++;
        }
    }
}


void HashTable::setup(string fname)
{
    ifstream file(fname);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string restaurantName, review, customer, time;
            getline(ss, restaurantName, ';');
            getline(ss, review, ';');
            getline(ss, customer, ';');
            getline(ss, time, ';');
            ReviewInfo restaurant;
            restaurant.restaurantName = restaurantName;
            restaurant.review = review;
            restaurant.customer = customer;
            restaurant.time = stoi (time);
            insertItem(restaurant);
        }
        file.close();
    } else {
        cout << "Error opening file" << endl;
    }
}