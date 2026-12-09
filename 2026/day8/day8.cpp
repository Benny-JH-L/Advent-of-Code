
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

static bool debug = false;
static char delimiter = '-';

int main(int argc, char*argv[])
{
    if (argc < 2)
    {
        cout << "Missing arguments" << endl;
        return -1;
    }

    if (argc > 2)
        debug = true;
    
    ifstream fileInput(argv[1]);
    string line {}, seed {}, tmpStr {};
    int passStart = -1, passLen = -1;
    while (getline(fileInput, line))
    {
        if (line.empty())
            break;
        if (line[0] == delimiter)
            break;
        
        int colonLoc = line.find(':');
        if (colonLoc == string::npos)
            break;
        colonLoc += 2;  // skip the colon and space
        tmpStr = line.substr(colonLoc, line.size() - colonLoc);
        
        if (seed.empty())
            seed = tmpStr;
        else if (passStart == -1)
            passStart = stoi(tmpStr);
        else if (passLen == -1)
            passLen = stoi(tmpStr);
    }

    if (debug)
    {
        string s = "seed: " + seed + "\nstart: " + to_string(passStart) + "\nlength: " + to_string(passLen);
        cout << s << endl;
    }

    // build the password until it is of length `passStart` + `passLen`
    tmpStr.clear();
    for (int copyStart = 0, copySz = 1; seed.size() < (passStart + passLen); ++copyStart, ++copySz)
    {
        tmpStr = seed.substr(copyStart, copySz);
        reverse(tmpStr.begin(), tmpStr.end());      // reverse the substring
        seed.append(tmpStr.begin(), tmpStr.end());  // add the substring to the end of the password
    }

    debug && cout << "seed expanded: " << seed << endl;

    string password = seed.substr(passStart - 1, passLen);
    cout << "(Part 1) Using the seed, password start, and password length given to you by the Elves, what is the password?\nANSWER: " << password << endl;

    return 0;
}
