/*
Check the data type of the user input
Check for specific formats and/or range
Take your program of Lab#1 and continue adding more checks on user input.

Make sure name is valid input form


(15 pts) 1. student ID, ABC-12345
It must be exactly 9 characters; the first 3 chars are lowercase or uppercase letters, and the last 5 must be 5 digits [0-9].
If a wrong format/bad input, ask for a new one until a good student ID is received (Don't forget to provide meaningful message to the users so they know what kind/format of input the program wants).

(15 pts) 2. Exam Scores
Input must be digits and whole numbers (No 99.5), otherwise, reject and ask for a new one
Must be in range [0-100]
Prevent the divide-by-zero problem from happening.

(10 pts) 3. Comments area
Must be exact YES, NO, or Y, N (both lowercase and uppercase work, but exact words)
If incorrect, ask for a new one until you get one.
(10 pts) Test your program with invalid inputs.*/

#include <iostream>
#include <stdio.h>
#include <regex>
#include <string>
#include<cstring>
using namespace std;

const size_t NAME_LIMIT = 100;
const size_t ID_LIMIT = 32;
const size_t ANS_LIMIT = 16;
const size_t MAX_SCORE = 10;

int scores[10];
int number_of_score = 0;
int sum = 0;

char name[100] = "abc";
char id[12] = " ";
char commments[5] = "NONE";
char grade = 'X';

double average = 0;

// using regular expression pattern matching to validate user input
const regex name_Pattern("^[A-Za-z]+\\s[A-Za-z]+$");
const regex id_Pattern(R"(^[A-Za-z]{3}-[0-9]{5}$)");
const regex score_Pattern(R"(^[0-9]{1,3}$)");
const regex yes_Pattern(R"(^(y|yes)$)", regex::icase);
const regex no_Pattern(R"(^(n|no)$)", regex::icase);

// Helper function to read, get rid of newline and drain the overflow, will be applied to all functions using regex to parse input
bool read_input(char *buf, size_t size)
{
    if (!fgets(buf, size, stdin))
        return false; // checks if error with fgets
    // checking if string exceds buffer size
    size_t len = strcspn(buf, "\n");
    if (buf[len] == '\n')
    {
        buf[len] = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' and c != EOF)
        {
        } // input was too long
    }
    return true;
}

bool get_YesNO(const string &prompt) // function to get and validate user input for if they enter yes || no
{
    char buf[ANS_LIMIT];

    while (true)
    {
        cout << prompt << "(YES/NO || Y/N)";
        if (!read_input(buf, sizeof buf))
            return 0;

        string ans(buf);
        if (regex_match(ans, yes_Pattern))
            return 1;
        if (regex_match(ans, no_Pattern))
            return 0;

        cerr << " Invalid please type y/n || YES/NO\n";
    }
}

int get_scores(int scores[], int max_scores) // validates scores checks if 0-100
{
    char buf[ANS_LIMIT];
    int counter=0;

    cout << "\n Enter exam scores: ENTER 'Done when finsihed.\n";

    while (counter < max_scores)
    {
        cout << "Score #" << (counter + 1) << ": ";
        if (!read_input(buf, sizeof buf))
            break;

        string in(buf);
        if (in == "done" or in == "DONE")
            break;

        if (!regex_match(in, score_Pattern))
        {
            cerr << "Invalid: WHOLE NUMBERS ONLY !!!!! or negative\n";

            continue;
        }

        int value = stoi(in);
        if (value < 0 or value > 100)
        {
            cerr << "Out of ranger 0-100 plws.\n";
            continue;
        }

        scores[counter++] = value;
    }

    return counter;
}

/*
set temp buffer with name limit size
prompt user to enter name using cout
checks if input is within buffer usinf readinput fucntiom
if it is within the buffer then use regex pattern matching to validate input
*/
string get_Name()
{
    char buf[NAME_LIMIT];
    while (true)
    {
        cout << "Please enter student name: ";
        if (!read_input(buf, sizeof buf))
            return "";

        string name(buf);
        if (regex_match(name, name_Pattern))
            return name;

        cerr << "Invalid input: Letters and single space only "
                "(Example: Xavier Dahlstet)\n";
    }
}

string get_ID() // validates input for ID abc-12345 case insensitive uses regex
{

    char buf[ID_LIMIT];
    while (true)
    {
        cout << "Please enter student ID: ";
        if (!read_input(buf, sizeof buf))
            return "";

        string student_ID(buf);
        if (regex_match(student_ID, id_Pattern))
            return student_ID;

        cerr << "Invalid input: three letters followed by five numbers "
                "(Example: abc-12345)\n";
    }
}

int main()
{

    int scores[MAX_SCORE];
    double average = 0.0;
    char grade = 'X';

    cout << "\n-----------------------------------------------\n";
    cout << "Welcome to the scoring system\n";
    cout << "-----------------------------------------------\n";

    string name = get_Name();
    string id = get_ID();

    int count = get_scores(scores, MAX_SCORE);

    cout << "\n--- REPORT ---\n";
    cout << " NAME: " << name << "\n";
    cout << "ID: " << id << "\n";

    // if statements below stops division by 0;
    if (count == 0)
    {
        cout << "No scores entered. Cannot calculate average\n";
    }
    else
    {
        int sum = 0;
        for (int i = 0; i < count; i++)
            sum += scores[i];
        average = static_cast<double>(sum) / count;

        if (average >= 90)
            grade = 'A';
        else if (average >= 80)
            grade = 'B';
        else if (average >= 70)
            grade = 'C';
        else if (average >= 60)
            grade = 'D';
        else
            grade = 'F';

        cout << "Scores entered: " << count << "\n";
        cout << "Average: " << average << "\n";
        cout << "Grade:   " << grade << "\n";
    }

    bool comment = get_YesNO("\nAdd a comment?");
    cout << "Comment requested: " << (comment ? "YES" : "NO") << "\n";

    return 0;
}


