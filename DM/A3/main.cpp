#include<bits/stdc++.h>
using namespace std;


using Row = map<string, string>;

vector<Row> parseCSV(const string& filename, vector<string>& header) {
    vector<Row> data;
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return data;
    }

    if (getline(file, line)) {
        stringstream ss(line);
        string cell;
        while (getline(ss, cell, ',')) {
            cell.erase(0, cell.find_first_not_of(" \t\n\r"));
            cell.erase(cell.find_last_not_of(" \t\n\r") + 1);
            header.push_back(cell);
        }
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        Row row;
        int columnIndex = 0;
        while (getline(ss, cell, ',')) {
            cell.erase(0, cell.find_first_not_of(" \t\n\r"));
            cell.erase(cell.find_last_not_of(" \t\n\r") + 1);
            if (columnIndex < header.size()) {
                row[header[columnIndex]] = cell;
            }
            columnIndex++;
        }
        data.push_back(row);
    }

    file.close();
    return data;
}

void displayData(const vector<Row>& data, const vector<string>& displayHeader) {
    if (data.empty()) {
        cout << "No data to display." << endl;
        return;
    }

    map<string, int> columnWidths;
    for (const auto& col : displayHeader) {
        columnWidths[col] = col.length();
    }

    for (const auto& row : data) {
        for (const auto& col : displayHeader) {
            if (row.count(col)) {
                if (row.at(col).length() > columnWidths[col]) {
                    columnWidths[col] = row.at(col).length();
                }
            }
        }
    }

    int totalWidth = 0;
    for (const auto& col : displayHeader) {
        cout << left << setw(columnWidths[col] + 4) << col;
        totalWidth += columnWidths[col] + 4;
    }
    cout << endl;
    cout << string(totalWidth, '-') << endl;

    for (const auto& row : data) {
        for (const auto& col : displayHeader) {
            if (row.count(col)) {
                cout << left << setw(columnWidths[col] + 4) << row.at(col);
            } else {
                cout << left << setw(columnWidths[col] + 4) << "N/A";
            }
        }
        cout << endl;
    }
}

void rollup(const vector<Row>& data, const vector<string>& header) {
    string aggColumn, measureColumn;
    vector<string> groupByColumns;

    cout << "Available columns: ";
    for(const auto& h : header) cout << h << ", ";
    cout << endl;

    cout << "Enter column to aggregate: ";
    cin >> measureColumn;

    cout << "Enter columns to group by (space-separated): ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    string line;
    getline(cin, line);
    stringstream ss(line);
    string col;
    while(ss >> col) {
        groupByColumns.push_back(col);
    }

    map<string, double> aggregatedResults;
    map<string, Row> representativeRows;

    for (const auto& row : data) {
        string key = "";
        bool validRow = true;
        for (const auto& groupByCol : groupByColumns) {
            if(row.count(groupByCol)) {
                key += row.at(groupByCol) + "|";
            } else {
                validRow = false;
                break;
            }
        }

        if (validRow && row.count(measureColumn)) {
            try {
                aggregatedResults[key] += stod(row.at(measureColumn));
                if (representativeRows.find(key) == representativeRows.end()) {
                    Row repRow;
                    for(const auto& groupByCol : groupByColumns) {
                        repRow[groupByCol] = row.at(groupByCol);
                    }
                    representativeRows[key] = repRow;
                }
            } catch (const invalid_argument& ia) {
            }
        }
    }
    
    vector<Row> resultData;
    for(auto const& [key, val] : aggregatedResults) {
        Row resRow = representativeRows[key];
        resRow[measureColumn + "(SUM)"] = to_string(val);
        resultData.push_back(resRow);
    }

    vector<string> displayHeader = groupByColumns;
    displayHeader.push_back(measureColumn + "(SUM)");
    
    cout << "\n--- Rolled-Up Data ---" << endl;
    displayData(resultData, displayHeader);
}

void drillDown(const vector<Row>& data, const vector<string>& header) {
    
    string sliceColumn, sliceValue;
    cout << "Available columns: ";
    for(const auto& h : header) cout << h << ", ";
    cout << endl;
    
    cout << "Enter column to slice by: ";
    cin >> sliceColumn;
    cout << "Enter value for " << sliceColumn << " :";
    cin >> sliceValue;

    vector<Row> resultData;
    for (const auto& row : data) {
        if (row.count(sliceColumn) && row.at(sliceColumn) == sliceValue) {
            resultData.push_back(row);
        }
    }

    cout << "\n--- Drilled-Down (Sliced) Data ---" << endl;
    displayData(resultData, header);
}

void sliceData(const vector<Row>& data, const vector<string>& header) {
    string sliceColumn, sliceValue;
    cout << "Available columns: ";
    for(const auto& h : header) cout << h << ", ";
    cout << endl;

    cout << "Enter column to slice by : ";
    cin >> sliceColumn;
    cout << "Enter value for " << sliceColumn << " : ";
    cin >> sliceValue;

    vector<Row> resultData;
    for (const auto& row : data) {
        if (row.count(sliceColumn) && row.at(sliceColumn) == sliceValue) {
            resultData.push_back(row);
        }
    }

    cout << "\n--- Sliced Data ---" << endl;
    displayData(resultData, header);
}

void dice(const vector<Row>& data, const vector<string>& header) {
    map<string, string> conditions;
    string column, value, more;

    cout << "Available columns: ";
    for(const auto& h : header) cout << h << ", ";
    cout << endl;

    do {
        cout << "Enter column to filter by: ";
        cin >> column;
        cout << "Enter value for " << column << ": ";
        cin >> value;
        conditions[column] = value;
        cout << "Add another condition? (y/n): ";
        cin >> more;
    } while (more == "y" || more == "Y");

    vector<Row> resultData;
    for (const auto& row : data) {
        bool match = true;
        for (const auto& cond : conditions) {
            if (!row.count(cond.first) || row.at(cond.first) != cond.second) {
                match = false;
                break;
            }
        }
        if (match) {
            resultData.push_back(row);
        }
    }

    cout << "\n--- Diced Data ---" << endl;
    displayData(resultData, header);
}

int main() {
    string filename;
    cout << "Enter the path to your CSV file: ";
    cin >> filename;

    vector<string> header;
    vector<Row> data = parseCSV(filename, header);

    if (data.empty()) {
        return 1;
    }

    int choice;
    while (true) {
        cout << "\n--- OLAP Operations Menu ---" << endl;
        cout << "1. Rollup" << endl;
        cout << "2. Drill Down" << endl;
        cout << "3. Slice" << endl;
        cout << "4. Dice" << endl;
        cout << "5. Display Full Data" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                rollup(data, header);
                break;
            case 2:
                drillDown(data, header);
                break;
            case 3:
                sliceData(data, header);
                break;
            case 4:
                dice(data, header);
                break;
            case 5:
                cout << "\n--- Full Data ---" << endl;
                displayData(data, header);
                break;
            case 6:
                cout << "Exiting program." << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}

