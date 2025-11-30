#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>
#include "multifield.h"
#include "generator.h"
using namespace std;

void run_file(MultiField& mf, const string& filename) {
    ifstream fin(filename);
    string cmd;
    while (fin >> cmd) {
        if (cmd == "read") {
            int idx; fin >> idx;
            mf.read(idx);
        }
        else if (cmd == "write") {
            int idx, val; fin >> idx >> val;
            mf.write(idx, val);
        }
        else if (cmd == "string") {
            string s = mf.to_string();
            (void)s;
        }
    }
}

long long run_file_timed(MultiField& mf, const string& filename) {
    auto start = chrono::high_resolution_clock::now();
    run_file(mf, filename);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    generate_file("demo_a.txt", 10000);
    generate_file("demo_b.txt", 10000);
    generate_file("demo_c.txt", 10000);

    vector<string> files = { "demo_a.txt", "demo_b.txt", "demo_c.txt" };
    vector<vector<long long>> times(files.size(), vector<long long>(3, 0));

  
    for (size_t i = 0; i < files.size(); ++i) {
        MultiField mf(3);
        times[i][0] = run_file_timed(mf, files[i]);
    }

  
    {
        MultiField mf(3);
        thread t1([&] { times[0][1] = run_file_timed(mf, files[0]); });
        thread t2([&] { times[1][1] = run_file_timed(mf, files[1]); });
        t1.join(); t2.join();
    }

   
    {
        MultiField mf(3);
        thread th1([&] { times[0][2] = run_file_timed(mf, files[0]); });
        thread th2([&] { times[1][2] = run_file_timed(mf, files[1]); });
        thread th3([&] { times[2][2] = run_file_timed(mf, files[2]); });
        th1.join(); th2.join(); th3.join();
    }

    cout << left;
    cout << setw(15) << "File/Thread"
        << setw(15) << "1 thread"
        << setw(15) << "2 threads"
        << setw(15) << "3 threads" << '\n';
    cout << string(60, '-') << '\n';
    for (size_t i = 0; i < files.size(); ++i) {
        cout << setw(15) << files[i]
            << setw(15) << times[i][0]
            << setw(15) << times[i][1]
            << setw(15) << times[i][2] << '\n';
    }

    return 0;
}