
#include <iostream>
#include <string>
#include <map>
using namespace std;

#define integer int //short //long long //int

integer goldRabbits(int n)
{
    //Implements the fibonacci function and maps
    static map< int , integer > backing = {{0,1},{1,1}};
    try
    {
        static bool overflowDetected = false;
        static integer starting = -2;
        //Records the final desired fibo calculation.
        if(n > starting)
        {
            starting = n;
        }

        //If x = -1 Print map
        if(n == -1)
        {
            cout << endl << "Fibo map contents:" << endl;
            map<int,integer>::iterator it = backing.begin();
            while(it != backing.end())
            {
                cout << it->first << ":" << it->second << endl;
                it++;
            }
            cout << "end of fibo map" << endl << endl;
            return -1;
        }
        //0:1 & 1:1
        else if(n <= 1)
        {
            return 1;
        }

        else
        {
            if(backing.count(n) == 1)
            {
                return backing[n];
            }
            else if(overflowDetected)
            {
                //Reset overflow detected for a new fibo calculation
                if(n == starting)
                {
                    overflowDetected = false;
                }
                else
                {
                    return 0;
                }

            }

            //else
            integer output = goldRabbits(n-1) + goldRabbits(n-2);

            //Checks for last run
            if(n == starting)
            {
                starting = -2;
            }

            //Check for overflow error, prevent future numbers being printed
            if(overflowDetected)
            {
                return -2; //Needs to be after output because that's where the recursion resumes.
                          //Total output will be -2;
            }
            else if(output < 0)
            {
                overflowDetected = true;
                integer overflowValue = backing[n-1] + backing[n-2]; //To keep datatype
                string errorString = "Overflow at fibo(" + to_string(n) + "): " + to_string(overflowValue) +"\n";
                throw errorString;
            }
            //Add to map
            backing[n] = output;
            return output;
        }
    }
    //Catch overflow exception
    catch(string e)
    {
        cout << e;
        return -2;
    }
    
}

int main(int argc, char* argv[])
{
    //For each argument passed
    for(int i = 1; i < argc; i++)
    {
        try
        {
            //Check for type
            int input = stoi(argv[i]);

            //It is an integer, respond appropriately
            if(input < -1)
            {
                cout << input << " is less than -1." << endl;
            }
            else
            {
                //Different options for different formats.
                cout << "fibo(" << input << "): ";
                integer output = goldRabbits(input);
                if (output >-1)
                {
                    cout << output << endl;
                }
            }
            
        }
        catch(const invalid_argument& e)
        {
            cout << argv[i] << " is not an integer." << endl;
        }
        
    }
    return 0;
}