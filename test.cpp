#include <gtest/gtest.h>
#include "Orders.h"

TEST(OrdersTest, AddSellFunctions) {
    Orders o = Orders("fifo", true);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addSell(11.00, 10);
    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), true);

    o.addSell(11.00, 20);
    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), true);
}

TEST(OrdersTest, AddBuyFunctions) {
    Orders o = Orders("fifo", false);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addBuy(11.00, 10);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addBuy(2.00, 20);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addBuy(2.00, 80);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);
}

TEST(OrdersTest, BasicMakeTransactionFunctions) {
    Orders o = Orders("fifo", false);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addBuy(11.00, 10);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);

    EXPECT_EQ(o.makeTransaction(0, 10, true), 110.00);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addSell(10.00, 10);
    o.addSell(5.00, 10);
    EXPECT_EQ(o.makeTransaction(0, 20, false), 150.00);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);  
}

TEST(OrdersTest, ComplicatedMakeTransactionFunctions) {
    Orders o = Orders("fifo", false);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), false);

    o.addBuy(11.00, 10);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);

    EXPECT_EQ(o.makeTransaction(0, 5, true), 55.00);
    EXPECT_EQ(o.isBuyAvailable(), true);
    EXPECT_EQ(o.isSellAvailable(), false);

    EXPECT_EQ(o.makeTransaction(0, 10, true), 55.00);

    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), true);

    o.addSell(10.00, 10);
    EXPECT_EQ(o.isBuyAvailable(), false);
    EXPECT_EQ(o.isSellAvailable(), true);

    EXPECT_EQ(o.makeTransaction(0, 15, false), -155.00);
 
}