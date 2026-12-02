
#include<iostream>
#include<fstream>
#include<string>
#include<unordered_map>
#include<vector>
#include<algorithm>

using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "Error: No file name" << endl;
        return -1;
    }

    bool DEBUG = false;
    if (argc > 2)   // enable debug when there are more than 2 arguments
        DEBUG = true;

    unordered_map<int,int> occurancesMap {};
    ifstream file(argv[1]);
    string line {};

    while (getline(file, line))
    {
        int num = atoi(line.c_str());
        ++occurancesMap[num];
    }

    vector<pair<int,int>> mapToVector (occurancesMap.begin(), occurancesMap.end());   // convert map to a vector of pairs
    auto sortBy = [](const pair<int,int>& a, const pair<int,int>& b)
    {
        return a.second > b.second;
    };
    sort(mapToVector.begin(), mapToVector.end(), sortBy);   // sort (descending) the vector by values 

    // debug
    if (DEBUG)
    {
        for (const auto& [key, val] : mapToVector)
        {
            cout << key << ": " << val << endl;
        }
    }

    // return the three most common IDs multiplied together
    int result = 1, vectorSize = mapToVector.size();
    for (int i = 0; i < 3; ++i)
    {
        DEBUG && cout << "id["<<i<<"]: " << mapToVector[i].first << endl;
        result *= mapToVector[i].first;
    }
    cout << "What do you get if you multiply together the three IDs which appear most often?\nANSWER: " << result << endl;

    result = 1;
    for (int i = 0; i < 3; ++i)
    {
        DEBUG && cout << "id["<<i<<"]: " << mapToVector[vectorSize - i - 1].first << endl;
        result *= mapToVector[vectorSize - i - 1].first;
    }
    cout << "What do you get if you multiply together the three IDs which appear least often?\nANSWER: " << result << endl;
}

