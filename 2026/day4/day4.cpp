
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
    auto isValidInstruction = [](const string& instruction, const string& barcodeStr, int& indexFailedAt) -> bool
    {
        int instructionSz = instruction.size();
        
        if (instructionSz == 0)
            return false;
        
        for (int i = 0; i < barcodeStr.size(); ++i)
        {
            if (barcodeStr[i] == '?')   // skip '?'
                continue;

            if (barcodeStr[i] != instruction[i % instructionSz])
            {
                indexFailedAt = i;
                return false;
            }
        }

        return true;
    };
    
    // stop building this instruction
    if (instruction.size() + 1 > barcode.size())
        return;
    
    for (auto it = barcodeColors.cbegin(); it != barcodeColors.end(); ++it)
    {
        string newInstruction = instruction + *it;

        // check if the instruction is valid for the barcode
        int indexFailedAt = INT_MAX;
        if(isValidInstruction(newInstruction, barcode, indexFailedAt) && (int)newInstruction.size() < minSz)
        {
            minSz = min(minSz, (int)newInstruction.size()); // update min instruction size
            debug && cout << "\tsmallest instruction: " << newInstruction << " | size: " << newInstruction.size() << endl;
            break;  // stop adding to this instruction pattern
        }

        // debug && cout << "newInst: " << newInstruction << endl;
        // debug && cout << "barcode: " << barcode << endl;
        // debug && cout << "fail at: " << indexFailedAt << endl;

        // if this is true, somewhere in the first 'x' colors in `newInstruction` failed when compared to `barcode`.
        // ex. barcode = "rroo???",  newInstruction = "y", failed at 'y', don't keep building this instruction
        if (indexFailedAt < newInstruction.size())
            continue;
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

    auto updateBarcodeColors = [&barcodeColors](const string& barcodeStr)
    {
        // record the colors that appear in the barcode
        for (int i = barcodeStr.size() - 1; i >= 0; --i)
        {
            const char& color = barcodeStr[i];
            if (color != '?')
                barcodeColors.insert(color);
        }
    };

    while (getline(fileInput, barcodeStr))
    {
        if (barcodeStr[0] == delimiter)
            break;
        
        barcodeColors.clear();
        debug && cout << "Barcode: " << barcodeStr << endl;

        // record the colors that appear in the barcode
        updateBarcodeColors(barcodeStr);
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

    cout << "(Part 1) What is the total number of required instructions?\nANSWER: " << totalInstructions << endl << endl;

    barcodeColors.clear();
    barcodeStr.clear();

    // reopen the file from the begining
    fileInput.clear();
    fileInput.close();
    fileInput.open(argv[1]);

    string tmpStr {};
    
    // build the long barcode
    while (getline(fileInput, tmpStr))
    {
        if (tmpStr[0] == delimiter)
            break;
        
        barcodeStr += tmpStr;
        // debug && cout << barcodeStr << endl; 
        updateBarcodeColors(tmpStr);
    }

    if (debug)
    {
        cout << "(part 2) barcode: " << barcodeStr << endl;
        printBarcodeColors();
    }

    string instruction {};
    int minSz = INT_MAX;
    findSmallestInstructionSize(instruction, barcodeStr, barcodeColors, minSz);

    cout << "(Part 2) What is the total number of required instructions?\nANSWER: " << minSz << endl;

    return 0;
}
