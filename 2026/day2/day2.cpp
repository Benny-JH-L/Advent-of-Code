
#include<fstream>
#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<set>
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


    idea to "build" out the sequence without having to build it out:
    start with 'r', find the furthest color 'r' can travel to, say 'v', then from 'v' what is the furthest color from 'v', excludeing 'r', and 'v'.
    Say it is 'b', then we repeat until we have only one color left.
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

    // loop through each color and compute the distance: travelling to and from self colors
    for (const auto& [color, occurances] : colorOccuranceMap)
    {
        if (occurances == 1)    // skip colors occuring once.
            continue;
        distance += (recurringPatternSize * (occurances - 1));
    }

    // greedly find the furthest color from the current color
    set<char> consideredColors {};
    consideredColors.insert('r');   // we start at 'r'

    // Returns a pair<the distance from candidate color to furthest color available, index of the furthest color>
    auto getFurthestColorDistance = [&recurringPatternSize, &recurringPattern, &debug, &colorOccuranceMap, &consideredColors](const int& candidateIdx) -> pair<int, int>
    {
        for (int offset = recurringPatternSize - 1; offset > 0; --offset)
        {
            int candidateIndex = (candidateIdx + offset) % recurringPatternSize;
            char candidate = recurringPattern[candidateIndex];
            if (colorOccuranceMap[candidate] > 0 && consideredColors.count(candidate) == 0)
            {
                if (debug)
                {
                    cout << "curr char: " << recurringPattern[candidateIdx] << endl;
                    cout << "furthest char: " << candidate << endl;
                    cout << "\tdistance from curr to furthest: " << offset << endl;
                }

                consideredColors.insert(candidate);
                return make_pair(offset, candidateIndex);
            }
        }

        return {0, -1};
    };

    count = 0;  // counting the number of colors we've visited
    int candidateColorIdx = 0;   // the color we are considering
    for (;count < recurringPatternSize - 1; ++count)
    {
        auto [furthestDistance, furthestCharIndex] = getFurthestColorDistance(candidateColorIdx);
        distance += furthestDistance;

        if (furthestCharIndex == -1)
        {
            debug && cout << "somethin happened as intended :)" << endl;
            break;
        }
        // set new
        candidateColorIdx = furthestCharIndex;
    }
    
    cout << "what distance would the rearranged program cause the robot to travel?\nANSWER: " << distance << endl;
    return 0;
}
