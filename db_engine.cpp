#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <iomanip>

using namespace std;

// ==================== Global Variables ====================

unordered_map<string, unordered_map<string, string>> dbIndex;
bool inTransaction = false;
vector<string> transactionBuffer;
string currentTable = "";

struct Record
{
    string id, name, age, city;
};

string trim(string s)
{
    while (!s.empty() && s[0] == ' ')
        s.erase(0, 1);
    while (!s.empty() && s.back() == ' ')
        s.pop_back();
    return s;
}

// ============================Functions Starts Here============================

void insertRecord(string tableName, string id, string name, string age, string city)
{
    string record = id + "," + name + "," + age + "," + city;

    if (inTransaction)
    {
        transactionBuffer.push_back(record);
        currentTable = tableName;
    }
    else
    {
        ofstream file(tableName + ".txt", ios::app);
        file << record << "\n";
        file.close();
    }
}

void selectRecords(string tableName, string condition = "none")
{
    ifstream file(tableName + ".txt");
    bool counter = false, count = false;
    if (!file.is_open())
    {
        cout << "Table Not Found!" << endl;
        return;
    }

    string line;
    cout << " Data From Table - " << tableName << ":-" << endl;
    cout << "========================================" << endl;
    if (condition != "none")
    {
        string field, value;
        stringstream condStream(condition);

        getline(condStream, field, '=');
        getline(condStream, value, '=');

        field = trim(field);
        value = trim(value);

        for (char &c : field)
            c = tolower(c);

        while (getline(file, line))
        {
            stringstream ss(line);

            string id, name, age, city;
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, age, ',');
            getline(ss, city, ',');

            if ((field == "city" && city == value) || (field == "id" && id == value) || (field == "age" && age == value) || (field == "name" && name == value))
            {
                cout << id << " | " << name << " | " << age << " | " << city << endl;
                count = true;
            }
        }
    }
    else
    {
        while (getline(file, line))
        {
            stringstream ss(line);
            string id, name, age, city;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, age, ',');
            getline(ss, city, ',');

            cout << id << " | " << name << " | " << age << " | " << city << endl;
            counter = true;
        }
    }

    if (count == false && counter == false)
    {
        cout << "Record Not Found!" << endl;
    }
    cout << "========================================" << endl;

    file.close();
}

vector<string> splitColumns(string cols)
{
    vector<string> result;
    stringstream ss(cols);
    string col;

    while (getline(ss, col, ','))
    {
        result.push_back(col);
    }

    return result;
}

vector<string> splitConditions(string cond)
{
    vector<string> result;
    string temp;

    size_t pos = 0;
    while ((pos = cond.find("AND")) != string::npos)
    {
        temp = cond.substr(0, pos);
        result.push_back(temp);

        cond = cond.substr(pos + 3);
    }

    result.push_back(cond);

    return result;
}

void deleteRecord(string tableName, string deleteId)
{
    vector<string> records;
    string line, deletedRecord;
    bool confirmRecordDelete = false;

    ifstream file(tableName + ".txt");

    if (!file.is_open())
    {
        cout << "Table Doesn't Exist!" << endl;
        return;
    }

    while (getline(file, line))
    {
        records.push_back(line);
    }
    file.close();

    ofstream fileOut(tableName + ".txt");

    for (string record : records)
    {
        stringstream ss(record);
        string id, name, age, city;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, city, ',');

        if (id != deleteId)
        {
            fileOut << record << "\n";
        }
        else
        {
            deletedRecord = record;
            confirmRecordDelete = true;
        }
    }
    fileOut.close();

    if (confirmRecordDelete)
    {
        stringstream ss(deletedRecord);
        string id, name, age, city;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, city, ',');
        cout << "Record: " << id << " | " << name << " | " << age << " | " << city << endl;
        cout << "Deleted Successfully!" << endl;
    }
    else
    {
        cout << "Record Not Found! Please Check The ID Again!" << endl;
    }
}

void updateRecord(string tableName, string updateId, string condition)
{
    stringstream condStream(condition);
    string field, value;

    getline(condStream, field, '=');
    getline(condStream, value, '=');

    field = trim(field);
    value = trim(value);
    for (char &c : field)
        c = tolower(c);

    ifstream file(tableName + ".txt");
    if (!file.is_open())
    {
        cout << "Table Doesn't Exist!" << endl;
        return;
    }
    vector<string> records;
    string line;

    while (getline(file, line))
    {
        records.push_back(line);
    }
    file.close();

    ofstream fileOut(tableName + ".txt");

    bool found = false;

    for (string record : records)
    {
        stringstream rs(record);

        string id, name, age, city;

        getline(rs, id, ',');
        getline(rs, name, ',');
        getline(rs, age, ',');
        getline(rs, city, ',');

        if (id == updateId)
        {
            found = true;

            if (field == "name")
                name = value;
            else if (field == "age")
                age = value;
            else if (field == "city")
                city = value;
        }

        fileOut << id << "," << name << "," << age << "," << city << "\n";
    }

    fileOut.close();

    if (found)
        cout << "Record updated successfully\n";
    else
        cout << "Record not found\n";
}

void createTable(string tableName)
{
    ifstream checkFile(tableName + ".txt");
    if (checkFile.is_open())
    {
        cout << "Table Name: " << tableName << " is Already Exist!";
    }
    else
    {
        ofstream file(tableName + ".txt");
        file.close();
    }
    checkFile.close();
}

unordered_map<string, string> buildIndex(string tableName)
{
    unordered_map<string, string> index;

    ifstream file(tableName + ".txt");
    if (!file.is_open())
    {
        cout << "Table not found\n";
        return index;
    }

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string id;

        getline(ss, id, ',');

        index[id] = line;
    }

    file.close();
    return index;
}

void printHeader()
{
    cout << "+----+--------+-----+-----------+\n";
    cout << "| ID | Name   | Age | City      |\n";
    cout << "+----+--------+-----+-----------+\n";
}

void printRow(Record r)
{
    cout << "| "
         << setw(2) << left << r.id << " | "
         << setw(6) << left << r.name << " | "
         << setw(3) << left << r.age << " | "
         << setw(9) << left << r.city << " |\n";
}

// ============================Functions Ends Here============================

int main()
{
    cout << "DB Engine Started!" << endl;
    while (true)
    {
        string input, command;

        cout << "Enter Command: ";
        getline(cin, input);

        if (input == "EXIT" || input == "exit")
            break;

        stringstream ss(input);
        ss >> command;

        for (char &c : command)
            c = toupper(c);

        if (command == "BEGIN")
        {
            inTransaction = true;
            transactionBuffer.clear();
            currentTable = "";
            cout << "[OK] Transaction started\n";
        }
        else if (command == "COMMIT")
        {
            if (!inTransaction)
            {
                cout << "No active transaction\n";
            }
            else
            {
                ofstream file(currentTable + ".txt", ios::app);
                for (string record : transactionBuffer)
                {
                    file << record << "\n";
                }

                file.close();

                cout << "Transaction committed\n";

                for (string record : transactionBuffer)
                {
                    stringstream ss(record);
                    string id;
                    getline(ss, id, ',');

                    dbIndex[currentTable][id] = record;
                }
                transactionBuffer.clear();
                inTransaction = false;
            }
        }
        else if (command == "ROLLBACK")
        {
            if (!inTransaction)
            {
                cout << "No active transaction\n";
            }
            else
            {
                transactionBuffer.clear();
                inTransaction = false;

                cout << "Transaction rolled back\n";
            }
        }
        else if (command == "INSERT")
        {
            string tableName, id, name, age, city;
            if (!(ss >> tableName >> id >> name >> age >> city))
            {
                cout << "Invalid INSERT format\n";
                return 0;
            }

            insertRecord(tableName, id, name, age, city);

            cout << "Insert successful.\n";
        }
        else if (command == "SELECT")
        {
            string column, fromWord, tableName;
            string orderWord, byWord, orderField, limitWord;
            int limitValue = -1;
            bool orderAsc = true;
            ss >> column >> fromWord >> tableName;

            vector<string> columns = splitColumns(column);

            for (char &c : fromWord)
                c = toupper(c);

            if (fromWord != "FROM")
            {
                cout << "Invalid SELECT syntax\n";
            }
            else
            {
                vector<Record> results;

                ifstream file(tableName + ".txt");
                string line, condition, whereWord;
                streampos pos = ss.tellg();

                bool hasWhere = false;

                if (ss >> whereWord)
                {
                    string temp = whereWord;
                    for (char &c : temp)
                        c = toupper(c);

                    if (temp == "WHERE")
                    {
                        hasWhere = true;

                        getline(ss, condition);

                        size_t posOrder = condition.find("ORDER");
                        if (posOrder != string::npos)
                        {
                            condition = condition.substr(0, posOrder);
                        }

                        stringstream condStream(condition);
                        string field, value;

                        getline(condStream, field, '=');
                        getline(condStream, value, '=');

                        field = trim(field);
                        value = trim(value);

                        for (char &c : field)
                            c = tolower(c);

                        if (field == "id")
                        {
                            bool found = false;
                            if (inTransaction)
                            {
                                for (string record : transactionBuffer)
                                {
                                    stringstream ts(record);
                                    string tid;
                                    getline(ts, tid, ',');

                                    if (tid == value)
                                    {
                                        stringstream ss(record);
                                        string id, name, age, city;

                                        getline(ss, id, ',');
                                        getline(ss, name, ',');
                                        getline(ss, age, ',');
                                        getline(ss, city, ',');

                                        results.push_back({id, name, age, city});
                                        found = true;
                                        break;
                                    }
                                }
                            }

                            if (dbIndex.find(tableName) == dbIndex.end())
                            {
                                dbIndex[tableName] = buildIndex(tableName);
                            }

                            auto &index = dbIndex[tableName];

                            if (index.find(value) != index.end())
                            {
                                string record = index[value];

                                stringstream ss(record);
                                string id, name, age, city;

                                getline(ss, id, ',');
                                getline(ss, name, ',');
                                getline(ss, age, ',');
                                getline(ss, city, ',');

                                results.push_back({id, name, age, city});
                            }
                        }
                        else
                        {
                            ifstream file(tableName + ".txt");
                            string line;
                            bool found = false;

                            while (getline(file, line))
                            {
                                stringstream ss(line);
                                string id, name, age, city;

                                getline(ss, id, ',');
                                getline(ss, name, ',');
                                getline(ss, age, ',');
                                getline(ss, city, ',');

                                vector<string> conditions = splitConditions(condition);
                                bool match = true;
                                for (string cond : conditions)
                                {
                                    string field, value;
                                    stringstream cs(cond);

                                    getline(cs, field, '=');
                                    getline(cs, value, '=');

                                    for (char &c : field)
                                        c = tolower(c);

                                    if ((field == "city" && city != value) ||
                                        (field == "name" && name != value) ||
                                        (field == "age" && age != value))
                                    {
                                        match = false;
                                        break;
                                    }
                                }

                                if (match)
                                {
                                    found = true;

                                    results.push_back({id, name, age, city});
                                }
                            }

                            if (!found)
                            {
                                cout << "Record Not Found!" << endl;
                            }

                            file.close();
                        }
                    }
                    else
                    {
                        ss.seekg(pos);
                    }
                }

                if (!hasWhere)
                {
                    ifstream file(tableName + ".txt");
                    string line;

                    while (getline(file, line))
                    {
                        stringstream ss(line);
                        string id, name, age, city;

                        getline(ss, id, ',');
                        getline(ss, name, ',');
                        getline(ss, age, ',');
                        getline(ss, city, ',');

                        results.push_back({id, name, age, city});
                    }

                    file.close();
                }

                file.close();

                while (ss >> orderWord)
                {
                    for (char &c : orderWord)
                        c = toupper(c);

                    if (orderWord == "ORDER")
                    {
                        ss >> byWord >> orderField;

                        string temp;
                        if (ss >> temp)
                        {
                            for (char &c : temp)
                                c = toupper(c);

                            if (temp == "DESC")
                                orderAsc = false;
                            else if (temp == "ASC")
                                orderAsc = true;
                            else
                            {
                                ss.seekg(-((int)temp.length()), ios_base::cur);
                            }
                        }
                    }
                    else if (orderWord == "LIMIT")
                    {
                        ss >> limitValue;
                    }
                }

                for (char &c : orderField)
                    c = tolower(c);

                if (!orderField.empty())
                {
                    sort(results.begin(), results.end(), [&](Record a, Record b)
                         {
                            if (orderField == "id") return orderAsc ? a.id < b.id : a.id > b.id;
                            if (orderField == "name") return orderAsc ? a.name < b.name : a.name > b.name;
                            if (orderField == "age") return orderAsc ? stoi(a.age) < stoi(b.age) : stoi(a.age) > stoi(b.age);
                            if (orderField == "city") return orderAsc ? a.city < b.city : a.city > b.city;
                            return true; });
                }

                int count = 0;

                printHeader();

                for (auto &r : results)
                {
                    if (limitValue != -1 && count >= limitValue)
                        break;

                    printRow(r);
                    count++;
                }

                cout << "+----+--------+-----+-----------+\n";

                if (results.empty())
                {
                    cout << "No records found.\n";
                }
            }
        }
        else if (command == "DELETE")
        {
            string tableName, deleteId;
            ss >> tableName;
            ss >> deleteId;
            deleteRecord(tableName, deleteId);
        }
        else if (command == "UPDATE")
        {
            string tableName, updateId, condition;
            ss >> tableName >> updateId >> condition;
            updateRecord(tableName, updateId, condition);
        }
        else if (command == "CREATE")
        {
            string temp, tableName;
            ss >> temp >> tableName;

            if (temp == "TABLE")
            {
                createTable(tableName);
            }
            else
            {
                cout << "Invalid CREATE Command!" << endl;
            }
        }
        else
        {
            cout << "Invalid Command!" << endl;
        }
    }

    cout << "DB Engine Exited!" << endl;
    return 0;
}