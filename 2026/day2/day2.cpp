
#include<fstream>
#include<iostream>
#include<vector>
#include<string>

using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "Error: not enough inputs" << endl;
        return -1;
    }

    bool debug = false;
    if (argc >= 3)
        debug = true;

    string robotProgram = {}, recurringPattern = "roygbv";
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

            if (debug && count < 8)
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

    return 0;
}
