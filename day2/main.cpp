#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;

int main(int argc, char *argv[])
{
    // puzzle parameters
    string waypoint_sequence = "roygbv";
    vector<char> program;
    int res = 0;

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
        if (c!='\n') program.push_back(c);
    }

    // print data for debug
    if (debug) {
        cout << "program: ";
        for (auto p : program) cout << p;
        cout << endl;
    }

    // look for the next char from the program in the waypoints sequence
    size_t pos = 0;
    string new_sequence;
    res = 0;
    for (size_t i = 0; i < program.size(); i++) {

        if (debug) cout << "waypoint_sequence: " << waypoint_sequence << endl;

        // get position
        pos = waypoint_sequence.find(program[i]);
        if (pos==0) pos += waypoint_sequence.length(); // if it the first char, it meens that we need to travel a full sequence
        if (debug) cout << "Found " << program[i] << " at position " << pos << endl;

        // sequence permutation
        new_sequence = waypoint_sequence.substr(pos, waypoint_sequence.length());
        new_sequence += waypoint_sequence.substr(0, pos);
        waypoint_sequence = new_sequence;

        // update res
        res += pos;
    }
    cout << "--> res = " << res << endl;

    return 0;
}
