

#include<iostream>
#include<fstream>
#include<unordered_map>
#include<string>

using namespace std;

static bool debug = false;
static const char delimeter = '-';

int main(int argc, char*argv[])
{
    /*
    Idea:
    Part 1:
    One map to record location's coordinates, call this `knownLocations`                            -> form: {location: [x,y]}
    One map to record a location's offset from another location, `offsetLocations`                  -> form: {location: (location, [x-offset,y-offset])}
    One map to record where a location is "between" (two locations), call this `betweenLocations`   -> form: {location: (location, location)}
    - location is a string

    Read the input line by line and fill the maps.
    Find where 'SHOVEL' is in the maps
    - SHOVEL is in `knownLocations` we can return its coordinates
    - otherwise, we need to find the SHOVEL location.

    If SHOVEL is in `betweenLocations`, we need the two location coordinate's, call them X and Y.
    - We can get X and Y's locations based on the map info. And calculate X and Y's coordinates when needed.

    A recursive "getLocation()" function:

    [x, y] = getLocation(SHOVEL)
    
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
    
    while(getline(inputFile, line))
    {

    }
    return 0;    
}
