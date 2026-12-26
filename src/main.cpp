#include <iostream>
#include <unordered_map>
#include <string>
#include <optional>
#include <list>
#include <chrono>
#include<sstream>
#include<mutex>
using namespace std;
class Database
{
private:
    mutex mtx;
    unordered_map<string, string> data;
    list<string> usageOrder;
    unordered_map<string, list<string>::iterator> position;
    unordered_map<string, chrono::steady_clock::time_point> expiryTime;
    size_t capacity = 3;
    bool removeUnlocked(const string &key){
        if(data.erase(key)==1){
            usageOrder.erase(position[key]);
            position.erase(key);
            expiryTime.erase(key);
            return true;
        }
        return false;
    }

public:
    void set(const string &key, const string &value, int ttl = 0)
    {
         lock_guard<mutex> lock(mtx);
        if (ttl < 0)
            return;
        if (data.find(key) != data.end())
        {
            data[key] = value;
            usageOrder.erase(position[key]);
            usageOrder.push_front(key);
            position[key] = usageOrder.begin();
        }
        else
        {
            if (data.size() == capacity)
            {
                string lru = usageOrder.back();

                usageOrder.pop_back();

                data.erase(lru);
                position.erase(lru);
                expiryTime.erase(lru);
            }

            data[key] = value;
            usageOrder.push_front(key);
            position[key] = usageOrder.begin();
        }
        if (ttl > 0)
        {
            expiryTime[key] = chrono::steady_clock::now() + chrono::seconds(ttl);
        }
        else
        {
            expiryTime.erase(key);
        }
    }

    std::optional<string> get(const string &key)
    {
         lock_guard<mutex> lock(mtx);
        auto it = data.find(key);
        if (it != data.end())
        {
            auto exp = expiryTime.find(key);
            if (exp != expiryTime.end() && chrono::steady_clock::now() >= exp->second)
            {
                removeUnlocked(key);
                return nullopt;
            }
            usageOrder.erase(position[key]);
            usageOrder.push_front(key);
            position[key] = usageOrder.begin();
            return it->second;
        }
        else
        {
            return std::nullopt;
        }
    }
    bool remove(const string &key)
    {
        lock_guard <mutex>lock(mtx);
        return removeUnlocked(key);
    }
    bool exists(const string &key)
    {
        lock_guard<mutex> lock(mtx);
        auto it = data.find(key);

        if (it == data.end())
        {
            return false;
        }

        auto exp = expiryTime.find(key);

        if (exp != expiryTime.end() &&
            chrono::steady_clock::now() >= exp->second)
        {
            removeUnlocked(key);
            return false;
        }

        return true;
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
            cin >> key >> value;

            string ttlInput;
            getline(cin, ttlInput);

            stringstream ss(ttlInput);

            int ttl = 0;
            bool validTTL = true;

            if (ss >> ttl)
            {
                string extra;
                if (ss >> extra)
                {
                    validTTL = false;
                }
            }
            else if (ttlInput.find_first_not_of(" \t\r") != string::npos)
            {
                validTTL = false;
            }
        

            if (!validTTL||ttl < 0)
            {
                cout << "Invalid TTL!" << endl;
            }
            else
            {
                db.set(key, value, ttl);
                cout << "Value Stored Successfully" << endl;
            }
        }
        else if (command == "GET")
        {
            cin >> key;
            auto result = db.get(key);

            if (result.has_value())
            {
                cout << result.value() << endl;
            }
            else
            {
                cout << "Key not found!" << endl;
            }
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