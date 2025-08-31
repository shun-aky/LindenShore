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
  Orders(string sym, bool fifoMode);

  double makeTransaction(int quantity, double price, bool isSelling);

  bool isBuyAvailable();

  bool isSellAvailable();

  void addSell(int quantity, double price);

  void addBuy(int quantity, double price);

  // helper function to print out the content of the object
  void print();
};
