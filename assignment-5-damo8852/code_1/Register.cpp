#include <iostream>
#include <cstdlib>
#include <iostream>
#include "Register.hpp"


using namespace std;

Register::Register(){
   top = 0;
}

/*
 * If the register is full or not
 * @returns 
 */
bool Register::isFull(){
   // TODO
   if (top == SIZE)
   {
      return true;
   }
   
   return false;
}

/*
 * Adds money to stack.
 * @param money: the type of pancake's price times the quantity
 */
void Register::push( int money ){
   // TODO
   if(isFull())
   {
      cout << "Stack overflow: " << endl;
      return;
   }
   a[top] = money;
   top++;
}


/*
 * Checks if stack is full. 
 * @returns a bool
 */
bool Register::isEmpty(){
   // TODO
   if(top != 0)
   {
      return false;
   }
   return true;
}

/*
 * Looping through the stack array to display amounts
 */
void Register::disp(){
   // TODO
   for(int i = 0; i < top+1; i++)
   {
      cout << a[i] << endl;
   }
}

int Register::pop(){
   // TODO
   if(!isEmpty())
   {
      a[top] = 0;
      top--;
      return a[top];
   }
   else{
      cout << "Stack empty, cannot pop an item!" << endl;
      return -1;
   }
}