
#include<format>
#include<iostream>
#include<fstream>
#include<vector>
#include<set>
#include<string>
#include<algorithm>
#include<cmath>
#include<climits>

using namespace std;

static bool debug = false;
static char delimiter = '-';

bool printVec(vector<string>& vec)
{
    cout << "[";
    for (string& s : vec)
    {
        cout << s << ", ";
    }
    cout << "]" << endl;
    return true;
}

void getButtons(const string& line, vector<string>& result)
{
    string button = {};
    for (const char& c : line)
    {
        if (c == '[' || c ==']')
            continue;
        
        if (c == ' ')
        {
            result.push_back(button);
            button.clear();
            continue;
        }
        button += c;
    }

    result.push_back(button);   // add the last button

    auto cmp = [](const string& a, const string& b) -> bool
    {
        return a.size() < b.size();
    };

    sort(result.begin(), result.end(), cmp);
}

void recurr(const vector<string>& allButtons, string display, int btnPressCount, set<int>& numbersReachable)
{
    auto replace = [](string& display, const char& replaceChar, const char& replaceWith)
    {
        for (char& c : display)
        {
            if (c == replaceChar)
                c = replaceWith;
        }
    };

    auto backspace = [](string& display)
    {
        if (display.size() == 1)
            display[0] = '0';
        else    // remove the right most character
            display.pop_back();
    };

    auto arithmetic = [](string& display, const string& operation)
    {
        int displayInt = stoi(display);
        int operand = stoi(operation.substr(1));

        if (debug)
        {
            cout << "\t(before) displayInt: " << displayInt << endl;
            cout << "\tdisplay: " << display << endl;
        }

        if (operation[0] == '*')
            displayInt = displayInt * operand;
        else
            displayInt = floor(displayInt / (double)operand);
        
        // convert the int back to a string
        display = to_string(displayInt);

        if (debug)
        {
            cout << "\toperation: " << operation[0] << endl;
            cout << "\toperand: " << operand << endl;
            cout << "\t(after) displayInt: " << displayInt << endl;
        }
    };

    // pressed 3 buttons, remember the result    
    if (btnPressCount == 3)
    {
        numbersReachable.insert(atoi(display.c_str()));
        return;
    }

    string newDisplay {};
    for (const string& btn : allButtons)
    {
        newDisplay = display;
        int btnSz = btn.size();

        debug && cout << "\nbtn pressed: " << btn << endl;
        debug && cout << "old display: " << display << endl;

        if (btn == "bksp")
            backspace(newDisplay);
        else if (btnSz == 4)
        {
            // a valid replace
            if (btn[1] == '-' && (newDisplay.find(btn[0]) != string::npos))
            {
                replace(newDisplay, btn[0], btn[3]);
            }
            // couldn't perform a valid replace
            else
                continue;
        }
        // convert to octal
        else if (btnSz == 3)
        {
            newDisplay = format("{:o}", atoi(newDisplay.c_str()));
        }
        // perform division / multiplication
        else if (btnSz == 2)
        {
            arithmetic(newDisplay, btn);
        }
        // single digit
        else
        {
            if (newDisplay[0] == '0')
                newDisplay = btn;
            else
                newDisplay.append(btn);
        }
        
        int newCount = btnPressCount + 1;
        debug && cout << "pressed count: " << newCount << endl;
        debug && cout << "new display: " << newDisplay << endl;
        recurr(allButtons, newDisplay, newCount, numbersReachable);
    }
}

int main(int argc, char* argv[])
{
    /*
    Idea:
    Parse the input, record buttons: single digits, math (division, multiplication, conversions like octal), deletions, etc.

    Then starting with the single digits (or replace), press buttons: math, pressing a single digit, deletion, etc.
    until we've pressed 3, and record the final result and save it in a set.
    */

    if (argc < 2)
    {
        cout << "Not enough arguments" << endl;
        return -1;
    }

    if (argc >= 3)
        debug = true;
    
    ifstream inputFile(argv[1]);
    string line {};
    vector<string> allButtons {}, baseButtons {};   // base buttons are what we are going to use initially
    int buttonSz {};

    while (getline(inputFile, line))
    {  
        if (line[0] == delimiter)
            break;
        
        // parse the input
        getButtons(line, allButtons);
        for (const string& button : allButtons)
        {
            buttonSz = button.size();
            if (buttonSz == 1)                          // single digits
                baseButtons.push_back(button);
            else if (buttonSz == 4 && button[1] == '-') // converter
                baseButtons.push_back(button);
        }
        debug && printVec(allButtons);
    }

    // compute numbers that we can get
    set<int> numbersReachable {};
    recurr(allButtons, "0", 0, numbersReachable);

    int sum {};
    for (auto it = numbersReachable.begin(); it != numbersReachable.end(); ++it)
        sum += (*it);
    cout << "what is the sum of every number reachable in at most three button presses?\nANSWER: " << sum << endl;
    
    return 0;
}
