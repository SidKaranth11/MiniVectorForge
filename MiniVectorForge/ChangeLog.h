
#ifndef CHANGELOG_H
#define CHANGELOG_H

#include <bits/stdc++.h>
#include "VecStore.h"

using namespace std;

class ChangeLog {
private:
    ofstream file;
    int sequence;

public:

    ChangeLog(const string& filename) {

        sequence = 0;

        ifstream input(filename);
        string line;

        while (getline(input, line)) {
            stringstream ss(line);
            int num;

            if (ss >> num) {
                if (num > sequence)
                    sequence = num;
            }
        }

        input.close();

        file.open(filename, ios::app);

        if (!file.is_open()) {
            throw runtime_error("Cannot open log file");
        }
    }

    ChangeLog(const ChangeLog&) = delete;
    ChangeLog& operator=(const ChangeLog&) = delete;

    void logInsert(const Vec& v) {

        file << ++sequence << " INSERT "
             << v.getId();

        for (double x : v.getValues()) {
            file << " " << x;
        }

        file << endl;

        file.flush();

        if (!file.good())
            throw runtime_error("Log write failed");
    }

    void logDelete(int id) {

        file << ++sequence << " DELETE "
             << id << endl;

        file.flush();

        if (!file.good())
            throw runtime_error("Log write failed");
    }

    ~ChangeLog() {
        if (file.is_open()) {
            file.close();
        }
    }

    static void recover(
        const string& filename,
        VectorStore& store
    ) {

        ifstream input(filename);

        if (!input.is_open()) {
            return;
        }

        string line;

        while (getline(input, line)) {

            stringstream ss(line);

            int seq;
            string operation;

            ss >> seq >> operation;

            if (operation == "INSERT") {

                int id;
                double value;

                ss >> id;

                vector<double> values;

                while (ss >> value) {
                    values.push_back(value);
                }

                Vec v(id, values);
                store.insert(v);
            }

            else if (operation == "DELETE") {

                int id;
                ss >> id;

                store.remove(id);
            }
        }

        input.close();
    }
};

#endif
