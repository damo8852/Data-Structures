#include <iostream>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "../code/array_double.hpp"

using namespace std;


int main(int argc, char* argv[])
{
    //TODO
    int capacity = 10;
    int *arrsize = &capacity;
    int doubling_counter = 0;
    int recordidx = 0;
    AirlinePassenger *passengers = new AirlinePassenger[*arrsize];
    ifstream input;
    string queryparams[5];
    queryparams[0] = argv[1];
    queryparams[1] = argv[2];
    queryparams[2] = argv[3];
    queryparams[3] = argv[4];
    queryparams[4] = argv[5];
    input.open(argv[1]);
    //cout << "POOP" << endl;
    parseFile(input, queryparams, passengers, *arrsize, recordidx, doubling_counter);

    return 0;
}
