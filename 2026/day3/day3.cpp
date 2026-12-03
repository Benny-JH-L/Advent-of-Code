
#include<vector>
#include<string>
#include<iostream>
#include<fstream>

using namespace std;

const static char delimiter = '-';
const static int invalidChars = 1;
const static int invalidMapSize = 2;
static bool debug = false;

/// @brief checks if the map is a square and the map only contains '.' and '#'.
/// @param treeVec 
/// @return 
bool validateTreeMap(vector<vector<char>*>& treeVec, int& error_code)
{
    error_code = 0;
    int forestWidth = treeVec[0]->size();
    for (vector<char>* treesPtr : treeVec)
    {
        int width = treesPtr->size();
        if (width != forestWidth)
        {
            debug && cout << width << endl;
            debug && cout << (*treesPtr)[0] << endl;
            
            error_code = invalidMapSize;
            return false;
        }
        
        for (char& c : *treesPtr)
        {
            debug && cout << c;
            if (c != '.' && c != '#')
            {
                error_code = invalidChars;
                return false;
            }
        }
        debug && cout << endl;
    }
    return true;
}

int main(int argc, char* argv[])
{

    if (argc < 2)
    {
        cout << "Error: not enough inputs..." << endl;
        return -1;
    }

    if (argc >= 3)
        debug = true;

    /*
    Idea:
    Let's think about the input as a 2D matrix.
    When we see a tree '#', we will check if this is part of a square. 
    - Note we will build the square in the right-down ward direction from the starting tree as to avoid double counting the same squares.
        Ex.
        #...#
        .....
        ..#.#
        .....
        #.#.#
        From tree at index [0][0], we make can make a square from tree's at index [0][4], [4][0], and [4][4].
        Then the tree at index [0][4], we cannot build a square in the right-down ward direction as it will index out of the matrix.
    We loop through the matrix and check if square(s) of length 2, 3, ..., to length of matrix can be made.
    */

    vector<vector<char>*> forestVec {};

    string line {};
    ifstream inputFile(argv[1]);
    while (getline(inputFile, line))
    {
        if (line.size() == 0)
            break;
        if (line[0] == delimiter) // delimiter for a line showing expected result 
            break;
        vector<char>* trees = new vector<char>(line.begin(), line.end());   // put each character in the string into a vector
        forestVec.push_back(trees);
    }
    inputFile.close();

    int error_code {};
    if (!validateTreeMap(forestVec, error_code))
    {
        string mesg {};
        switch (error_code)
        {
            case invalidMapSize:
                mesg = "Invalid map size.";
                break;
            case invalidChars:
                mesg = "Invalid characters in map.";
                break;
        }
        cout << "\n" + mesg << endl;
        return -1;
    }
    
    int squareCount {}, squareLen = forestVec.size(), squareWidth = forestVec[0]->size();
    // find squares
    for (int row = 0; row < squareLen; ++row)
    {
        const vector<char>& treeLine = *forestVec[row]; 
        for (int col = 0; col < squareWidth; ++col)
        {
            // found a tree, check for a square
            if (treeLine[col] == '#')   // this tree is the top left corner
            {
                bool isSquare = true;
                for (int squareSize = 1; squareSize < squareWidth; ++squareSize)
                {
                    // check for index out of bounds
                    if ((row + squareSize >= squareLen) || (col + squareSize >= squareWidth))
                        break;
                    
                    isSquare = true;
                    isSquare = isSquare && (treeLine[col + squareSize] == '#');                         // top right corner
                    isSquare = isSquare && ((*forestVec[row + squareSize])[col] == '#');                // bottom left corner 
                    isSquare = isSquare && ((*forestVec[row + squareSize])[col + squareSize] == '#');   // bottom right corner

                    if (isSquare)
                        ++squareCount;
                }
            }
        }
    }

    cout << "How many squares does the map contain?\nANSWER: " << squareCount << endl;

    // clean up memory
    for (vector<char>* ptr : forestVec)
        delete ptr;
    forestVec.clear();

    return 0;
}
