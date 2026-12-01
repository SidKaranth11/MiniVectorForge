
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "VectorEngine.h"

using namespace std;

int main() {

    int dimensions;

    cout << "Enter vector dimensions: ";
    cin >> dimensions;

    if (dimensions <= 0) {
        cout << "Invalid dimensions.\n";
        return 1;
    }

    // Create engine
    VectorEngine engine(dimensions, "vector_log.txt");

    cout << "\nVector Search Engine Started!\n";

    cout << "\nAvailable commands:\n";
    cout << "INSERT <id> <values>\n";
    cout << "DELETE <id>\n";
    cout << "SEARCH <k> <query values>\n";
    cout << "RECOVER\n";
    cout << "QUIT\n";

    string line;

    cin.ignore();

    while (true) {

        cout << "\nEnter command: ";
        getline(cin, line);

        stringstream ss(line);

        string command;
        ss >> command;

        if (command == "INSERT") {

            int id;
            double value;

            if (!(ss >> id)) {
                cout << "Invalid ID.\n";
                continue;
            }

            vector<double> values;

            while (ss >> value) {
                values.push_back(value);
            }

            if (values.size() != dimensions) {
                cout << "Incorrect number of dimensions.\n";
                continue;
            }

            Vec v(id, values);

            if (engine.insert(v))
                cout << "Vector inserted successfully.\n";
            else
                cout << "Insertion failed.\n";
        }

        else if (command == "DELETE") {

            int id;

            if (!(ss >> id)) {
                cout << "Invalid ID.\n";
                continue;
            }

            if (engine.remove(id))
                cout << "Vector deleted successfully.\n";
            else
                cout << "Vector not found.\n";
        }

        else if (command == "SEARCH") {

            int k;

            if (!(ss >> k) || k < 0) {
                cout << "Invalid K.\n";
                continue;
            }

            vector<double> values;
            double value;

            while (ss >> value) {
                values.push_back(value);
            }

            if (values.size() != dimensions) {
                cout << "Incorrect query dimensions.\n";
                continue;
            }

            Vec query(-1, values);

            engine.searchAll(query, k);
        }

        else if (command == "RECOVER") {

            engine.recover();
        }

        else if (command == "QUIT") {

            cout << "Exiting program.\n";
            break;
        }

        else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
