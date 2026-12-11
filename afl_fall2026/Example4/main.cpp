#include "calculator.hpp"

//clang++ -std=c++17 main.cpp -o calculator && ./calculator  
// use above to compile and run
int main()
{
    string input;

    while (true)
    {
        cout << "Enter expression (or 'quit'): ";

        if (!getline(cin, input))
            break;
        if (input == "quit")
            break;

        bool hasSpace = false;
        for (char c : input)
        {
            if (isspace(c))
            {
                hasSpace = true;
                break;
            }
        }

        if (hasSpace)
        {
            cout << "No white space allowed\n";
            continue;
        }

        ParsedInput parsed;
        string err;

        if (!parseUserInput(input, parsed, err))
        {
            cout << "Error: " << err << "\n";
            continue;
        }

        bool leftIsInt = holds_alternative<long long>(parsed.left);
        bool rightIsInt = holds_alternative<long long>(parsed.right);

        if (leftIsInt && rightIsInt)
        {
            numberCalc(
                get<long long>(parsed.left),
                parsed.op,
                get<long long>(parsed.right));
        }
        else if (!leftIsInt && rightIsInt)
        {
            StringInt(get<string>(parsed.left),parsed.op, get<long long>(parsed.right));
        }
        else if (leftIsInt && !rightIsInt)
        {

            StringInt(get<string>(parsed.right),parsed.op,get<long long>(parsed.left));
        }
    }

    return 0;
};