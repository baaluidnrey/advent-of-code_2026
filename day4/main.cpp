#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <unordered_map>
#include <cmath>
// #include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;


void combinations(const int max_value, const int combination_length, vector<vector<int>> &combinations) {

    int nb_combinations = pow(max_value, combination_length);
    vector<int> combination;
    for (size_t j = 0; j < combination_length; j++) combination.push_back(0);     // initialisation
    combinations.push_back(combination);    // add initial combination

    cout << "nb_combinations: " << nb_combinations << ", max_value: " << max_value << endl;

    int i = 0;
    int k = 0;
    do {
        combination[k]++;
        for (auto val : combination) cout << val << ", ";
        cout << endl;

        // if the last index is max, find the index that has to be changed
        if (combination[k]==max_value)
        {
            combination[k]=0;
            do {k++;}
            while (k < combination_length-1 && combination[k]==max_value-1);    // find the non-max value in ascending direction
            combination[k]++;                                                   // increase it
            do {k--; combination[k]=0;}                                         // put to zero the others values in descending direction
            while (k > 0);
        }
        i++;
        combinations.push_back(combination);
        cout << "(i: " << i << "/" << nb_combinations-1 << ") ";
        for (auto val : combination) cout << val << ", ";
        cout << endl;
    }
    while (i < nb_combinations-1);
}

void sequence_combinations(
    const vector<char> &available_chars, 
    const int &nb_question_marks, 
    const string &sequence, 
    const vector<int> &indexes, 
    vector<string> &sequences
)
{
    vector<vector<int>> all_combinations;
    combinations(available_chars.size(), nb_question_marks, all_combinations);

    cout << "combinations: ";
    for (auto combination : all_combinations) {
        cout << "(";
        for (auto val : combination) cout << val << ", " ;
        cout << "); ";
    }
    cout << endl;

    string tmp_sequence = sequence;
    for (auto combination : all_combinations) {
        for (size_t i = 0; i < nb_question_marks; i++) {
            // cout << "char at position " << combination[i] << ": " << available_chars[combination[i]] << endl;
            // cout << "should go to index " << indexes[i] << endl;
            tmp_sequence[indexes[i]] = available_chars[combination[i]];
            // tmp_sequence.replace(indexes[i], 1, available_chars[combination[i]]);
            // cout << tmp_sequence << endl;
            sequences.push_back(tmp_sequence);
        }
    }
}


int main(int argc, char *argv[])
{
    // puzzle parameters
    vector<string> barcodes;
    string str, barcode, sequence, new_sequence;
    vector<int> indexes;
    vector<char> available_chars = {'r', 'o', 'y', 'g', 'b', 'v'};
    vector<int> combination_index;
    vector<string> question_mark_combinations;
    int sequence_length = 1;
    bool barcode_OK = true;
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
        sequence_length = 1;
        barcode_OK = false;
        barcode = barcodes[i];

        if (debug) cout << "--- barcode: " << barcode << endl;

        while (!barcode_OK && sequence_length < barcode.size()) {

            sequence = barcode.substr(0, sequence_length);
            if (debug) cout << sequence << " (l = " << sequence_length << ")" << endl;

            // --- replace the '?' in the sequence ...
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

            // ... with all the combinations of the available chars
            question_mark_combinations.clear();
            if (nb_question_marks != 0) {
                sequence_combinations(available_chars, nb_question_marks, sequence, indexes, question_mark_combinations);
            }

            else question_mark_combinations.push_back(sequence);

            // TO FINISH, we should select the chars from the barcode to get the shortest sequence

            if (debug) {
                cout << "all sequences: ";
                for (auto new_sequence : question_mark_combinations) cout << " " << new_sequence << ",";
                cout << endl;
            }

            // --- then, try the combinations stopping when one is OK
            int combination_index = 0;
            int sequence_index = 0;     // index in the hypothetical sequence to print repeatedly the barcode
            int barcode_index = 0;      // index in barcode to be printed

            do {
                new_sequence = question_mark_combinations[combination_index];
                if (debug) cout << "test \"" << new_sequence << "\" on barcode \"" << barcode << "\"" << endl;

                barcode_index = 0;
                barcode_OK = true;
                do {
                    sequence_index = barcode_index % new_sequence.length();
                    barcode_OK = ((new_sequence[sequence_index] == barcode[barcode_index]) || barcode[barcode_index] == '?');

                    if (debug) cout << new_sequence[sequence_index] << " == " << barcode[barcode_index] << " ?" << endl;

                    barcode_index++;
                }
                while (barcode_OK && barcode_index < barcode.size());

                if (debug) cout << "--> barcode_OK: " << barcode_OK << endl;

                // try next combination
                combination_index++;
            }
            while (!barcode_OK && combination_index < question_mark_combinations.size());

            // if no sequence with the current length has been found, increase its length
            sequence_length++;
        }
        if (barcode_OK) {
            res += (sequence_length-1);
            if (debug) cout << "--> res = " << res << " --------------------" << endl;
        }
    }

    cout << "--> res = " << res << endl;
    return 0;
}
