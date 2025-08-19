#include "Order.h"
// using namespace std;

// Initializer List
Order :: Order(string orderId, char orderType, int orderQuantity,float orderLimitPrice, int orderSequence) 
        : orderId_(orderId),orderType_(orderType),orderQuantity_(orderQuantity),orderLimitPrice_(orderLimitPrice),orderSequence_(orderSequence) {};


// Getter 
string Order :: getOrderId() const
{
    return orderId_;
}

char Order :: getOrderType() const
{
    return orderType_;
}
int Order :: getOrderQuantity() const
{
    return orderQuantity_;
}
float Order :: getOrderLimitPrice() const
{
    return orderLimitPrice_;
}
int Order :: getOrderSequence() const
{
    return orderSequence_;
}

// Setter
void Order :: setOrderId(string orderId)
{
    this->orderId_ = orderId;
}

void Order :: setOrderType(char orderType)
{
    this->orderType_ = orderType;
}

void Order :: setOrderQuantity(int orderQuantity)
{
    this->orderQuantity_ = orderQuantity;
}

void Order :: setOrderLimitPrice(float orderLimitPrice)
{
    this->orderLimitPrice_ = orderLimitPrice;
}

void Order :: setOrderSequence(int orderSequence)
{
    this->orderSequence_ = orderSequence;
}

// functions to return if order is market order, buying order or selling order
bool Order :: isBuying() const
{
    return orderType_ == 'B';
}

bool Order :: isSelling() const
{
    return orderType_ == 'S';
}

bool Order :: isMarketOrder() const 
{
    return orderLimitPrice_ == -1.0f;
}

// Functor for sellOrder (Order with the lowest price gets the highest priority)
bool Order :: buyComparator :: operator()(const Order &a,const Order &b) const
{
    // if a is market order it has been arrived first so if it returns false so a should have higher priority
    if(a.isMarketOrder())
    {
        return false;
    }

    // // if b is market order it has been arrived lately so if it returns true so a should have higher priority
    if(b.isMarketOrder())
    {
        return true;
    } 
            
    // Order with higher price limit receives the higher priority
    // if true b should have higher priority than a because the b limit price is greater than a. In priority queues it work in inverted way
    if(a.getOrderLimitPrice() < b.getOrderLimitPrice())
    {
        return true; 
    } 

    // if the limit price is equal 
    if(a.getOrderLimitPrice() == b.getOrderLimitPrice())
    {
        // as a arrivies first it should have higher priority hence returned false
        if(a.getOrderSequence() < b.getOrderSequence())
        {
            return false;
        } 
        else
        {
            return true;
        }
    }
    else
    {
        return false;
    } 
}

// Functor for sellOrder (Order with the lowest price gets the highest priority)
bool Order :: sellComparator :: operator()(const Order &a,const Order &b) const
{
    // if a is market order it has been arrived first so if it returns false so a should have higher priority
    if(a.isMarketOrder())
    {
        return false;
    } 

    // if b is market order it has been arrived lately so if it returns true so a should have higher priority
    if(b.isMarketOrder())
    {
        return true;
    } 

    // Order with lower price limit receives the higher priority
    // if true b should have higher priority than a because the b limit price is smaller than a. In priority queues it work in inverted way
    if(a.getOrderLimitPrice() > b.getOrderLimitPrice())
    {
        return true;
    }  

    // if the limit price is equal 
    if(a.getOrderLimitPrice() == b.getOrderLimitPrice())
    {
        // as a arrivies first it should have higher priority hence returned false
        if(a.getOrderSequence() < b.getOrderSequence())
        {
            return false;
        }
        else
        {
            return true;
        } 
    }
    else
    {
        return false;
    } 
}

// Functor for sequence priority (Order which arrives first gets the highest priority)
bool Order :: sequenceComparator :: operator()(const Order &a,const Order &b) const
{
    if(a.getOrderSequence() < b.getOrderSequence())
    {
        return false;
    } 
    else
    {
        return true;
    } 
}


