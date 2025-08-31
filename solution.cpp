#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <memory>
#include <iomanip>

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

  double makeTransaction(int quantity, double price, bool isSelling) {
    double profit = 0;

    while (quantity > 0) {
        pair<int, double>* p;

        if (fifo && isSelling) {
            p = &buyQueue.front();
        } else if (!fifo && isSelling) {
            p = &buyStack.top();
        } else if (fifo && !isSelling) {
            p = &sellQueue.front();
        } else {
            p = &sellStack.top();
        }

        if (quantity >= p->first) {
            // sell all the shares at the price of p.second
            profit += p->first * (p->second - price);
            quantity -= p->first;

            if (fifo && isSelling) {
                buyQueue.pop();
            } else if (!fifo && isSelling) {
                buyStack.pop();
            } else if (fifo && !isSelling) {
                sellQueue.pop();
            } else {
                sellStack.pop();
            }

        } else {
            profit += quantity * (p->second - price);
            p->first -= quantity;
            quantity = 0;
        }
    }

    if (isSelling) {
        return -1 * profit;
    } else {
        return profit;
    }
  }

  bool isBuyAvailable() {
    if (fifo) {
      return !buyQueue.empty();
    } else {
      return !buyStack.empty();
    }
  }

  bool isSellAvailable() {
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

  ifstream file(filePath);

  // Check if the file opened successfully
  if (!file.is_open()) {
    cerr << "Error: Could not open file " << filePath << endl;
    return 1;
  }

  cout << "TIMESTAMP,SYMBOL,PNL" << endl;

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
        cout << timestamp << "," << symbol << "," << fixed << setprecision(2) << profit << endl;
    } 
  }

  file.close();

//   for (auto &entry : ordersMap) {
//     entry.second->print();
//   }
  return 0;
}