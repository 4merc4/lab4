#pragma once
#include <fstream>
#include <random>
#include <string>
#include <vector>
using namespace std;

void generate_file(const string& filename, int lines) {
    ofstream fout(filename);
    mt19937 rng(random_device{}());
    uniform_real_distribution<double> dist(0.0, 1.0);
    uniform_int_distribution<int> val_dist(1, 10);

    vector<double> probs = { 0.15, 0.01, 0.50, 0.03, 0.05, 0.01, 0.25 };

    vector<double> thresholds(probs.size(), 0.0);
    thresholds[0] = probs[0];
    for (size_t i = 1; i < probs.size(); ++i)
        thresholds[i] = thresholds[i - 1] + probs[i];

    for (int i = 0; i < lines; ++i) {
        double r = dist(rng);
        if (r < thresholds[0]) fout << "read 0\n";
        else if (r < thresholds[1]) fout << "write 0 " << val_dist(rng) << "\n";
        else if (r < thresholds[2]) fout << "read 1\n";
        else if (r < thresholds[3]) fout << "write 1 " << val_dist(rng) << "\n";
        else if (r < thresholds[4]) fout << "read 2\n";
        else if (r < thresholds[5]) fout << "write 2 " << val_dist(rng) << "\n";
        else fout << "string\n";
    }
}