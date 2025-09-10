
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

int main() {
    string filename;
    cout << "Enter CSV filename: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Error: could not open file\n";
        return 1;
    }

    string line;
    vector<string> headers;
    vector<string> items;
    vector<vector<int>> data;
    long long grandTotal = 0;

    if (getline(fin, line)) {
        stringstream ss(line);
        string cell;
        getline(ss, cell, ',');
        while (getline(ss, cell, ',')) {
            if (!cell.empty() && cell.back() == '\r') cell.pop_back();
            headers.push_back(cell);
        }
    } else {
        cout << "File empty\n";
        return 1;
    }

    int numCols = headers.size();
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cell;
        getline(ss, cell, ',');
        items.push_back(cell);
        vector<int> row;
        int rowTotal = 0;
        for (int i = 0; i < numCols; i++) {
            if (getline(ss, cell, ',')) {
                int val = 0;
                try { val = stoi(cell); } catch (...) { val = 0; }
                row.push_back(val);
                rowTotal += val;
            } else {
                row.push_back(0);
            }
        }
        data.push_back(row);
        grandTotal += rowTotal;
    }
    fin.close();

    int numRows = data.size();
    vector<vector<double>> tWeight(numRows, vector<double>(numCols, 0.0));
    for (int j = 0; j < numCols; j++) {
        long long colTotal = 0;
        for (int i = 0; i < numRows; i++) colTotal += data[i][j];
        if (colTotal != 0) {
            for (int i = 0; i < numRows; i++) {
                tWeight[i][j] = (100.0 * data[i][j]) / colTotal;
            }
        }
    }

    vector<vector<double>> dWeight(numRows, vector<double>(numCols, 0.0));
    if (grandTotal != 0) {
        for (int i = 0; i < numRows; i++) {
            for (int j = 0; j < numCols; j++) {
                dWeight[i][j] = (100.0 * data[i][j]) / grandTotal;
            }
        }
    }

    ofstream fout1("tweights.csv");
    fout1 << "Item";
    for (auto &h : headers) fout1 << "," << h;
    fout1 << "\n";
    for (int i = 0; i < numRows; i++) {
        fout1 << items[i];
        for (int j = 0; j < numCols; j++) fout1 << "," << tWeight[i][j];
        fout1 << "\n";
    }
    fout1.close();

    ofstream fout2("dweights.csv");
    fout2 << "Item";
    for (auto &h : headers) fout2 << "," << h;
    fout2 << "\n";
    for (int i = 0; i < numRows; i++) {
        fout2 << items[i];
        for (int j = 0; j < numCols; j++) fout2 << "," << dWeight[i][j];
        fout2 << "\n";
    }
    fout2.close();

    cout << "T-weights written to tweights.csv\n";
    cout << "D-weights written to dweights.csv\n";
}

