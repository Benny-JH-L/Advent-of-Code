
#include<vector>
#include<fstream>
#include<iostream>
#include<string>

using namespace std;

const char delimiter = '-';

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

    return 0;
}
