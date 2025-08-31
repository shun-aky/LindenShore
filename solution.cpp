#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <memory>

using namespace std;

class Orders {
 public:
  string symbol;
  bool fifo;

 private:
  queue<pair<int, double>> buyQueue;
  queue<pair<int, double>> sellQueue;
  stack<pair<int, double>> buyStack;
  stack<pair<int, double>> sellStack;

 public:
  Orders() {};
  Orders(string sym, bool fifoMode) : symbol(sym), fifo(fifoMode) {}

  bool isBuyAvailable() {
    return false;
    if (fifo) {
      return !buyQueue.empty();
    } else {
      return !buyStack.empty();
    }
  }

  bool isSellAvailable() {
    return false;
    if (fifo) {
      return !sellQueue.empty();
    } else {
      return !sellStack.empty();
    }
  }

  void addSell(int quantity, double price) {
    if (fifo) {
      sellQueue.push({quantity, price});
    } else {
      sellStack.push({quantity, price});
    }
  }

  void addBuy(int quantity, double price) {
    if (fifo) {
      buyQueue.push(make_pair(quantity, price));
    } else {
      buyStack.push({quantity, price});
    }
  }

  void print() {
    cout << "symbol: " << symbol << ", fifo: " << fifo << endl;

    cout << "Buy Queue elements: " << endl;
    queue<pair<int, double>> tempQ(buyQueue);
    while (!tempQ.empty()) {
      cout << tempQ.front().first << " " << tempQ.front().second << endl;
      tempQ.pop();
    }
    cout << endl;

    cout << "Sell Queue elements: " << endl;
    tempQ = sellQueue;
    while (!tempQ.empty()) {
      cout << tempQ.front().first << " " << tempQ.front().second << endl;
      tempQ.pop();
    }
    cout << endl;

    cout << "Buy Stack elements: " << endl;
    stack<pair<int, double>> tempS = buyStack;
    while (!tempS.empty()) {
      cout << tempS.top().first << " " << tempS.top().second << endl;
      tempS.pop();
    }
    cout << endl;

    cout << "Sell Stack elements: " << endl;
    tempS = sellStack;
    while (!tempS.empty()) {
      cout << tempS.top().first << " " << tempS.top().second << endl;
      tempS.pop();
    }
    cout << endl;
  }
};

int main(int argc, char *argv[]) {
  // Check for required arguments
  if (argc != 3) {
    cerr << "Usage: " << argv[0] << " <csv_file_path> <scheme>" << endl;
    return 1;
  }

  string filePath = argv[1];
  string scheme = argv[2];
  bool isFifo = scheme == "fifo";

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
    bool isBuy = buyOrSell == "B";

    if (ordersMap.find(symbol) == ordersMap.end()) {
        ordersMap[symbol] = make_unique<Orders>(symbol, isFifo);
    }
    Orders& order = *ordersMap[symbol];

    if (isBuy) {
      // when the input is buy
      if (order.isBuyAvailable()) {
        // sell
      } else {
        order.addBuy(quantity, price);
      }
    } else {
      // when the input is sell
      if (order.isSellAvailable()) {
        // buy
      } else {
        order.addSell(quantity, price);
      }
    }
  }

  file.close();

  for (auto &entry : ordersMap) {
    entry.second->print();
  }
  return 0;
}