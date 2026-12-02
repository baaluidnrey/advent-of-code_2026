#include <cstddef>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;

int main(int argc, char *argv[])
{
    // puzzle parameters
    string waypoint_sequence = "roygbv";
    vector<char> program;
    unordered_map<char, int> count_instructions;
    int instruction_score;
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

    // part 2 : re-arrange the instructions to move the furthest
    if (part2) {

        // - step 1 : count the instructions
        for (auto instruction : program) {
            if (count_instructions.contains(instruction)) count_instructions[instruction] += 1;
            else count_instructions.insert({instruction, 1});
        }
        if (debug) {
            cout << "count of instructions : ";
            for (auto const& [key, val] : count_instructions)
                cout << "{" << key << ": " << val << "}, ";
            cout << endl;
        }

        // - step 2 : re-create a program with the instructions in the order that enables to move the furthest
        // we start with the first char of the sequence (travel of the full length) and then from the back of the sequence
        // and go on with the rest of the code
        program.clear();
        for (size_t i = waypoint_sequence.length(); i > 0; i--) {
            int index = i % waypoint_sequence.length();
            if (debug) cout << "index: " << index << ", char: " << waypoint_sequence[index] << endl;
            for (size_t j = 0; j < count_instructions[waypoint_sequence[index]]; j++)
                program.push_back(waypoint_sequence[index]);
        }
        
        // OR, count directly the result -> it's not that simple.
        /*
        res = 0;
        for (size_t i = 0; i < waypoint_sequence.length(); i++) {
            instruction_score = (i!=0) ? i : waypoint_sequence.length();
            if (count_instructions.contains(waypoint_sequence[i]))
                res += (instruction_score*count_instructions[waypoint_sequence[i]]);
                if (debug) cout << "res: " << res << " after adding " << count_instructions[waypoint_sequence[i]] << "x'" << waypoint_sequence[i] << "' with a score of " << instruction_score << endl;
        }
        */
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
