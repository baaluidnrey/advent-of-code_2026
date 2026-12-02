#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

int main(int argc, char *argv[])
{
    // puzzle parameters
    unordered_map<int, int> ids;
    string str;
    int id, min, max, res;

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
    while (getline(f, str)) {
        id = stoi(str);
        if (ids.contains(id)) ids[id] += 1;
        else ids.insert({id, 1});
    }
    f.close();

    // print data for debug
    if (debug) {
        for (auto const& [key, val] : ids) cout << key << ": " << val << endl;
    }

    // find the three most/less common ids in the list
    res = 1;
    cout << "-- 3 most/less common ids in the list ---" << endl;
    for (int i=0; i<3; i++){
        min = 2147483647;
        max = 0;
        for (auto const& [key, val] : ids){
            if (!part2 && val > max){
                id = key;
                max = val;
            }
            if (part2 && val < min) {
                id = key;
                min = val;
            }
        }
        ids.erase(id);
        if (!part2) cout << id << ": " << max << endl;
        else cout << id << ": " << min << endl;
        res*=id;
    } // for (int i=0; i<3; i++)
    cout << "--> res = " << res << endl;

    return 0;
} // main
