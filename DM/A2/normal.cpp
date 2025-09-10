#include <bits/stdc++.h>
using namespace std;

vector<vector<string>> readCSV(string filename) {
    vector<vector<string>> data;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string value;
        vector<string> row;

        while (getline(ss, value, ',')) {
            row.push_back(value);
        }

        data.push_back(row);
    }

    return data;
}

void writeCSV(string filename, vector<vector<string>> data) {
    ofstream file(filename);

    for (size_t r = 0; r < data.size(); r++) {
        vector<string> row = data[r];

        for (size_t c = 0; c < row.size(); c++) {
            file << row[c];
            if (c < row.size() - 1) {
                file << ",";
            }
        }
        file << "\n";
    }
}

bool isNumericColumn(vector<vector<string>> &data, size_t col) {
    for (size_t i = 1; i < data.size(); i++) {
        try {
            stod(data[i][col]);
        }
        catch (...) {
            return false;
        }
    }
    return true;
}

vector<vector<string>> minMaxNorm(vector<vector<string>> data) {
    if (data.empty()) {
        return data;
    }

    double newMin, newMax;
    cout << "Enter new minimum value: ";
    cin >> newMin;
    cout << "Enter new maximum value: ";
    cin >> newMax;

    size_t cols = data[0].size();
    for (size_t j = 0; j < cols; j++) {
        if (!isNumericColumn(data, j)) {
            continue;
        }

        double minVal = stod(data[1][j]);
        double maxVal = stod(data[1][j]);

        for (size_t i = 1; i < data.size(); i++) {
            double val = stod(data[i][j]);
            if (val < minVal) {
                minVal = val;
            }
            if (val > maxVal) {
                maxVal = val;
            }
        }

        if (maxVal == minVal) {
            continue;
        }

        for (size_t i = 1; i < data.size(); i++) {
            double val = stod(data[i][j]);
            double normalized = ((val - minVal) / (maxVal - minVal)) * (newMax - newMin) + newMin;
            data[i][j] = to_string(normalized);
        }
    }
    return data;
}



vector<vector<string>> zScoreNorm(vector<vector<string>> data) {
    if (data.empty()) {
        return data;
    }

    size_t cols = data[0].size();
    for (size_t j = 0; j < cols; j++) {
        if (!isNumericColumn(data, j)) {
            continue;
        }

        double sum = 0;
        for (size_t i = 1; i < data.size(); i++) {
            sum += stod(data[i][j]);
        }
        double mean = sum / (data.size() - 1);

        double sqSum = 0;
        for (size_t i = 1; i < data.size(); i++) {
            double diff = stod(data[i][j]) - mean;
            sqSum += diff * diff;
        }
        double stdDev = sqrt(sqSum / (data.size() - 1));

        if (stdDev == 0) {
            continue;
        }

        for (size_t i = 1; i < data.size(); i++) {
            double val = stod(data[i][j]);
            double normalized = (val - mean) / stdDev;
            data[i][j] = to_string(normalized);
        }
    }

    return data;
}

vector<vector<string>> decimalScalingNorm(vector<vector<string>> data) {
    if (data.empty()) {
        return data;
    }

    size_t cols = data[0].size();
    for (size_t j = 0; j < cols; j++) {
        if (!isNumericColumn(data, j)) {
            continue;
        }

        double maxVal = 0;
        for (size_t i = 1; i < data.size(); i++) {
            double val = abs(stod(data[i][j]));
            if (val > maxVal) {
                maxVal = val;
            }
        }

        int jVal = 0;
        while (maxVal >= 1) {
            maxVal = maxVal / 10.0;
            jVal++;
        }

        if (jVal == 0) {
            continue;
        }

        for (size_t i = 1; i < data.size(); i++) {
            double val = stod(data[i][j]);
            double normalized = val / pow(10, jVal);
            data[i][j] = to_string(normalized);
        }
    }

    return data;
}

int main() {
    string inputFile;
    cout << "Enter CSV input file: ";
    cin >> inputFile;

    vector<vector<string>> data = readCSV(inputFile);

    if (data.empty()) {
        cout << "File empty or not found.\n";
        return 1;
    }

    cout << "1. Min-Max Normalization\n";
    cout << "2. Z-Score Normalization\n";
    cout << "3. Decimal Scaling Normalization\n";
    cout << "Choose: ";

    int choice;
    cin >> choice;

    vector<vector<string>> result;
    if (choice == 1) {
        result = minMaxNorm(data);
    }
    else if (choice == 2) {
        result = zScoreNorm(data);
    }
    else if (choice == 3) {
        result = decimalScalingNorm(data);
    }
    else {
        result = data;
    }

    string outputFile;
    cout << "Enter output CSV file: ";
    cin >> outputFile;

    writeCSV(outputFile, result);

    return 0;
}

