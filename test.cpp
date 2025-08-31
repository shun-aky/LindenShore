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
}