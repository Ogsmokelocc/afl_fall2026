


#include <iostream>
#include <cctype>
#include <typeinfo>
#include <regex>
#include <climits>
#include <vector>
#include <variant>
#include <string>

using namespace std;

//----------------------------------TEST.CPP
// alias tpye, either can be longlong or string, gets checked during runtime
//using long long becuse if its bigger than intmax will cause error then will check if it is within range of int max
using Operand = variant<long long, string>;

class ParsedInput
{
public:
    Operand left;
    char op;
    Operand right;
};

//
bool parseUserInput(const string &OgInput, ParsedInput &out, string &err);


void numberCalc(long long x, char op, long long y); // handles when both operands are ints

char shiftChar(char c, long long n);
void StringInt(const string &str, char op, long long n);







// regex pattern matching function to help with parsing input string
bool parseUserInput(const string &OgInput, ParsedInput &out, string &ThereIsAnError)
{
    // this is the pattern with the match groups which are the 0-9 the alphabet case insensitive and the operators
    regex pattern(R"(^([A-Za-z0-9]+)([+\-*/%])([A-Za-z0-9]+)$)");
    smatch this_is_a_match;

    // caling fucntio to check if match using Oginput
    if (!regex_match(OgInput, this_is_a_match, pattern))
    {
        ThereIsAnError = "Input is invalid: operand(number), operator(+,-,*,/,%), operand(number or string), no spaces";
        return false;
    };

    // grabs the left part of the operation if it exists
    string leftSide = this_is_a_match[1].str();

    //
    char op = this_is_a_match[2].str()[0]; // grabs the operator and makes sure it only grabs on character

    string rightSide = this_is_a_match[3].str();

    /*
    this basically checks the expression and classifies it if it is an operand that is int or string
     ^: start of check
     \d+: digits
     $: end of checking
     will throw an error if it is not digits like 67R
    */
    regex digits(R"(^\d+$)");

    /*
    regex alpha only matches for one char, this checks for the operator charecter in the string
    */
    regex alpha(R"(^[A-Za-z]+$)");

    /*
    anonymous function that will take a string to classify it 123 abc  the operation to be perfomred and which side of the op the string is on
    had to use https://www.geeksforgeeks.org/cpp/lambda-expression-in-c/ for a refrence i used 
    */
    auto classify = [&](const string &stringType, Operand &result, const char *side) -> bool
    {
        if (regex_match(stringType, digits))
        {
            // if pattern match for int, put it into a unsigned int first and check size to not cause overflow/underflow

            // might need to do try catch to check for error used as a refrence https://www.geeksforgeeks.org/cpp/exception-handling-c/
            try
            {

                long long v = stoll(stringType);

                if (v > INT32_MAX)
                {
                    cout << "Number is to large for signed int\n";
                    return false;
                }
                result = v;
            }
            catch (...)
            {
                cout << "number is to larger for long long\n";
                return false;
            }
        }
        else if (regex_match(stringType, alpha)) // if operand is string check for size > 100
        {
            if (stringType.size() > 100)
            {
                cout << "string is to large\n";
                return false;
            }

            result = stringType;
        }
        else
        {
            // not right charecters or numbers, not a-z or 0-9 or operator or mixes number and letter
            cout << "mix char and int, or illegal character\n";
            return false;
        }

        return true; // passed all the checks
    };


    //declaring two operand variant types to store results 
    Operand left,right;

    //run classift on both operands
    if(!classify(leftSide, left, "Left") or !classify(rightSide, right, "Right"))
    {
        return false;
    }


    if(holds_alternative<string>(left) and holds_alternative<string>(right))
    {
        cout<<"Both operands are string: please try again\n";
        return false;
    }

    out = {left, op, right}; // all validations passed 
    return true;
};


//-------------
void numberCalc(long long x, char op, long long y)
{
    //handles divison by 0;
    if((op == '/' or op == '%') and y == 0 )
    {
        cout<<"error cant divide by zero\n";
        return;
    } 

    //overflow and underflow check
    if(op == '+'){
        if(y > 0 and x > INT32_MAX - y)
        {
            cout<<"Error integer overflow detected: \n";
            return;
        }

        if(y < 0 and x < INT32_MIN - y){
            cout<<"Error integer underflow detected: \n";
            return;
        }

    } else if(op == '-'){
        if(y < 0 and x > INT32_MAX + y)
        {
            cout<<"Error integer overflow detected: \n";
            return;
        }

        if(y > 0 and x < INT32_MIN + y)
        {
            cout<<"Error integer underflow detected: \n";
            return;
        }

    } else if(op == '*'){
        if(x != 0 and y != 0){
            if(abs(x) > INT32_MAX / abs(y))
             //https://www.geeksforgeeks.org/cpp/abs-labs-llabs-functions-cc/
            {
                cout<<"Error integer overflow detected: \n";
                return;
            }
        }
    }

    //math operations pefromed
    long long result = 0;
    switch(op){
        case '+': result = x + y; break; 
        case '-': result = x - y; break; 
        case '*': result = x * y; break; 
        case '/': result = x / y; break; 
        case '%': result = x % y; break; 
    }

    cout<<"Results: "<< result<< "\n";

}


//--------------------------------


char shiftChar(char c, long long n)
{
    char base = isupper(c) ? 'A' : 'a';
    long long shifted = ((c - base) + n % 26 + 26) % 26;
    return static_cast<char>(base + shifted);
};

void StringInt(const string &str, char op, long long n)
{
    if (op == '%')
    {
        cout << "Error: % operator not allowed with strings\n";
        return;
    }

    if (op == '+')
    {
        string result = str;
        for (char &c : result)
        {
            c = shiftChar(c, n); // shiftfoward 
        }
        cout << "result: " << result << "\n";
    }
    else if (op == '-')
    {
        // shift left
        string result = str;
        for (char &c : result)
        {
            c = shiftChar(c, -n);
        }
        cout << "result: " << result << "\n";
    }
    else if (op == '*')
    {

        if (n == 0)
        {
            cout << "Empty string\n";
            return;
        }

        string result;
        result.reserve(min((long long)1024, (long long)str.size() * n));

        bool truncated = false;

        for (long long i = 0; i < n; ++i)
        {
            if ((long long)result.size() + (long long)str.size() > 1024)
            {
                result += str.substr(0, 1024 - result.size());
                truncated = true;
                break;
            }
            result += str;
        }

        if (truncated)
        {
            cout << "Warning: Warning: Warning: exceeded 1024 characters \n";
        }

        
    }
    else if (op == '/')
    {
        if (n >= (long long)str.size())
        {

            cout << "Result: (empty string)\n";
        }
        else
        {

            cout << "Result: " << str.substr(0, str.size() - n) << "\n";
        }
    }
}

