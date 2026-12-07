
#include<iostream>
#include<fstream>
#include<unordered_map>
#include<string>
#include<vector>
#include<climits>
#include<cmath>

#define knownLocMap unordered_map<string, pair<int, int>>
#define offsetLocMap unordered_map<string, pair<string, pair<int, int>>>
#define betweenLocMap unordered_map<string, pair<string, string>>

using namespace std;

static bool debug = false;
static const char delimeter = '-';

/// @brief Splits the string `s` by ' ' and ',' (spaces and commas). Then puts the separated words in the `output` vector.
/// @param s 
/// @param output 
void split(const string& s, vector<string>& output)
{

    output.clear();
    int spaceLoc {}, commaLoc {}, subStrStart = 0;
    string strToAdd {};
    do 
    {
        spaceLoc = s.find(' ', subStrStart);
        commaLoc = s.find(',', subStrStart);

        // debug && cout << endl << s << endl;
        // cout << "subStrStart: " << subStrStart << endl;
        // cout << "spaceLoc: " << spaceLoc << endl;
        // cout << "commaLoc: " << commaLoc << endl;

        if ((commaLoc == string::npos && spaceLoc != string::npos) || (spaceLoc != string::npos && spaceLoc < commaLoc))
        {
            strToAdd = s.substr(subStrStart, spaceLoc - subStrStart);
            output.push_back(strToAdd);
            // cout << "added: " << strToAdd << endl;
            subStrStart = spaceLoc + 1;
        }
        else if (commaLoc != string::npos)
        {
            strToAdd = s.substr(subStrStart, commaLoc - subStrStart);
            output.push_back(strToAdd);
            // cout << "added: " << strToAdd << endl;
            subStrStart = commaLoc + 1;
        }
    }
    while (spaceLoc != string::npos || commaLoc != string::npos);

    output.push_back(s.substr(subStrStart));

    if (debug)
    {
        cout << "[";
        for (const string& str : output)
            cout << "\""<<str<<"\"" << ", ";
        cout << "]" << endl;
    }

}

string coordToStr(const pair<int,int>& coord)
{
    return "(" + to_string(coord.first) + "," + to_string(coord.second) + ")";
}

void getLocation(knownLocMap& knownLocations, offsetLocMap& offsetLocations, betweenLocMap& betweenLocations, const string locationOf, pair<int,int>& outputCoords)
{
    pair<int,int> coords {};

    if (knownLocations.count(locationOf) > 0)
    {
        coords = knownLocations[locationOf];
    }
    else if (offsetLocations.count(locationOf) > 0)
    {
        const auto& [offsetFromLoc, c] = offsetLocations[locationOf];
        const auto& [xOffset, yOffset] = c;
        
        getLocation(knownLocations, offsetLocations, betweenLocations, offsetFromLoc, coords);
        
        coords.first += xOffset;
        coords.second += yOffset;

        knownLocations[locationOf] = coords;
        offsetLocations.erase(locationOf);
    }
    else if (betweenLocations.count(locationOf) > 0)
    {
        const auto& [locationA, locationB] = betweenLocations[locationOf];

        pair<int,int> coordA {}, coordB {};
        getLocation(knownLocations, offsetLocations, betweenLocations, locationA, coordA);
        getLocation(knownLocations, offsetLocations, betweenLocations, locationB, coordB);

        coords.first = floor((coordA.first + coordB.first) / 2);
        coords.second = floor((coordA.second + coordB.second) / 2);

        knownLocations[locationOf] = coords;
        betweenLocations.erase(locationOf);
    }

    outputCoords = coords;
}

int main(int argc, char*argv[])
{
    /*
    Idea:
    (I am assuming all locations are whole integers)
    Part 1:
    One map to record location's coordinates, call this `knownLocations`                            -> form: {location: [x,y]}
    One map to record a location's offset from another location, `offsetLocations`                  -> form: {location: (location, [x-offset,y-offset])}
    One map to record where a location is "between" (two locations), call this `betweenLocations`   -> form: {location: (location, location)}
    - location is a string

    Read the input line by line and fill the maps.
    Find where 'SHOVEL' is in the maps
    - SHOVEL is in `knownLocations` we can return its coordinates
    - otherwise, we need to find the SHOVEL location.

    [x, y] = getLocation(SHOVEL)
    
    A recursive "getLocation()" function:
    getLocation(location) -> [x ,y]
    {
        if `location` is in `knownLocations`
            return value
        
        if `location` is in `offsetLocations`
            (offsetFromLocation, [x-offset, y-offset]) = offsetLocations[location]
            [x, y] = getLocation(offsetFromLocation);
            coordinate = [x + x-offset, y + y-offset]
            knownLocations[location] = coordinate   // save it
            offsetLocation.erase(location)  // remove it from this map
            return coordinate
        
        if `location is in `betweenLocations`
            (location-A, location-B) = betweenLocations[location]
            [x1, y1] = getLocation(location-A)
            [x2, y2] = getLocation(location-B)
            coordinate = [(x1 + x2) / 2, (y1 + y2) / 2]
            knownLocations[location] = coordinate
            betweenLocations.erase(location)  // remove it from this map
            return coordinate
    }
    */

    if (argc < 2)
    {
        cout << "Missing arguments." << endl;
        return -1;
    }

    if (argc > 2)
        debug = true;
    
    ifstream inputFile(argv[1]);
    string line {};

    knownLocMap knownLocations {};
    offsetLocMap offsetLocations {};
    betweenLocMap betweenLocations {};
    
    while(getline(inputFile, line))
    {
        if (!line.empty() && line[0] == delimeter)
            break;
        
        vector<string> parsedLine {};
        split(line, parsedLine);
        string currLocation = parsedLine[0];
        int parsedVecSz = parsedLine.size();

        // check if this location is offset from another location
        if (line.find("from") != string::npos)
        {
            // index 2 is x offset, index 3 is y offset, and the last element in the vector is the location we are offsetting from
            offsetLocations[currLocation] = {parsedLine[parsedVecSz - 1], {stoi(parsedLine[2]), stoi(parsedLine[3])}};
        }
        // check if this location is between another location
        else if (line.find("between") != string::npos)
        {
            // index 3 is location A, and last element in vector is location B
            betweenLocations[currLocation] = {parsedLine[3], parsedLine[parsedVecSz - 1]};
        }
        // otherwise it is a known location
        else
        {
            // last 2 elements in the parsed vector are the coordinates
            knownLocations[currLocation] = {stoi(parsedLine[parsedVecSz - 2]), stoi(parsedLine[parsedVecSz - 1])};
        }
    }

    // find the location of SHOVEL
    pair<int,int> coordinates = {};
    getLocation(knownLocations, offsetLocations, betweenLocations, "SHOVEL", coordinates);
    cout << "What are the coordinates of the SHOVEL?\nANSWER: " << coordToStr(coordinates) << endl;

    return 0;    
}
