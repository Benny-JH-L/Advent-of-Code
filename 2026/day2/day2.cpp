
#include<fstream>
#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<climits>

using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        cout << "Error: not enough inputs" << endl;
        return -1;
    }

    bool debug = false;
    if (argc >= 4)
        debug = true;

    string robotProgram = {}, recurringPattern = argv[2];
    ifstream inputFile(argv[1]);
    getline(inputFile, robotProgram); // get robot's program
    debug && cout << "robot program size: " << robotProgram.size() << "\n" << robotProgram << "\n--[end of robot program]--" << endl;

    int robotPosInt {}, distance {}, count {}, recurringPatternSize = recurringPattern.size();
    for (const char& nextPos : robotProgram)
    {
        // find distance from current position to next position
        char robotCharPos = recurringPattern[robotPosInt];
     
        debug && cout << "Curr pos (char): "<< robotCharPos << " | Next pos: " << nextPos << endl;
        debug && cout << "Curr pos (int) : "<< robotPosInt << endl;
     
        if (robotCharPos == nextPos)    // check if wraping to the same occurance (keep `robotPosInt`)
        {
            distance += recurringPatternSize;
            continue;
        }
        
        // travel until we reach `nextPos` in the robot's program
        while (true)
        {
            ++count;
            (++robotPosInt) %= recurringPatternSize; // mod by `recurringPatternSize` to cycle around string properly
            robotCharPos = recurringPattern[robotPosInt];

            if (debug && count < recurringPatternSize + 2)
            {
                cout << "robotPosChr: " << robotCharPos << endl;
                cout << "robotPosInt: " << robotPosInt << endl;
            }

            if (robotCharPos == nextPos)
            {
                // debug && cout << "breaking..." << endl;
                distance += count;
                count = {};
                break;
            }

        }
    }

    cout << "Starting at a red waypoint, what distance would the program cause the robot to travel?\nANSWER: " << distance << endl;

    /*
    Part 2 Idea:
    Count the occurance of each color. Then we can easily compute the max distance based on the number of occurances.
    ex. program: "rybryb", and reoccurring pattern is "roygbv", and starting from 'r'.
    hash map = {
    r:2,
    y:2,
    b:2}
    then the best rearrangement is "rrbbyy", we visit all the 'r' first, then after visiting all 'r's, from the last 'r', visit the furthest color. 
    Which is 'b', repeat -- visit all 'b's --, then from the last 'b' visit the next furthest color, which is 'y', repeat.
    */
    distance = {};
    unordered_map<char, int> colorOccuranceMap {};
    for (const char& color : robotProgram)  // count color occurances
        ++colorOccuranceMap[color];

    // we start at 'r', manually add an occurance to the program
    ++colorOccuranceMap['r'];
    
    if (debug)
    {
        cout << "\nColor map: \n";
        for (const auto& [key, val] : colorOccuranceMap)
        {
            cout << key << ": " << val << endl;
        }
        cout << "---end---" << endl;
    }

    robotPosInt = 0;
    // loop through each color and compute the distance: travelling from and to all the same colors represented by `robotCharPos`
    for (const auto& [color, occurances] : colorOccuranceMap)
    {
        if (occurances == 1)    // skip colors occuring once.
            continue;
        distance += (recurringPatternSize * (occurances - 1));
    }

    debug && cout << "distance: " << distance << endl;

    int minDistanceAdded = INT_MAX; // record the lowest distance added
    // loop through each color and compute the distance: travelling from one color to the next furthest color (ex. if reoccuring pattern is "roygbv", then from color 'y' the next furthest will be 'o' (if it doesn't exist, then 'r', etc.))
    for (int i = 0; i < recurringPatternSize; ++i)
    {
        int occurance = colorOccuranceMap[recurringPattern[i]];
        if (occurance == 0) // skip colors that don't appear
            continue;
        
        // find the furthest color from the current position
        for (int offset = recurringPatternSize - 1; offset > 0; --offset)
        {
            char candidate = recurringPattern[(i + offset) % 6];
            if (colorOccuranceMap[candidate] > 0)
            {
                if (debug)
                {
                    cout << "current char: " << recurringPattern[i] << endl;
                    cout << "furthest char: " << candidate << endl;
                    cout << "adding [" << offset << "] | (old) distance: " << distance << endl;
                }

                minDistanceAdded = min(minDistanceAdded, offset);
                distance += offset;
                debug && cout << "\t(new) distance: " << distance << endl;

                break;
            }
        }
    }

    // remove the lowest distance added
    distance -= minDistanceAdded;
    
    cout << "what distance would the rearranged program cause the robot to travel?\nANSWER: " << distance << endl;

    return 0;
}
