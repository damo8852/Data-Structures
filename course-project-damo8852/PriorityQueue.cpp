#include "PriorityQueue.hpp"
#include <limits.h>

using namespace std;

void swap(ReviewInfo *a, ReviewInfo *b)
{
    ReviewInfo* temp = a;
    a = b;
    b = temp;
}

/*
Constructor for our MinHeap implementation
*/
PriorityQ::PriorityQ(int cap)
{
    capacity = cap;
    currentSize = 0;
    heapArr = new ReviewInfo[capacity];
}

/*
Destructor
*/
PriorityQ::~PriorityQ()
{
    delete[] heapArr;
}

/*
Finds the parent of a node, given its index.
*/
int PriorityQ::parent(int index)
{
    return (index - 1) / 2;
}

/*
Returns the left child of a node.
*/
int PriorityQ::leftChild(int index)
{
    return ((index * 2) + 1);
}

/*
Returns the right child of a node.
*/
int PriorityQ::rightChild(int index)
{
    return ((index * 2) + 2);
}

void PriorityQ::peek()
{
    if (isEmpty()) {
        cout << "No record found" << endl;
    } else {
        ReviewInfo rw = heapArr[0];
        cout << "Restaurant: " << rw.restaurantName << endl;
        cout << "Customer: " << rw.customer << endl;
        cout << "Review: " << rw.review << endl;
        cout << "Time: " << rw.time << endl;
    }
}

void PriorityQ::heapify(int i)
{
    int parent_index;
    ReviewInfo temp;
    if(i == 0)
    {
        while(heapArr[i].time < heapArr[leftChild(i)].time || heapArr[i].time < heapArr[rightChild(i)].time)
        {
            if(heapArr[leftChild(i)].time > heapArr[rightChild(i)].time)
            {
                swap(heapArr[i], heapArr[leftChild(i)]);
                i = leftChild(i);
            }
            else{
                swap(heapArr[i], heapArr[rightChild(i)]);
                i = rightChild(i);
            }
        }
    }
    while(heapArr[i].time > heapArr[parent(i)].time){ 
            parent_index = parent(i);
            swap(heapArr[i], heapArr[parent(i)]);
            i = parent(i);
        }
}

void PriorityQ::insertElement(ReviewInfo restaurant)
{
    if (capacity == currentSize) {
        cout << "Maximum heap size reached. Cannot insert anymore." << endl;
    } else {
        heapArr[currentSize] = restaurant;
        heapify(currentSize);
        currentSize++;
    }
}

/*
Prints the elements in the heap
*/
void PriorityQ::print()
{
    for (int i = 0; i < currentSize; i++) {
        cout << "\t" << "Customer: " << heapArr[i].customer << endl;
        cout << "\t" << "Review: " << heapArr[i].review << endl;
        cout << "\t" << "Time: " << heapArr[i].time << endl;
        cout << "\t" << "=====" << endl;
    }
}

// Method to remove minimum element (or root) from min heap
void PriorityQ::pop()
{
    if (isEmpty()) {
        cout << "Priority queue is empty. Cannot pop." << endl;
    } else {
        heapArr[0] = heapArr[currentSize - 1];
        currentSize--;
        heapify(0);
    }
}
