#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <unordered_map>
// #include <algorithm>    // to be able to use find, it seems that it still uses c++11... 

using namespace std;

struct tree_struct {
    int x;
    int y;
};

int main(int argc, char *argv[])
{
    // puzzle parameters
    vector<set<int>> forest;
    string str;
    size_t nb_rows, nb_cols;
    set<int> trees_in_row;
    set<int>::iterator left_tree, right_tree;
    int x1, x2, y1, y2;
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
    nb_rows = 0;
    nb_cols = 0;
    while (getline(f, str)) {

        // update nb_rows and nb_cols
        if (nb_cols == 0) nb_cols = str.length();
        nb_rows++;

        // fill the data structure : we store the position of the trees on each row of the forest
        trees_in_row.clear();
        for (size_t i = 0; i < str.length(); i++) {
            if (str[i]=='#') trees_in_row.insert(i);
        }
        forest.push_back(trees_in_row);
    }

    // print data for debug
    if (debug) {
        cout << "--- forest :" << endl;
        for (auto row : forest) {
            for (auto tree : row) cout << tree << "; ";
            cout << endl;
        }
        cout << "---" << endl;
    }

    // part. 1 : find the squares in the forest
    res = 0;
    for (size_t y1 = 0; y1 < nb_rows-1; y1++) {
        trees_in_row = forest[y1];

        // look for hypothetical square corners if there are at least two trees in the row
        if (trees_in_row.size() > 1) {

            // first get left tree on this row (move the iterator)
            left_tree = trees_in_row.begin();
            while ( distance(left_tree, trees_in_row.end()) > 0 ) {

                // then get right tree on this row (move the iterator)
                right_tree = left_tree;
                advance(right_tree, 1);
                while( right_tree != trees_in_row.end() ) {

                    // get the position of these trees
                    x1 = *left_tree;
                    x2 = *right_tree;
                    if (debug) cout << "y1 = " << y1 << ", x1: " << x1 << ", x2: " << x2 << endl;

                    // then look if these positions exist on the row that would enable to form a square
                    y2 = y1 + (x2 - x1);
                    if (y2 < nb_rows && forest[y2].contains(x1) && forest[y2].contains(x2)) {
                        res++;
                        if (debug) cout << "res = " << res << ", found the straight square (" << x1 << ", " << y1 << "), (" << x2 << ", " << y2 << ")" << endl;
                    }
                    advance(right_tree, 1);
                }
                advance(left_tree, 1);
            }
        }
    }

    // part.2 find also the rotated squares
    // same method but looking at the right of current tree on all rows
    // (x1, y1) is the hypothetical up-left tree and (x2, y2) is the hypothetical up-right tree
    if (part2) {
        for (int y1 = 0; y1 < nb_rows-1; y1++) {
            trees_in_row = forest[y1];
            for (auto x1 : trees_in_row) { // up-left tree
                
                for (int y2 = 0; y2 < nb_rows; y2++) {
                    for (auto x2 : forest[y2]) { // up-right tree
                        auto dx = x2 - x1;
                        auto dy = y2 - y1;
                        
                        // we need to check if :
                        // 1. up-right tree is at the right of the left-tree (dx>0)
                        // 2. the two other corners of the square are in the range of the forest
                        // 3. there are trees at these corners
                        if (    dx > 0
                            &&  x1-dy >= 0 && x1-dy < nb_cols
                            &&  x2-dy >= 0 && x2-dy < nb_cols
                            &&  y1+dx >= 0 && y1+dx < nb_rows
                            &&  y2+dx >= 0 && y2+dx < nb_rows
                        ) {
                            auto x3 = x1 - dy;
                            auto y3 = y1 + dx;
                            auto x4 = x2 - dy;
                            auto y4 = y2 + dx;
                            if (forest[y3].contains(x3) && forest[y4].contains(x4)) res++;
                        }
                    }
                }
            }
        }
    }
    // we need to divide by two because the squares have all been counted twice
    // starting from top and bottom if straight
    // starting from the two left corners if rotated
    cout << "--> res = " << res/2 << endl;
    return 0;
}
