
#include<climits>
#include<cmath>
#include<iostream>
#include<fstream>
#include<string>
#include<set>

using namespace std;

static bool debug = false;
static char delimiter = '-';

/// @brief Finds the smallest instruction size for the `barcode` and puts it in `minSz`.
/// @param instruction 
/// @param barcode 
/// @param barcodeColors 
/// @param minSz 
void findSmallestInstructionSize(const string& instruction, const string& barcode, const set<char>& barcodeColors, int& minSz)
{
    auto isValidInstruction = [](const string& instruction, const string& barcodeStr) -> bool
    {
        int instructionSz = instruction.size();
        
        if (instructionSz == 0)
            return false;
        
        for (int i = 0; i < barcodeStr.size(); ++i)
        {
            if (barcodeStr[i] == '?')   // skip '?'
                continue;

            if (barcodeStr[i] != instruction[i % instructionSz])
                return false;
        }

        return true;
    };

    // stop building this instruction
    if (instruction.size() > barcode.size())
        return;
    
    for (auto it = barcodeColors.cbegin(); it != barcodeColors.end(); ++it)
    {
        string newInstruction = instruction + *it;
        
        // check if the instruction is valid for the barcode
        if(isValidInstruction(newInstruction, barcode))
        {
            minSz = min(minSz, (int)newInstruction.size()); // update min instruction size
            break;  // stop adding to this instruction pattern
        }

        findSmallestInstructionSize(newInstruction, barcode, barcodeColors, minSz);
    }
    
}

int main(int argc, char*argv[])
{
    if (argc < 2)
    {
        cout << "Not enough arguments" << endl;
        return -1;
    }

    if (argc >= 3)
        debug = true;
    
    /*
    Idea:
    Read and process line by line.
    - Note If the line contains only '?' or has only one color, the number of instructions to give the printer is 1.

    We can brute force the `instruction` since the barcode length isn't very large :) -- use only the colors that have already appeared!
    - read the barcode and record the colors that appear
    - using another string, build the instruction one color at a time and check if it works when given to the printer.
    - when it works, record the instruction length and check the next barcode.
    - we would need to check all possibilities and record the smallest instruction found -- prune larger one's.

    Optimization:
    - When a color is in a even index, the instruction should have that color in even index's, similar idea for odd. -?
    */

    ifstream fileInput(argv[1]);
    string barcodeStr {};
    set<char> barcodeColors {};
    int totalInstructions {};

    auto printBarcodeColors = [&barcodeColors]() -> bool
    {
        cout << "barcode colors: [";
        for (auto& color : barcodeColors)
        {
            cout << color << ", ";
        }
        cout << "]" << endl;
        return true;
    };

    while (getline(fileInput, barcodeStr))
    {
        if (barcodeStr[0] == delimiter)
            break;
        
        barcodeColors.clear();
        debug && cout << "Barcode: " << barcodeStr << endl;

        // record the colors that appear in the barcode
        for (int i = barcodeStr.size() - 1; i >= 0; --i)
        {
            const char& color = barcodeStr[i];
            if (color != '?')
                barcodeColors.insert(color);
        }
        debug && printBarcodeColors();

        // no colors mean only '?', instruction of size 1 is required.
        if (barcodeColors.size() == 0)
        {
            ++totalInstructions;
            continue;
        }

        // brute force to find a valid `instruction`
        string instruction {};
        int minSz = INT_MAX;
        findSmallestInstructionSize(instruction, barcodeStr, barcodeColors, minSz);
        totalInstructions += minSz;
        debug && cout << "\tInstructions required: " << minSz << endl;
    }

    cout << "What is the total number of required instructions?\nANSWER: " << totalInstructions << endl;

    return 0;
}
