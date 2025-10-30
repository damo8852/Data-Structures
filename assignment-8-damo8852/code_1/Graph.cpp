#include "Graph.hpp"
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

void Graph::addVertex(string name){
    //TODO
    bool found = false;
    for(int i = 0; i < vertices.size(); i++)
    {
        if(vertices.at(i)->name == name)
        {
            found = true;
        }
    }
    if(found == false)
    {
        vertex *temp = new vertex;
        temp->name = name;
        temp->distance = 0;
        vertices.push_back(temp);
    }
}

void Graph::addEdge(string v1, string v2){
    //TODO
    for(int i = 0; i < vertices.size(); i++)
    {
        if(v1 == vertices.at(i)->name)
        {
            for(int j = 0; j < vertices.size(); j++)
            {
                if(vertices.at(j)->name == v2)
                {
                    adjVertex temp;
                    adjVertex temp2;
                    temp.v = vertices.at(j);
                    vertices.at(i)->adj.push_back(temp);
                    temp2.v = vertices.at(i);
                    vertices.at(j)->adj.push_back(temp2);
                }
            }
        }
    }
    
}

void Graph::displayEdges(){
    //TODO
    for(int i = 0; i < vertices.size(); i++)
    {
        cout << vertices.at(i)->name << " --> ";
        for(int j = 0; j < vertices.at(i)->adj.size(); j++)
        {
            cout << vertices.at(i)->adj.at(j).v->name << " ";
        }
        cout << endl;
    }
    
}

void Graph::breadthFirstTraverse(string sourceVertex){
    //TODO
    vertex* start;
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices.at(i)->name == sourceVertex) {
            start = vertices.at(i);
        }
    }

    queue<vertex*> queue;
    cout << "Starting vertex (root): "<<start->name<<"-> ";
    queue.push(start);
    int count = 1;
    queue.front()->visited = true;

    while (!queue.empty()) 
    {
        if (queue.front() != start)
        { 
            cout<<queue.front()->name<<"("<<queue.front()->distance<<") ";
        }
        for (int i = 0; i < queue.front()->adj.size(); i++) 
        { 
            if (queue.front()->adj.at(i).v->visited == false) 
            { 
                queue.front()->adj.at(i).v->distance = queue.front()->distance + 1;
                queue.push(queue.front()->adj.at(i).v);
                queue.front()->adj.at(i).v->visited = true;
            }
        }
        queue.pop();
        count++;
    }
    cout<<endl;
    cout<<endl;
}

/*
string::source : source vertex (starting city)
int::k : distance that you can travel from source city with remaining fuel
*/
vector<string> Graph::findReachableCitiesWithinDistanceK(string source, int k){
    //TODO
    vector<string> reach;
    vertex* start;
    for (int i = 0; i < vertices.size(); i++) 
    {
        if (vertices.at(i)->name == source) 
        {
            start = vertices.at(i);
        }
    }

    queue<vertex*> curr;
    curr.push(start);
    curr.front()->visited = true;

    while (!curr.empty()) 
    {
        if (curr.front()->distance == k) {
            reach.push_back(curr.front()->name);
        }

        for (int j = curr.front()->adj.size() - 1; j >= 0; j--) 
        { 
            if (curr.front()->adj.at(j).v->visited == false) 
            { 
                curr.front()->adj.at(j).v->distance = curr.front()->distance + 1;
                curr.push(curr.front()->adj.at(j).v); 
                curr.front()->adj.at(j).v->visited = true;
            }
        }
        curr.pop();  
    }

    return reach;
}
