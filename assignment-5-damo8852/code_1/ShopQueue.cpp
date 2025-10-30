#include "ShopQueue.hpp"
#include <iostream>

using namespace std;

ShopQueue::ShopQueue() {
   queueEnd = nullptr;
   queueFront = nullptr;
}

ShopQueue::~ShopQueue() {
   while(queueFront != nullptr)
   {
      CustomerOrder *temp = queueFront;
      queueFront = temp->next;
      delete temp;
   }
   queueEnd = nullptr;
}

/**
 * Checks if the shopqueue is empty or not
 * @returns Whether its empty or not
 */ 
bool ShopQueue::isEmpty() {
   // TODO
   if(queueFront != nullptr)
   {
      return false;
   }
   return true;
}

/**
 * Looks at the shopqueue and returns the most 'urgent' order on the queue. No elements should be removed.
 * @return A customer order
 */
CustomerOrder* ShopQueue::peek() {
   // TODO
   if(isEmpty())
   {
      cout << "Queue empty, cannot peek!" << endl;
      return nullptr;
   }

   return queueFront;
}

/**
 * Adds the customers to the queue.
 * @param name The name of the customer to add.
 * @param num_pancakes The number of pancakes to add
 * @param type_of_pancake The type of pancake to add. 
 * 
 */
void ShopQueue::enqueue(string name, int num_pancakes, int type_of_pancake) {
   // TODO
   
   CustomerOrder *new_order = new CustomerOrder;
   new_order->name = name;
   new_order->number_of_pancakes = num_pancakes;
   new_order->type_of_pancakes = type_of_pancake;
   if(isEmpty())
   {
      queueFront = new_order;
      queueEnd = new_order;
      return;
   }
   CustomerOrder *temp = queueEnd;
   temp->next = new_order;
   queueEnd = new_order;
   new_order->next = nullptr;
   
}

void ShopQueue::dequeue() {
   // TODO
   if(isEmpty())
   {
      cout << "Queue empty, cannot dequeue!" << endl;
      return;
   }
   CustomerOrder *temp = queueFront;
   queueFront = queueFront->next;
   delete temp;
}

/**
 * Should return the total number of customers in the queue. 
 * @returns The total number of elements
 */
int ShopQueue::queueSize(){
   // TODO
   if(isEmpty())
   {
      return 0;
   }
   CustomerOrder *temp = queueFront;
   int count = 0;
   while(temp != nullptr)
   {
      temp=temp->next;
      count++;
   }
   return count;
}

/**
 * Just returns the end of the queue. Used for testing. Do not touch! :)
 */ 
CustomerOrder* ShopQueue::getQueueEnd(){
   return queueEnd;
}