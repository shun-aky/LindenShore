#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <memory>
#include <iomanip>
#include "Orders.h"

using namespace std;

int main(int argc, char *argv[]) {
  // Check for required arguments
  if (argc != 3) {
    cerr << "Usage: " << argv[0] << " <csv_file_path> <scheme(fifo/lifo)>" << endl;
    return 1;
  }

  string filePath = argv[1];
  string scheme = argv[2];
  bool isFifo = scheme == "fifo";

  ifstream file(filePath);

  // Check if the file opened successfully
  if (!file.is_open()) {
    cerr << "Error: Could not open file " << filePath << endl;
    return 1;
  }

  cout << "TIMESTAMP,SYMBOL,PNL" << endl;

  // unordered_map
  // symbol -> Orders class
  unordered_map<string, unique_ptr<Orders>> ordersMap;

  string line;
  while (getline(file, line)) {
    stringstream ss(line);
    string timestamp, symbol, buyOrSell, priceStr, qtyStr;

    getline(ss, timestamp, ',');
    getline(ss, symbol, ',');
    getline(ss, buyOrSell, ',');
    getline(ss, priceStr, ',');
    getline(ss, qtyStr);

    // skip the first line
    if (timestamp[0] == 'T') continue;

    double price = stod(priceStr);
    int quantity = stoi(qtyStr);
    bool isInputBuy = buyOrSell == "B";

    if (ordersMap.find(symbol) == ordersMap.end()) {
        ordersMap[symbol] = make_unique<Orders>(symbol, isFifo);
    }
    Orders& order = *ordersMap[symbol];

    double profit = 0;
    if (isInputBuy) {
      // trying to buy it
      if (order.isSellAvailable()) {
        // if there is any share that's sold ahead of time, make a transaction for that
        profit = order.makeTransaction(quantity, price, false);
      } else {
        order.addBuy(quantity, price);
      }
    } else {
      // when the input is sell
      if (order.isBuyAvailable()) {
        profit = order.makeTransaction(quantity, price, true);
      } else {
        order.addSell(quantity, price);
      }
    }


    if (profit != 0) {
        // if we make a profit (or loss), print out
        cout << timestamp << "," << symbol << "," << fixed << setprecision(2) << profit << endl;
    } 
  }

  file.close();

  return 0;
}