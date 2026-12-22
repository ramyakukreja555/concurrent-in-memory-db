#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
int main()
{
    unordered_map<string, string> database;
    string command, key, value;
    while (true)
    {
        cout << ">";
        cin >> command;
        if (command == "SET")
        {
            cin >> key;
            cin >> value;
            database[key] = value;
            cout << "Value Stored Successfully" << endl;
        }
        else if (command == "GET")
        {
            cin >> key;
            if (database.find(key) != database.end())
            {
                cout << database[key] << endl;
            }
            else
            {
                cout << "Key not found!";
            }
        }
        else if (command == "DELETE")
        {
            cin >> key;
            if (database.erase(key) == 1)
            {
                cout << "key deleted successfully" << endl;
            }
            else
            {
                cout << "key not found" << endl;
            }
        }
        else if (command == "EXISTS")
        {
            cin >> key;
            if (database.find(key) != database.end())
            {
                cout << "True" << endl;
            }
            else
            {
                cout << "False" << endl;
            }
        }
        else if (command == "EXIT")
        {
            break;
        }
        else
        {
            cout << "invalid command!";
        }
    }
    return 0;
}