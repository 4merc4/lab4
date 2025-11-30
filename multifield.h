#pragma once
#include <vector>
#include <mutex>
#include <string>
#include <sstream>
using namespace std;

class MultiField {
private:
    vector<int> fields;
    vector<mutex> field_mutexes; 
    mutex string_mutex;          

public:
    MultiField(int m) : fields(m, 0), field_mutexes(m) {}

    void write(int index, int value) {
        if (index < 0 || index >= fields.size()) return;
        lock_guard<mutex> lock(field_mutexes[index]);
        fields[index] = value;
    }

    int read(int index) {
        if (index < 0 || index >= fields.size()) return 0;
        lock_guard<mutex> lock(field_mutexes[index]);
        return fields[index];
    }

    string to_string() {
        
        vector<unique_lock<mutex>> locks;
        locks.reserve(field_mutexes.size());
        for (auto& m : field_mutexes) {
            locks.emplace_back(m); 
        }

        ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < fields.size(); ++i) {
            oss << fields[i];
            if (i + 1 < fields.size()) oss << ", ";
        }
        oss << "]";
        return oss.str();
    }


    operator string() { return to_string(); }
};