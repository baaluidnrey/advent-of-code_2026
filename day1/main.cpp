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
int id, max, res;

// runtime options
bool test, debug;
for (int i = 0; i < argc; i++){
if (string(argv[i]) == "--test") test = true;
else if (string(argv[i]) == "--debug") debug = true;
}

// open input file
string input;
if (test) input = "test_input.txt";
else input = "input.txt";
cout << "input: " << input << endl;

ifstream f(input);
if (!f.is_open()){
cerr << "Error opening the input file.";
return -1;
}

// read input and put the content in the data structure
while (getline(f, str)){
id = stoi(str);
if (ids.contains(id)) ids[id] += 1;
else ids.insert({id, 1});
}
f.close();

// print data for debug
if (debug) {
for (auto const& [key, val] : ids) cout << key << ": " << val << endl;
}

// find the three most common ids in the list
res = 1;
cout << "-- 3 most common ids in the list ---" << endl;
for (int i=0; i<3; i++){
max = 0;
for (auto const& [key, val] : ids){
if (val > max){
id = key;
max = val;
}
}
ids.erase(id);
cout << id << ": " << max << endl;
res*=id;
} // for (int i=0; i<3; i++)
cout << "--> res = " << res << endl;

} // main
