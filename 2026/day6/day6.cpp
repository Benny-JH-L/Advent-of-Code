
#include<vector>
#include<fstream>
#include<iostream>
#include<string>
#include<unordered_map>
#include<set>

#define undirectedGraph unordered_map<short, set<short>>
using namespace std;

static const char delimiter = '-';
static bool debug = false;

bool printGraphConnectivity(undirectedGraph& graph)
{
    unordered_map<short, short> count {}; // counts the number of occuring in/out degrees of nodes

    for (const auto& [lightId, connectionsSet] : graph)
    {
        ++count[connectionsSet.size()];
    }

    for (const auto& [size, occurances] : count)
        cout << size << ": " << occurances << endl;
    
    return true;
}

bool printGraph(const undirectedGraph& graph)
{
    for (const auto& [key, setVal] : graph)
    {
        cout << key << ": [";
        for (const short& n : setVal)
            cout << n << ", ";
        cout << "]" << endl;
    }

    return true;
}

int main(int argc, char*argv[])
{
    /*
    Idea:
    (assuming the input is guranteed to be a full square grid - no gaps - and the length and width is odd to find the exact middle)
    Make a 2D matrix to represent the connections (or use an adjacency list). 
    Then remove all 2 out/in degree nodes, repeatedly while checking if we have one node with an in/out degree of 4 (surrounded on all four sides), this is the middle light.
    
    For example:
    if the 2D matrix represents this map visually:
    4--9--2
    |  |  |
    1--6--5
    |  |  |
    3--8--7

    Adjacency list:
    1: 4,6,3
    2: 9,5
    3: 1,8
    4: 9,1
    5: 2,7,6
    6: 1,5,8,9
    7: 5,8
    8: 3,6,7
    9: 4,2,6

    1st remove:
    1: 6
    6: 1,5,8,9
    5: 6
    8: 6
    9: 6

    After every removal, we check if there is only one node with an out/in degree of 4. If so we've found our middle light.
    
    Larger ex.
    4--9--2--10--11
    |  |  |  |   |  
    1--6--5--12--13
    |  |  |  |   |  
    3--8--7--14--15  
    |  |  |  |   |  
    16-18-19-20--21
    |  |  |  |   |  
    17-22-23-24--25
    - Keep removing

    1st removal:
    x--9--2--10--xx
    |  |  |  |   |  
    1--6--5--12--13
    |  |  |  |   |  
    3--8--7--14--15  
    |  |  |  |   |  
    16-18-19-20--21
    |  |  |  |   |  
    x-22-23-24--xx
    - Keep removing
    
    2nd removal:
    x--x--2--x--xx
    |  |  |  |   |  
    x--6--5--12--x
    |  |  |  |   |  
    3--8--7--14--15  
    |  |  |  |   |  
    x-18-19-20---x
    |  |  |  |   |  
    x-x--23-x--xx
    - Keep removing

    3rd removal:
    x--x--2--x--xx
    |  |  |  |   |  
    x--x--5--x---x
    |  |  |  |   |  
    3--8--7--14--15  
    |  |  |  |   |  
    x-x--19--x---x
    |  |  |  |   |  
    x-x--23-x--xx
    - STOP: only one node with an in/out degree of 4, node with id 7.
   
    */

    if (argc < 2)
    {
        cout << "Missing arguments..." << endl;
        return -1;
    }

    if (argc > 2)
        debug = true;
    
    ifstream inputFile(argv[1]);
    string line {}, lightIdStr {}, connectedlightIdsStr {};
    undirectedGraph graph {};

    while (getline(inputFile, line))
    {
        if (line.size() == 1 && line[0] == delimiter)
            break;
        
        connectedlightIdsStr.clear();
        lightIdStr.clear();

        int splitAt = line.find('-');
        lightIdStr = line.substr(0, splitAt);  // record the light that's connected to other lights
        connectedlightIdsStr = line.substr(splitAt + 1, line.size());  // id's of connected lights

        set<short> connectedLightIdSet {};
        // find all individual light id's that are connected
        int commaLoc = connectedlightIdsStr.find(',', 0), subStrStart = 0;
        while (commaLoc != string::npos)
        {
            connectedLightIdSet.insert(stoi(connectedlightIdsStr.substr(subStrStart, commaLoc)));    // record the light id
            subStrStart = commaLoc + 1;
            commaLoc = connectedlightIdsStr.find(',', commaLoc + 1);
        }
        // add the last light
        connectedLightIdSet.insert(stoi(connectedlightIdsStr.substr(subStrStart)));
        
        // Update adjacency list
        short lightId = stoi(lightIdStr);
        set<short>& lightIdSet = graph[lightId];

        if (lightIdSet.size() == 0)
            lightIdSet = connectedLightIdSet;   // set new set
        // add to the existing set
        else
            lightIdSet.insert(connectedLightIdSet.begin(), connectedLightIdSet.end());
        
        // update the connected light sets too with `lightId`
        for (const short& connectedLightId : connectedLightIdSet)
            graph[connectedLightId].insert(lightId);
    }

    printGraphConnectivity(graph);
    printGraph(graph);

    auto checkMiddleFound = [](const undirectedGraph& graph, short& middleLightId) -> bool
    {
        unordered_map<short, short> count {};
        for (const auto& [lightId, connectionsSet] : graph)
            ++count[connectionsSet.size()];
        
        // check if there is only one light with an in/out degree of 4
        if (count[4] == 1)
        {
            // find the id
            for (const auto& [id, set] : graph)
            {
                if (set.size() == 4)
                {
                    middleLightId = id;
                    break;
                }
            }
            return true;
        }
        return false;
    };

    // Find the middle light
    short middleLightId = -1;
    for (auto& [lightId, connectionSet] : graph)
    {
        if (checkMiddleFound(graph, middleLightId))
            break;
        
        // middle light not found, remove all nodes with in/out degree of 2
        vector<short> lightsWithInDegree2 {};
        for (const auto& [id, connectionSet] : graph)
        {
            if (connectionSet.size() == 2)
                lightsWithInDegree2.push_back(id);
        }

        // remove lights with in/out degree 2
        for (const short& lightIdDegree2 : lightsWithInDegree2)
        {
            // undirected graph, remove lights connecting to this light
            set<short>& setOfIdsToUpdate = graph[lightIdDegree2];

            for (const short& lightToUpdate : setOfIdsToUpdate)
                graph[lightToUpdate].erase(lightIdDegree2);

            // remove entry at `lightId`
            setOfIdsToUpdate.clear();
            graph.erase(lightIdDegree2);
        }

    }

    cout << "What is the ID of the light which is exactly in the middle of the grid?\nAnswer: " << middleLightId << endl;

    // clean up
    for (auto& [key, set] : graph)
        set.clear();
    graph.clear();

    return 0;
}
