#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
class Database
{
private:
    unordered_map<string, string> data;

public:
    void set(const string &key, const string &value)
    {
        data[key] = value;
    }
    string get(const string &key)
    {
        auto it = data.find(key);
        if (it != data.end())
        {
            return it->second;
        }
        else
        {
            return "Key not found";
        }
    }
    bool remove(const string &key)
    {
        return data.erase(key)==1;
    }
    bool exists(const string &key)
    {
        return data.find(key) != data.end();
    }
};
int main()
{
    Database db;
    string command, key, value;
    while (true)
    {
        cout << ">";
        cin >> command;
        if (command == "SET")
        {
            cin >> key;
            cin >> value;
            db.set(key, value);
            cout << "Value Stored Successfully" << endl;
        }
        else if (command == "GET")
        {
            cin >> key;
            cout << db.get(key) << endl;
        }
        else if (command == "DELETE")
        {
            cin >> key;
            if (db.remove(key))
            {
                cout << "Key deleted successfully!" << endl;
            }
            else
            {
                cout << "Key not found" << endl;
            }
        }
        else if (command == "EXISTS")
        {
            cin >> key;
            if (db.exists(key))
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