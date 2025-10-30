#include "ShowCatalog.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

/* Completed functions. DO NOT MODIFY*/
ShowCatalog::ShowCatalog()
{
    root = nullptr;
}

/* Completed functions. DO NOT MODIFY*/
void destroyNode(ShowItem *current)
{
    if (current != nullptr)
    {
        destroyNode(current->left);
        destroyNode(current->right);

        delete current;
        current = nullptr;
    }
}

/* Completed functions. DO NOT MODIFY*/
ShowCatalog::~ShowCatalog()
{
    destroyNode(root);
}

/* Completed functions. DO NOT MODIFY*/
void printShowHelper(ShowItem *m)
{
    if (m != nullptr)
    {
        cout << "Show: " << m->title << " " << m->userRating << endl;
        printShowHelper(m->left);
        printShowHelper(m->right);
    }
}

/* Completed functions. DO NOT MODIFY*/
void ShowCatalog::printShowCatalog()
{
    if (root == nullptr)
    {
        cout << "Tree is Empty. Cannot print" << endl;
        return;
    }
    printShowHelper(root);
}

/* Completed functions. DO NOT MODIFY*/
ShowItem *getShowHelper(ShowItem *current, string title)
{
    if (current == NULL)
        return NULL;

    if (current->title == title)
        return current;

    if (current->title > title)
        return getShowHelper(current->left, title);

    return getShowHelper(current->right, title);
}

/* Completed functions. DO NOT MODIFY*/
void ShowCatalog::getShow(string title)
{
    ShowItem *node = getShowHelper(root, title);
    if (node != nullptr)
    {
        cout << "Show Info:" << endl;
        cout << "==================" << endl;
        cout << "Title :" << node->title << endl;
        cout << "Year :" << node->year << endl;
        cout << "Show Rating :" << node->showRating << endl;
        cout << "User Rating :" << node->userRating << endl;
        return;
    }

    cout << "Show not found." << endl;
}

/* Completed functions. DO NOT MODIFY*/
ShowItem *addNodeHelper(ShowItem *current, ShowItem *newNode)
{
    if (current == nullptr)
    {
        return newNode;
    }

    if (current->title > newNode->title)
    {
        current->left = addNodeHelper(current->left, newNode);
    }
    else
    {
        current->right = addNodeHelper(current->right, newNode);
    }

    return current;
}

/* Completed functions. DO NOT MODIFY*/
void ShowCatalog::addShowItem(string title, int year, string showRating, float userRating)
{
    if (root == nullptr)
    {
        root = new ShowItem(title, year, showRating, userRating);
        return;
    }

    root = addNodeHelper(root, new ShowItem(title, year, showRating, userRating));
}

ShowItem* GetShow(ShowItem* node, string title){
    if(node == nullptr || node->title == title){
        return node;
    }

    if(node->title > title){
        return GetShow(node->left, title);
    }
    return GetShow(node->right, title);
}

ShowItem* min(ShowItem* node)
{
    while (node->left != nullptr) {
			node = node->left;
	}
	return node;
}

ShowItem* removeShowHelper(ShowItem *node, string title)
{
    if(!node)
    {
        return node;
    }
    
    if(node->title == title)
    {
        if (!node->left) {
            ShowItem* temp = node->right;
            delete node;
            return temp;
        }
        else if (!node->right) {
            ShowItem* temp = node->left;
            delete node;
            return temp;
        }
        else{
            ShowItem *temp = node->right;
            while (temp->left != nullptr) {
			    temp = temp->left;
	        }
            node->showRating = temp->showRating;
            node->userRating = temp->userRating;
            node->title = temp->title;
            node->year = temp->year;
            node->right = removeShowHelper(node->right, temp->title);
        }
        return node;
    }
    if(title < node->title)
    {
        node->left = removeShowHelper(node->left, title);
    }
    else
    {
        node->right = removeShowHelper(node->right, title);
    }
    
    
    return node;
}

/* TODO */
void ShowCatalog::removeShow(std::string title)
{
    // TODO
    root = removeShowHelper(root, title);
}

ShowItem* findParent(ShowItem* node, ShowItem* title){
    if(node == nullptr || node == title){
        return nullptr;
    }

    if(node->left == title || node->right == title){
        return node;
    }

    if(node->title > title->title){
        return findParent(node->left, title);
    }
    return findParent(node->right, title);
}

/* TODO */
void ShowCatalog::rightRotate(std::string title)
{
    ShowItem* temp;
    ShowItem* node;
    node = GetShow(root, title);
    temp = node->left;
    if(!(node && temp)){
        return;
    }
    node->left = temp->right;
    temp->right = node;
    ShowItem* node_parent = findParent(root, node);
    if(!node_parent){
        root = temp;
    }
    else if(node_parent->left == node){
        node_parent->left = temp;
    }
    else{
        node_parent->right = temp;
    }


}

/* TODO */
void ShowCatalog::leftRotate(std::string title)
{
    ShowItem* temp;
    ShowItem* node;
    node = GetShow(root, title);
    temp = node->right;
    if(!(node && temp)){
        return;
    }
    node->right = temp->left;
    temp->left = node;
    ShowItem* node_parent = findParent(root, node);
    if(!node_parent){
        root = temp;
    }
    else if(node_parent->left == node){
        node_parent->left = temp;
    }
    else{
        node_parent->right = temp;
    }
}
