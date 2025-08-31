#include "Orders.h"

Orders::Orders(string sym, bool fifoMode) : symbol(sym), fifo(fifoMode) {}

double Orders::makeTransaction(int quantity, double price, bool isSelling) {
    double profit = 0;

    while (quantity > 0) {
        pair<int, double>* p;

        if (fifo && isSelling) {
            if (buyQueue.empty()) {
                // if no more available shares, put it into the 
                sellQueue.push({quantity, price});
                break;
            }
            p = &buyQueue.front();
        } else if (!fifo && isSelling) {
            if (buyStack.empty()) {
                sellStack.push({quantity, price});
                break;
            }
            p = &buyStack.top();
        } else if (fifo && !isSelling) {
            if (sellQueue.empty()) {
                buyQueue.push({quantity, price});
                break;
            }
            p = &sellQueue.front();
        } else {
            if (sellStack.empty()) {
                buyStack.push({quantity, price});
                break;
            }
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
        // we need to multiply -1 since  when isSelling is true,
        // we calculate the buy price - the sell price at the line 62
        return -1 * profit;
    } else {
        return profit;
    }
}

bool Orders::isBuyAvailable() {
    if (fifo) {
        return !buyQueue.empty();
    } else {
        return !buyStack.empty();
}
}

bool Orders::isSellAvailable() {
    if (fifo) {
        return !sellQueue.empty();
    } else {
        return !sellStack.empty();
    }
}

void Orders::addSell(int quantity, double price) {
    if (fifo) {
        sellQueue.push({quantity, price});
    } else {
        sellStack.push({quantity, price});
}
}

void Orders::addBuy(int quantity, double price) {
    if (fifo) {
        buyQueue.push({quantity, price});
    } else {
        buyStack.push({quantity, price});
    }
}

// helper function to print out the content of the object
void Orders::print() {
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
