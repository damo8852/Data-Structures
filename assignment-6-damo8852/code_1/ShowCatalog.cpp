#include "ShowCatalog.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

ShowCatalog::ShowCatalog() {
    // TODO
    root = nullptr;
}

void destructor(ShowItem *node)
{
    if(!node)
    {
        return;
    }
    destructor(node->right);
    destructor(node->left);
    delete node;
}

ShowCatalog::~ShowCatalog() {
    // TODO
    destructor(root);
    
}

void searchHelper(ShowItem *node, string title)
{
    if(!node)
    {
        cout << "Show not found." << endl;
        return;
    }
    if(node->title == title){
        cout << "Show Info:" << endl;
        cout << "==================" << endl;
        cout << "Title :" << node->title << endl;
        cout << "Year :" << node->year << endl;
        cout << "Show Rating :" << node->showRating << endl;
        cout << "User Rating :" << node->userRating << endl;
        return;
    }
    if (node->title < title){
        searchHelper(node->right, title);
    }
    else{
    searchHelper(node->left, title);
    }
}

void preOrderHelper(ShowItem* node)
{
    if(!node)
    {
        return;
    }
    cout << "Show: " << node->title << " " << node->userRating << endl;
    preOrderHelper(node->left);
    preOrderHelper(node->right);
}

void ShowCatalog::printShowCatalog() {
    // TODO
    if(!root)
    {
        cout << "Tree is Empty. Cannot print" << endl;
        return;
    }
    preOrderHelper(root);
    
}

void ShowCatalog::getShow(string title) {
    // TODO
    
    searchHelper(root, title);
}

void addShowHelper(ShowItem* &node, ShowItem* newItem)
{
    if(!node)
    {
        node = newItem;
        return;
    }
    if(newItem->title < node->title)
    {
        addShowHelper(node->left, newItem);
    }
    else{
        addShowHelper(node->right, newItem);
    }
    
}

void ShowCatalog::addShowItem(string title, int year, string showRating, float userRating) {
    // TODO
    ShowItem *newItem = new ShowItem(title, year, showRating, userRating);
    addShowHelper(root, newItem);
}

void leafHelper(ShowItem *node)
{
    if (!node) 
        return;
    if (!node->left && !node->right) {
        cout << node->title << endl;
        return;
    }
    leafHelper(node->left);
    leafHelper(node->right);
}

void ShowCatalog::printLeafNodes() {
    // TODO
    leafHelper(root);
}

void charSearchHelper(ShowItem *node, char titleChar)
{
    if(!node)
    {
        return;
    }
    if(node->title[0] == titleChar)
    {
        cout << node->title << "(" << node->year << ") " << node->userRating << endl;
        charSearchHelper(node->left, titleChar); charSearchHelper(node->right, titleChar);
        return;
    }
    if(node->title[0] > titleChar)
    {
        charSearchHelper(node->left, titleChar);
        return;
    }
    charSearchHelper(node->right, titleChar);
}

void ShowCatalog::searchShows(char titleChar) {
    // TODO
    if(!root)
    {
        cout << "Tree is Empty. Cannot print" << endl;
        return;
    }
    cout << "Shows that starts with " << titleChar << ":" << endl;
    charSearchHelper(root, titleChar);
}

void displayHelper(ShowItem *node, int &count, string showRating)
{
    if(!node)
    {
        return;
    }
    if(node->showRating == showRating)
    {
        count++;
    }
    displayHelper(node->left, count, showRating);
    displayHelper(node->right, count, showRating);
}

void ShowCatalog::displayNumShowRating(int &count, string showRating) {
    // TODO
    if(!root)
    {
        cout << "Tree is Empty. Cannot print" << endl;
        return;
    }
    displayHelper(root, count, showRating);
}
