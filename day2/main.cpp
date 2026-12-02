#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char *argv[])
{
    // puzzle parameters
    char initial_waypoint = 'r';
    string program = "obbvb";
    string str;
    int current_pos, founded_pos, res;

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
    getline(f, str);
    f.close();

    // go to first waypoint
    current_pos = 0;
    founded_pos = 0;
    founded_pos = str.find(initial_waypoint);
    if (founded_pos==string::npos) {
        cerr << "Error finding the first waypoint";
        return -1;
    }
    else current_pos = founded_pos;

    // search for waypoints of the program
    res = 0;
    for (int i = 0; i < program.length(); i++) {
        founded_pos = str.find(program[i], current_pos+1);
        if (founded_pos==string::npos) {
            cerr << "Error finding the waypoint";
            return -1;
        }
        else {
            res += (founded_pos-current_pos);
            if (debug) cout << "found """ << program[i] << " at position " << founded_pos << ", travel: " << founded_pos-current_pos << endl;
            current_pos = founded_pos;
        }
    }
    cout << "--> res = " << res << endl;

    return 0;
} // main
