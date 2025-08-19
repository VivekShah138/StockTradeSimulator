#ifndef STOCKMARKET_H
#define STOCKMARKET_H

#include "Order.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <queue>


using std::ifstream;
using std::ofstream;
using std::priority_queue;
using std::vector;
using std::istringstream;
using std::cout;
using std::cin;
using std::endl;

class StockMarket{

    private:
    // Matches the order writes the executed order details in the outputfile
    static void matchOrder(Order &order,priority_queue<Order,vector<Order>, Order::sellComparator> &sellOrder,priority_queue<Order,vector<Order>, Order::buyComparator> &buyOrder,float &lastTransaction, ofstream &outputfile);
    
    // converts the line from inputfile to Order class object
    static Order parseOrder(string line, int sequence) ;

    //Executes the order
    static void executeOrder(Order &order, Order &firstOrder, int &currentSellOrderQuantity, int &currentBuyOrderQuantity, int &quantityToBeDisplayed, float &lastTransaction);

    // Displays the single order in the terminal (Helper function for displayOrders)
    static void displaySingleOrder(Order &order);

    public:
    // Starts processing the order buy reading it from input file
    static void processOrders(priority_queue<Order, vector<Order>, Order::buyComparator> &buyOrder,priority_queue<Order, vector<Order>, Order::sellComparator> &sellOrder,ifstream &inputfile, ofstream &outputfile);

    // Prints the order details in terminal in specific format
    static void displayOrders(priority_queue<Order,vector<Order>,Order::buyComparator>buyOrderToBeDisplayed,priority_queue<Order,vector<Order>,Order::sellComparator>sellOrderToBeDisplayed,float tradingPrice);

    // writes the unexecuted order details in the outputfile
    static void unexecutedOrders(std::priority_queue<Order, std::vector<Order>, Order::buyComparator> &buyOrder,std::priority_queue<Order, std::vector<Order>, Order::sellComparator> &sellOrder, ofstream &outputfile);



};

#endif
