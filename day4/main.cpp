#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <unordered_map>
// #include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;


void sequence_combination(const vector<char> &available_chars, const int &nb_question_marks, vector<int> &combination_index) {

    int k = 0;
    // change the combination
    combination_index[k]++;
    // if the last index is max, find the index that has to be changed
    if (combination_index[k]==available_chars.size())
    {
        combination_index[k]=0;

        cout << "combination : ";
        for (auto index : combination_index) cout << index <<"; ";
        cout << endl;

        do {k++;}
        while (k < nb_question_marks-2 && combination_index[k]==available_chars.size()-1); // find the non-max value in ascending direction
        combination_index[k]++;                                                     // increase it
        do {k--; combination_index[k]=0;}                                           // put to zero the others values in descending direction
        while (k > 0);
    }
}


int main(int argc, char *argv[])
{
    // puzzle parameters
    vector<string> barcodes;
    string str, sequence;
    vector<int> indexes;
    vector<char> available_chars = {'r', 'o', 'y', 'g', 'b', 'v'};
    vector<int> combination_index;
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
    while (getline(f, str)) {
        barcodes.push_back(str);
    }
    f.close();

    if (debug) {
        cout << "--- barcodes ---" << endl;
        for (auto barcode : barcodes) cout << barcode << endl;
        cout << endl;
    }

    // look for the shortest sequence
    for (size_t i = 0; i < barcodes.size(); i++) {
        int sequence_length = 1;
        bool barcode_OK = false;
        string barcode = barcodes[i];

        if (debug) cout << "--- barcode: " << barcode << endl;

        while (!barcode_OK && sequence_length < barcode.size()) {

            sequence = barcode.substr(0, sequence_length);
            if (debug) cout << sequence << " (l = " << sequence_length << ")" << endl;

            // --- replace the '?' in the sequence ---
            int nb_question_marks = 0;
            indexes.clear();
            for (size_t j = 0; j < sequence.length(); j++) {
                if (sequence[j] == '?') {
                    nb_question_marks++;
                    indexes.push_back(j);
                }
            }
            if (debug) {
                cout << "? : " << nb_question_marks << "x";
                cout << " at indexes (";
                for (auto index : indexes) cout << index << ", ";
                cout << " )" << endl;
            }

            // try all the combinations of the available chars
            if (nb_question_marks != 0) {
                combination_index.clear();
                for (size_t j = 0; j <= nb_question_marks-1; j++) combination_index.push_back(0);     // initialisation
                sequence_combination(available_chars, nb_question_marks, combination_index);

                for (size_t j = 0; j < combination_index.size(); j++) {
                    sequence[indexes[j]] = available_chars[combination_index[j]]; 
                }

                // print updated sequence
                if (debug) {
                    cout << "combination : ";
                    for (auto index : combination_index) cout << index <<"; ";
                    cout << endl;
                    cout << "new sequence : " << sequence << endl;
                }
            }
            
            // TO FINISH, we should select the chars from the barcode to get the shortest sequence


            barcode_OK = true;
            int j = 0;                          // index on the barcode
            while (barcode_OK && j < barcode.size()) {
                int k = j % sequence_length;    // modulo to pick the correct character in the sequence
                barcode_OK = ((sequence[k] == barcode[j]) || (sequence[k] == '?'));
                j++;
            }
            sequence_length++;
        }
        if (barcode_OK) res += (sequence_length-1);
    }

    cout << "--> res = " << res << endl;
    return 0;
}
