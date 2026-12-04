
#include<vector>
#include<array>
#include<string>
#include<iostream>
#include<fstream>

using namespace std;

const static char delimiter = '-';
const static int invalidChars = 1;
const static int invalidMapSize = 2;
static bool debug = false;
static int forestWidth = {};
static int forestLength = {};

/// @brief checks if the map is a square and the map only contains '.' and '#'.
/// @param treeVec 
/// @return 
bool validateTreeMap(vector<vector<char>*>& treeVec, int& error_code)
{
    error_code = 0;
    forestWidth = treeVec[0]->size();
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

    forestLength = treeVec.size();
    debug && cout << "Width: " << forestWidth << " | Length:  " << forestLength << endl;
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
                    isSquare &= (treeLine[col + squareSize] == '#');                         // top right corner
                    isSquare &= ((*forestVec[row + squareSize])[col] == '#');                // bottom left corner 
                    isSquare &= ((*forestVec[row + squareSize])[col + squareSize] == '#');   // bottom right corner

                    if (isSquare)
                        ++squareCount;
                }
            }
        }
    }

    cout << "How many squares does the map contain?\nANSWER: " << squareCount << endl;

    // rotates a point `b` about a point `a` and puts it in `c`
    auto rotateAbout = [](const array<int,2>& b, const array<int,2>& a, array<int, 2>& c)
    {
        c[0] = -(b[1] - a[1]) + a[0];   // sin(90) = 1
        c[1] = (b[0] - a[0] + a[1]);    // cos(90) = 0
    };

    auto isTreeInForest = [&forestVec](const array<int,2>& position) -> bool
    {
        if (position[0] < 0 || position[0] >= forestWidth)
            return false;
        if (position[1] < 0 || position[1] >= forestLength)
            return false;
        if ((*forestVec[position[0]])[position[1]] == '.')
            return false;

        return true;
    };

    auto printPoint = [](const array<int,2>& point) -> bool
    {
        cout << "(" << point[0] << ", " << point[1] << ")" << endl;
        return true;
    };

    // cout << ((*forestVec[1])[19]) << endl;

    int rotatedSquareCount {};
    // find rotated squares
    for (int row = 0; row < squareLen; ++row)
    {
        const vector<char>& treeLine = *forestVec[row]; 
        for (int col = 0; col < squareWidth; ++col)
        {
            // found a tree, check for a square
            if (treeLine[col] == '#')   // this tree is the top left corner
            {
                array<int, 2> p1 = {row, col};
                for (int rowOffset = 1; rowOffset + row < squareLen; ++rowOffset)   // add a row offset
                {
                    array<int, 2> p2 = {row + rowOffset, INT_MAX};  // a point in the matrix offset by the starting point at (`row`, `col`), `p1`

                    for (int colOffset = 1; colOffset + col < squareWidth; ++ colOffset)
                    {
                        p2[1] = col + colOffset;
                        // debug && printPoint(p2);

                        if (isTreeInForest(p2))  // check if `p2` is a tree in the forest matrix
                        {
                            array<int,2> p3 {}, p4 {};
                            
                            // find `p3` by rotating `p2` about `p1`
                            rotateAbout(p2, p1, p3);

                            // find `p4` by rotating `p1` about `p3`
                            rotateAbout(p1, p3, p4);

                            // debug && printPoint(p3);
                            // debug && printPoint(p4);

                            if (isTreeInForest(p3) && isTreeInForest(p4))
                                ++rotatedSquareCount;
                        }
                    }
                }
            }
        }
    }

    cout << "how many squares does the map contain?\nANSWER: " << (squareCount + rotatedSquareCount) << endl;

    // clean up memory
    for (vector<char>* ptr : forestVec)
        delete ptr;
    forestVec.clear();

    return 0;
}
