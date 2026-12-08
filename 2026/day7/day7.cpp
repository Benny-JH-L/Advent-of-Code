
#include<iostream>
#include<fstream>
#include<unordered_map>
#include<string>
#include<vector>
#include<set>
#include<climits>
#include<cmath>
#include<any>
#include<algorithm>

#define knownLocMap unordered_map<string, pair<int, int>>
#define offsetLocMap unordered_map<string, pair<string, pair<int, int>>>
#define betweenLocMap unordered_map<string, pair<string, string>>
#define aliasMap unordered_map<string, set<string>>

using namespace std;

static bool debug = false;
static const char delimeter = '-';

enum class ConstraintParseSetting 
{
    NONE,
    from,
    betweem
};

pair<int,int> static operator+ (const pair<int,int>& coord1, const pair<int,int>& coord2)
{
    return {coord1.first + coord2.first, coord1.second + coord2.second};
}

pair<int,int> static operator- (const pair<int,int>& coord1, const pair<int,int>& coord2)
{
    return {coord1.first - coord2.first, coord1.second - coord2.second};
}

pair<int,int> static operator* (const pair<int,int>& coord, const int scaler)
{
    return {coord.first * scaler, coord.second * scaler};
}

pair<int,int> static operator/ (const pair<int,int>& coord, const int scaler)
{
    return {floor(coord.first / scaler), floor(coord.second / scaler)};
}

string static coordToStr(const pair<int,int>& coord)
{
    return "(" + to_string(coord.first) + "," + to_string(coord.second) + ")";
}

int part2(const string& fileName, knownLocMap& knownLocations, const string TARGET)
{
    ifstream inputFile(fileName);
    string tmpLine {};
    vector<string> lines {};

    while (getline(inputFile, tmpLine))
    {
        if (tmpLine.empty())
            break;
        if (tmpLine[0] == delimeter)
            break;
        lines.push_back(tmpLine);
    }
    inputFile.close();
    inputFile.clear();


    auto isUnknown = [&knownLocations](const string& location, string& setUnknownLoc)
    {
        if (!knownLocations.count(location))
        {
            setUnknownLoc = location;
            return true;
        }

        return false;
    };

    // could implement a cache for the parsed result...
    unordered_map<string, pair<string, pair<string, any>>> parseConstraintCache {};
    auto parseConstraint = [&parseConstraintCache](const string& constraint, ConstraintParseSetting setting) -> pair<string, pair<string, any>>
    {
        if (setting == ConstraintParseSetting::NONE)
        {
            cout << "Error: invalid parsing setting" << endl;
            return {};
        }

        if (parseConstraintCache.count(constraint))
            return parseConstraintCache[constraint];

        string xLoc {}, yLoc {};
        any thirdElem {};   // could either be a string `zLoc` or a pair<int,int>
        
        vector<string> parsedResult {};
        int spaceLoc {}, commaLoc {}, subStrStart = 0;
        string strToAdd {};
        do 
        {
            spaceLoc = constraint.find(' ', subStrStart);
            commaLoc = constraint.find(',', subStrStart);

            // debug && cout << endl << s << endl;
            // cout << "subStrStart: " << subStrStart << endl;
            // cout << "spaceLoc: " << spaceLoc << endl;
            // cout << "commaLoc: " << commaLoc << endl;

            if ((commaLoc == string::npos && spaceLoc != string::npos) || (spaceLoc != string::npos && spaceLoc < commaLoc))
            {
                strToAdd = constraint.substr(subStrStart, spaceLoc - subStrStart);
                parsedResult.push_back(strToAdd);
                // cout << "added: " << strToAdd << endl;
                subStrStart = spaceLoc + 1;
            }
            else if (commaLoc != string::npos)
            {
                strToAdd = constraint.substr(subStrStart, commaLoc - subStrStart);
                parsedResult.push_back(strToAdd);
                // cout << "added: " << strToAdd << endl;
                subStrStart = commaLoc + 1;
            }
        }
        while (spaceLoc != string::npos || commaLoc != string::npos);
        parsedResult.push_back(constraint.substr(subStrStart));


        if (setting == ConstraintParseSetting::from)
        {
            xLoc = parsedResult[0];
            yLoc = parsedResult[parsedResult.size() - 1];
            thirdElem = make_pair(stoi(parsedResult[2]), stoi(parsedResult[3]));
        }
        else if (setting == ConstraintParseSetting::betweem)
        {
            xLoc = parsedResult[0];
            yLoc = parsedResult[3];
            thirdElem = parsedResult[parsedResult.size() - 1];
        }

        parseConstraintCache[constraint] = {xLoc, {yLoc, thirdElem}};
        return {xLoc, {yLoc, thirdElem}};
    };

    auto isSolvable = [&parseConstraint, &knownLocations](const string& constraint, ConstraintParseSetting& setType) -> int
    {
        if (constraint.find("between") != string::npos)
            setType = ConstraintParseSetting::betweem;
        else if (constraint.find("from") != string::npos)
            setType = ConstraintParseSetting::from;
        else
            return 0;
        
        int unknowns = 0;
        const auto& [xLoc, pair] = parseConstraint(constraint, setType);
        if (!knownLocations.count(xLoc))
            ++unknowns;
        if (!knownLocations.count(pair.first))
            ++unknowns;
        if (pair.second.type() == typeid(string) && !knownLocations.count(any_cast<string>(pair.second)))    // check if the 3rd element is a string, then it is a location, check if its coordinate is known
            ++unknowns;
        return unknowns;
    };
    
    bool progressMade = true;
    vector<string> updatedLines {};
    vector<int> removeIndex {}; // remove lines at index
    while (!knownLocations.count(TARGET) && progressMade)
    {
        progressMade = false;
        removeIndex.clear();

        string constraint {};
        ConstraintParseSetting type {};
        int code {};
        for (int idx = lines.size() - 1; idx >= 0; --idx)
        {
            constraint = lines[idx];
            type = ConstraintParseSetting::NONE;

            code = isSolvable(constraint, type);
            
            if (!code)
            {
                removeIndex.push_back(idx);
                continue;
            }
            if (code != 1)
                continue;
            
            string unknownLocation {};
            pair<int,int> computedLocation {INT_MAX, INT_MAX};

            if (type == ConstraintParseSetting::from) // -> x = y + offset || y = x - offset
            {
                const auto& [xLoc, pair] = parseConstraint(constraint, type);
                const auto& [yLoc, any] = pair;
                auto offsetCoord = any_cast<std::pair<int,int>>(any);

                if (isUnknown(xLoc, unknownLocation))
                    computedLocation = knownLocations[yLoc] + offsetCoord;
                else if (isUnknown(yLoc, unknownLocation))
                    computedLocation = knownLocations[xLoc] - offsetCoord;
            }
            else if (type == ConstraintParseSetting::betweem) // -> x = (y + z) / 2 || y = (x*2) - z || z = (x*2) - y
            {
                const auto& [xLoc, p] = parseConstraint(constraint, type);
                const auto& [yLoc, any] = p;
                auto zLoc = any_cast<string>(any);

                if (isUnknown(xLoc, unknownLocation))
                    computedLocation = (knownLocations[yLoc] + knownLocations[zLoc]) / 2;
                else if (isUnknown(yLoc, unknownLocation))
                    computedLocation = (knownLocations[xLoc] * 2) - knownLocations[zLoc];
                else if (isUnknown(zLoc, unknownLocation))
                    computedLocation = (knownLocations[xLoc] * 2) - knownLocations[yLoc];
            }

            if (!unknownLocation.empty())
            {
                progressMade = true;
                knownLocations[unknownLocation] = computedLocation;
                removeIndex.push_back(idx);
            }
        }

        updatedLines.clear();
        for (int r = lines.size() - 1; r >= 0; --r)
        {
            if (!count(removeIndex.begin(), removeIndex.end(), r))
                updatedLines.push_back(lines[r]);
        }
        lines.clear();
        lines = updatedLines;
    }

    if (!knownLocations.count(TARGET))
    {
        if (debug)
        {
            cout << "Constraints couldn't compute:\n";
            for (auto& line : lines)
                cout << line << endl;
            
            cout << "\n---\nConstraints COULD compute:\n";
            for (const auto& [loc, coord] : knownLocations)
                cout << loc << ": " << coordToStr(coord) << endl;
        }

        cout << "Could not find ["<<TARGET<<"] coordinates..." << endl; 
        return -1;
    }

    cout << "(Part 2) What are the coordinates of the X?\nANSWER: " << coordToStr(knownLocations[TARGET]) << endl;
    return 0;
}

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

    // if (debug)
    // {
    //     cout << "[";
    //     for (const string& str : output)
    //         cout << "\""<<str<<"\"" << ", ";
    //     cout << "]" << endl;
    // }

}

void getLocation(knownLocMap& knownLocations, offsetLocMap& offsetLocations, betweenLocMap& betweenLocations, const string locationOf, pair<int,int>& outputCoords)
{
    pair<int,int> coords {INT_MAX, INT_MAX};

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
    One map to record location's coordinates, call this `knownLocations`                            -> form: {location: [x,y]}
    One map to record a location's offset from another location, `offsetLocations`                  -> form: {location: vector<(location, [x-offset,y-offset])>}
    One map to record where a location is "between" (two locations), call this `betweenLocations`   -> form: {location: vector<(location, location)>}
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
            (offsetFromLocation, [x-offset, y-offset]) = offsetLocations[location][i]
            [x, y] = getLocation(offsetFromLocation);
            coordinate = [x + x-offset, y + y-offset]
            knownLocations[location] = coordinate   // save it
            offsetLocation[i].erase()  // remove it from this map
            if `offsetLocation[location]` is empty
                offsetLocation.erase(location)
            return coordinate
        
        if `location` is in `betweenLocations`
            (location-A, location-B) = betweenLocations[location][i], where i is some index in the range [0, vector size of entry]
            [x1, y1] = getLocation(location-A)
            [x2, y2] = getLocation(location-B)
            coordinate = [(x1 + x2) / 2, (y1 + y2) / 2]
            knownLocations[location] = coordinate
            betweenLocations[i].erase()  // remove it from this map
            if `betweenLocations[location]` is empty
                betweenLocations.erase(location)
            return coordinate
        
        if `location` is not in any of the maps
            if `location` is a value in `offsetLocations` // someLocation = offset + `location` | `location` = someLocation - offset
                (`location`, coordOffset) = offsetLocations[someLocation]
                coordinate = getLocation(someLocation) - coordOffset
                knownLocations[location] = coordinate
                return coordinate
            if `location` is a value in `betweenLocations` // someLocation = (`location` + otherLocation) / 2 | `location` = (someLocation * 2) - otherLocation
                (locA, locB) = betweenLocations[someLocation]
                otherLocation = (locA == `location` ? locB : locA)
                coordinate = (someLocation * 2) - otherLocation
                knownLocations[location] = coordinate
                return coordinate
    }
    
    JHH is between X and WQG
    - X is not an entry in `knownLocations`, `offsetLocations`, `betweenLocations`
    - X = (JHH * 2) - WQG               // a = (b + c) / 2 || b = (a*2) - c || c = (a*2) - b
    JHH is between HNJ and WQG
    - HNJ is not an entry in `knownLocations`, `offsetLocations`, `betweenLocations`
    - But HNJ is a value in other entries:
        HNJ = (JHH * 2) - WQG           --> skip this since the original line contains JHH
        HNJ = (MTF * 2) - HKK           MTF is between HNJ and HKK
        HNJ = PKGK + (-205, +343)       PKGK is +205,-343 from HNJ

        

    QCBND is between KSBB and RGPGVR
    QCBND is between GT and TSWT

    VVCVNP is -409,-61 from DDKQQ
    VVCVNP is -71,+12 from DW

    PKDQ is +105,-289 from GFHCPB
    - use this to solve for PKDQ
    PKDQ is -71,+12 from DW
    - DW = PKDQ.x + 71, PKDQ.y -12

    ST is between DDKQQ and KBQSRN
    - ST = (DDKQQ + KBQSRN) / 2
    - DDKQQ = 2*ST - KBQSRN

    */
    
    /*
    PART 2 Idea:
    One map to record location's coordinates, call this `knownLocations`
        form: {location: [x,y]}

    For each line in the input, constraint, see if it is solvable with the current information (ie only one unknown).
    Keep looping until all lines are solved, we've found target location's coordinate, or we can't solve any more.

    lines[] = parseFileInput(FILE)  // lines: string vector
    - parseFileInput(), reads a file line by line and appends the read line to output, if the line represents a known location it is skipped instead and stored in `knownLocations`
    TARGET = <some string location>

    isUnknown = [&knownLocations](location, &setVar) -> bool
        if (location is not in knownLocation)
            setVar = location
            return true
        return false
    
    progressMade = true
    while (knownLocations does not contain TARGET && progressMade)
        progressMade = false
        removeIndex[] = {}

        for (int idx = lines.size() - 1; idx >= 0; --idx)    
            constraint = lines[i]
            type = null
            code = isSolvable(constraint, type)
            - isSolvable() returns 1 if the constraint is solvable (if there is only 1 unknown), 2 if not solvable, 0 if solved.
            - sets the `type` that indicates a offset or between operation
            
            if (!code)
                removeIndex.add(idx)
                continue
            if (code == 2)
                continue

            unknownLocation = null
            computedLoc = null
            if (type is "from") -> x = y + offset || y = x - offset
                (xLoc, yLoc, offset) = parseConstraint(constraint, "from")
                - parseConstraint(..., "from"), if the input is: FWHF is -100,+71 from GCHT
                - it will return (FWHF, GCHT, (-100,+71))

                if (isUnknown(xLoc, unknownLocation))
                    computedLoc = knownLocations[yLoc] + offset
                else if (isUnknown(yLoc, unknownLocation))
                    computedLoc = knownLocations[xLoc] - offset
                
            else if (type is "between") -> x = (y + z) / 2 || y = (x*2) - z || z = (x*2) - y
                (xLoc, yLoc, zLoc) = parseConstraint(constraint, "between")
                - parseConstraint(..., "between"), if the input is: GWS is between GNWN and FSGT
                - it will return (GWS, GNWN, FSGT)

                if (isUnknown(xLoc, unknownLocation))
                    computedLoc = floor((knownLocations[yLoc] + knownLocations[zLoc]) / 2)
                else if (isUnknown(yLoc, unknownLocation))
                    computedLoc = (knownLocations[xLoc] * 2) - knownLocations[zLoc]
                else if (isUnknown(zLoc, unknownLocation))
                    computedLoc = (knownLocations[xLoc] * 2) - knownLocations[yLoc]
            
            if (computedLoc is not null)
                progressMade = true
                knownLocations[unknownLocation] = computedLoc
                removeIndex.add(idx)
        
        updatedLines = {}
        for (int r = lines.size() - 1; r >= 0; --r)
            if r is not in removeIndex
                updatedLines.add(lines[r])
        lines = updatedLines

    if (TARGET is not in knownLocations)
        report something went wrong
        return
    // otherwise TARGET found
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
    aliasMap aliasLocMap {};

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
            string& offsetLoc = parsedLine[parsedVecSz - 1];
            if (offsetLocations.count(currLocation) == 0)
                offsetLocations[currLocation] = {offsetLoc, {stoi(parsedLine[2]), stoi(parsedLine[3])}};
            else
            {
                const auto& [aliasLoc, _] = offsetLocations[currLocation];  // original location entry
                aliasLocMap[aliasLoc].insert(offsetLoc);                    // map `offsetLoc` to be ana alias of `aliasLoc`
                // cout << "alias: [" << currLocation << "]" << endl;
            }
        }
        // check if this location is between another location
        else if (line.find("between") != string::npos)
        {
            // index 3 is location A, and last element in vector is location B
            string& locA = parsedLine[3], &locB = parsedLine[parsedVecSz - 1];
            if (betweenLocations.count(currLocation) == 0)
                betweenLocations[currLocation] = {locA, locB};
            else
            {
                const auto& [aliasA, aliasB] = betweenLocations[currLocation];  // get the original entries
                aliasLocMap[aliasA].insert(locA);
                aliasLocMap[aliasB].insert(locB);
                // cout << "alias: [" << currLocation << "]" << endl;
            }
        }
        // otherwise it is a known location
        else
        {
            // last 2 elements in the parsed vector are the coordinates
            knownLocations[currLocation] = {stoi(parsedLine[parsedVecSz - 2]), stoi(parsedLine[parsedVecSz - 1])};
            // there should be no alias for known locations
        }
    }
    inputFile.clear();
    inputFile.close();

    // remove self references
    for (auto& [location, aliasSet] : aliasLocMap)
        aliasSet.erase(location);

    // find the location of SHOVEL
    pair<int,int> coordinates = {};
    getLocation(knownLocations, offsetLocations, betweenLocations, "SHOVEL", coordinates);
    cout << "(Part 1) What are the coordinates of the SHOVEL?\nANSWER: " << coordToStr(coordinates) << endl;

    part2(argv[1], knownLocations, "X");

    return 0;    
}
