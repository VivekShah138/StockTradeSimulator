#ifndef ORDER_H
#define ORDER_H

#include <string>
// #include <queue>

using std::string;
// using std::priority_queue;

class Order {
private:
    string orderId_;    // string to store OrderId
    char orderType_;    // char to store Order Type i.e. buying or selling order 
    int orderQuantity_;     // size of order i.e. Order Quantity
    float orderLimitPrice_;     // price of order for execution
    int orderSequence_;     // Sequence number to track which order is arriving first

public:
    // Constructor
    Order(string orderId, char orderType, int orderQuantity, 
          float orderLimitPrice, int orderSequence);

    // Getters
    string getOrderId() const;
    char getOrderType() const;
    int getOrderQuantity() const;
    float getOrderLimitPrice() const;
    int getOrderSequence() const;

    // Setters
    void setOrderId(string orderId);
    void setOrderType(char orderType);
    void setOrderQuantity(int orderQuantity);
    void setOrderLimitPrice(float orderLimitPrice);
    void setOrderSequence(int orderSequence);

    // Order type checks
    bool isBuying() const;
    bool isSelling() const;
    bool isMarketOrder() const;

    // Functors for priority queues
    // In this Priority queue high price gets the highest priority 
    struct buyComparator {
        bool operator()(const Order &a, const Order &b) const;
    };

    // In this Priority queue low price gets the highest priority 
    struct sellComparator {
        bool operator()(const Order &a, const Order &b) const;
    };

    // In this Priority queue order which arrives first gets the highest priority
    struct sequenceComparator {
        bool operator()(const Order &a, const Order &b) const;
    };
};

#endif