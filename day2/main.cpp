#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;

int main(int argc, char *argv[])
{
    // puzzle parameters
    char initial_waypoint = 'r';
    string program = "obbvb";
    vector<char> waypoints;
    int res;

    // runtime options
    bool test(false), debug(false), part2(false);
    for (int i = 0; i < argc; i++){
    if (string(argv[i]) == "--test") test = true;
    else if (string(argv[i]) == "--debug") debug = true;
    else if (string(argv[i]) == "--part2") part2 = true;
    }

    // open input file
    string input;
    if (test) input = "test_input.txt";
    else input = "input.txt";
    cout << "input: " << input << endl;

    ifstream f(input);
    if (!f.is_open()) {
        cerr << "Error opening the input file.";
        return -1;
    }

    // read input and put the content in the data structure
    char c;
    while (f.get(c)) {
        if (c!='\n') waypoints.push_back(c);
    }

    // print data for debug
    if (debug) {
        for (auto waypoint : waypoints) cout << waypoint;
        cout << endl;
    }

    // go to first waypoint    
    auto current_pos = find(waypoints.begin(), waypoints.end(), initial_waypoint);
    if (current_pos == waypoints.end()) {
        cerr << "Error finding the first waypoint";
        return -1;
    }
    if (debug) cout << "starting from position """ << distance(waypoints.begin(), current_pos) << endl;
    
    // search for waypoints of the program
    res = 0;
    for (size_t i = 0; i < program.length(); i++) {
        if (debug) cout << "Searching for next '" << program[i] << "'" << endl;
        auto it = find(current_pos+1, waypoints.end(), program[i]);
        if (it == waypoints.end()) {
            cerr << "Error finding the waypoint";
            return -1;
        }
        else {
            res += distance(current_pos, it);
            if (debug) cout << "found """ << program[i] << " at position " << distance(waypoints.begin(), it) << ", travel: " << distance(current_pos, it) << endl;
            current_pos = it;
        }
    }
    cout << "--> res = " << res << endl;

    return 0;
} // main
