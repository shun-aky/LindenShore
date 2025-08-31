#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>

using namespace std;

int main(int argc, char *argv[]) {

    // Check for required arguments
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <csv_file_path> <scheme>" << endl;
        return 1;
    }

    string filePath = argv[1];
    string scheme = argv[2];

    cout << "Reading CSV file: " << filePath << endl;
    cout << "Scheme: " << scheme << endl << endl;

    ifstream file(filePath);

    // Check if the file opened successfully
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filePath << endl;
        return 1;
    }

    // unordered_map
    // symbol -> queue/stack of buy/sell <price, quantity>

    string line; 
    while (getline(file, line)) {
        stringstream ss(line);
        vector<string> row;
        string v;

        // Split line by commas
        while (getline(ss, v, ',')) {
            row.push_back(v);
        }

        for (size_t i = 0; i < row.size(); ++i) {
            cout << row[i];
            if (i < row.size() - 1) cout << " | ";
        }
        cout << endl;
    }

    file.close();
    return 0;

}