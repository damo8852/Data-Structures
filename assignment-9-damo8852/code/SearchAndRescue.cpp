#include "SearchAndRescue.hpp"
#include <vector>
#include <stack>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;


SearchAndRescue::SearchAndRescue(string fileName)
{
    terrain = new int*[4];
    string line;
    ifstream infile(fileName);
    if (infile.is_open())
    {
        for(int i = 0; getline(infile, line); i++)
        {   
            terrain[i] = new int[4];
            stringstream ss(line);
            string s;
            for (int j = 0; getline(ss, s, ' '); j++)
            {
                terrain[i][j] = stoi(s);
            }
        }
    }
    path = vector<State*>();
}


SearchAndRescue::~SearchAndRescue()
{
    State* to_del = path.back();
    delete to_del;
    path.pop_back();

    for (int i = 0; i < 4; i++)
    {
        delete terrain[i];
    }
    delete terrain;
}

void SearchAndRescue::possibleActions(State* current)
{
    // TODO
    if(current->y + 1 < 4)
    {
        current->possible_actions.push_back("up");
    }
    if(current->y - 1 >= 0)
    {
        current->possible_actions.push_back("down");
    }
    if(current->x - 1 >= 0)
    {
        current->possible_actions.push_back("left");
    }
    if(current->x + 1 < 4)
    {
        current->possible_actions.push_back("right");
    }
    
    
}


State* SearchAndRescue::result(State* current, string action)
{
    // TODO
    State* newState = new State{current->x, current->y, current->saved_people, action, vector<string>()};
    if(action == "right")
    {
        newState->x = newState->x + 1;
    }
    else if(action == "left")
    {
        newState->x = newState->x - 1;
    }
    else if(action == "up")
    {
        newState->y = newState->y + 1;
    }
    else if(action == "down")
    {
        newState->y = newState->y - 1;
    }
    return newState;
}

vector<State*> SearchAndRescue::expand(State* current)
{
    // TODO
    vector<State*> expansion = vector<State*>();
    possibleActions(current);
    for(int i = 0; i < current->possible_actions.size(); i++)
    {
        if(current->possible_actions.at(i) == "up")
        {
            State* temp = new State{current->x, current->y + 1, current->saved_people, "up", vector<string>()};
            expansion.push_back(temp);
        }
        if(current->possible_actions.at(i) == "right")
        {
            State* temp = new State{current->x + 1, current->y, current->saved_people, "right", vector<string>()};
            expansion.push_back(temp);
        }
        if(current->possible_actions.at(i) == "left")
        {
            State* temp = new State{current->x - 1, current->y, current->saved_people, "left", vector<string>()};
            expansion.push_back(temp);
        }
        if(current->possible_actions.at(i) == "down")
        {
            State* temp = new State{current->x, current->y - 1, current->saved_people, "down", vector<string>()};
            expansion.push_back(temp);
        }
        
    }
    return expansion;
}

bool SearchAndRescue::iterativeDeepeningWrapper(State* start)
{
    // TODO
    int count = STARTING_DEPTH;
    path.push_back(start);
    bool isfound = false;
    while(!isfound)
    {
        isfound = iterativeDeepeningSearch(start, count);
        if(isfound) return true;
        else{count++;}
    }
    return isfound;
}

bool SearchAndRescue::iterativeDeepeningSearch(State* current, int depth_limit)
{
    // TODO
    
    if(isGoal(current)) return true;

    if(depth_limit == 0) return false;

    bool isfound = false;

    if(terrain[current->x][current->y] == 2)
    {
        current->saved_people++;
        terrain[current->x][current->y] = 1;
        isfound = true;
    }

    vector<State*> states = expand(current);
    bool isfound2 = true;

    for(int i = 0; i < states.size(); i++)
    {
        path.push_back(states.at(i));
        isfound2 = iterativeDeepeningSearch(states.at(i), depth_limit - 1);
        if(isfound2) return true;
        else{
            path.pop_back();
            delete states.at(i);
        }
    }

    if(isfound) {
        terrain[current->x][current->y] = 2;
        current->saved_people--;
    }

    return false;
}

void SearchAndRescue::printPath()
{
    // TODO
    for (int i = 0; i < path.size(); i++) {
        cout << "x: " << path.at(i)->x << "\ty: " << path.at(i)->y << "\tprev_action: " << path.at(i)->prev_action << endl;
    }
}


bool SearchAndRescue::isGoal(State* current)
{
    // TODO
    if(terrain[current->x][current->y] == 3 && current->saved_people == PEOPLE_TO_SAVE) return true;
    return false;
}


void SearchAndRescue::printTerrain()
{
    // TODO
    for(int i = 3; i > -1; i--){
        for(int j = 0; j < 4; j++ )
        {
            cout << terrain[j][i] << " ";
        }
        cout << endl;
    }
}
