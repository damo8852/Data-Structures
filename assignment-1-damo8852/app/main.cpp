#include <iostream>
#include <fstream>
#include "../code/fundamentals.hpp"
#include <sstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    // TODO
    string filename1 = argv[1];
    ifstream file;
    file.open(filename1);
    string line;
    string name;
    string stockpr;
    int index = 0;
    double stocksprices[5];
    stockInfo stocks[4];
    if(!file.fail())
    {
        while(getline(file, line))
        {
            stringstream ss(line);
            getline(ss, name, ',');
            for(int i = 0; i < 5; ++i)
            {
                stockpr.clear();
                getline(ss, stockpr, ',');
                stocksprices[i] = stod(stockpr);
            }
            insertStockInfo(stocks, name, stocksprices, index);  
            index++; 
        }
    }
    ofstream fileout;
    string filename2 = argv[2];
    fileout.open(filename2);


    for(int i = 0; i < index; i++)
    {
        displaySortedStocks(stocks[i], fileout);
    }
    fileout.close();
    return 0;
}