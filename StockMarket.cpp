#include "StockMarket.h"

// Starts processing the order buy reading it from input file
void StockMarket :: processOrders(priority_queue<Order, std::vector<Order>, Order::buyComparator> &buyOrder,priority_queue<Order, std::vector<Order>, Order::sellComparator> &sellOrder,std::ifstream &inputfile, std::ofstream &outputfile)
{
    string line;
    // getline is used to read the whole line as an input
    getline(inputfile,line);

    // string stream is initialized with "line"
    istringstream issFirstLine(line);

    float tradingPrice;

    // reading the first line from input file which is previous transaction price
    issFirstLine >> tradingPrice;

    int orderSequence = 1;
    while(getline(inputfile,line))
    {
        // returns a order object by reading the input from line
        Order order = parseOrder(line,orderSequence);
        
        // This Function executes the order
        matchOrder(order,sellOrder,buyOrder,tradingPrice,outputfile);

        // if the order has been executed and still left with some quantity unsold it is added to the priority queue
        if(order.isBuying() && order.getOrderQuantity() > 0)
        {
            buyOrder.push(order);
        }
        else if(order.isSelling() && order.getOrderQuantity() > 0)
        {
            sellOrder.push(order);
        }
        orderSequence++;
        
        // Displays the unexecuted Orders
        displayOrders(buyOrder,sellOrder,tradingPrice); 
        cout << endl;
        cout << "Press Enter To Continue..." << endl;
        cin.get();
        cout << endl;
    }
}

// converts the line from inputfile to Order class object
Order StockMarket :: parseOrder(string line,int sequence)
{
    // string stream initialized with value "line"
    istringstream iss(line);

    string orderId;
    char orderType;
    int orderQuantity;
    float orderLimitPrice;

    // reading the values from the inputfile
    iss >> orderId >> orderType >> orderQuantity ;

    // Market order if no limit price is provided so set to -1.0f which will be used to identity market order
    if (!(iss >> orderLimitPrice)) 
    {
        orderLimitPrice = -1.0f; 
    }

    Order order(orderId,orderType,orderQuantity,orderLimitPrice,sequence);
    return order;
}

// Matches the order writes the executed order details in the outputfile
void StockMarket :: matchOrder(Order &order,priority_queue<Order,vector<Order>,Order::sellComparator>&sellOrder,priority_queue<Order,vector<Order>,Order::buyComparator>&buyOrder,float &lastTransaction,ofstream &outputfile)
{
    if(order.isBuying() )
    {
        while(!sellOrder.empty() && order.getOrderQuantity() > 0)
        {
            // Top order of sellOrder priority_queue
            Order firstOrder = sellOrder.top();

            // Initializing the terms which are used in match order function
            int currentSellOrderQuantity = 0;
            int currentBuyOrderQuantity = 0;
            int quantityToBeDisplayed = 0;

            // If both are limit orders and selling price is greater than buying price , don't do anything
            if(order.getOrderLimitPrice() < firstOrder.getOrderLimitPrice() && !order.isMarketOrder() && !firstOrder.isMarketOrder())
            {
                break;
            }
            

            // A copy of buyOrder priority_queue is created so that we can push this lastest read order into it and display it in terminal 
            priority_queue<Order,vector<Order>,Order::buyComparator>buyOrder2 = buyOrder;
            buyOrder2.push(order);
            displayOrders(buyOrder2,sellOrder,lastTransaction);
            cout << endl;

            executeOrder(order,firstOrder,currentSellOrderQuantity,currentBuyOrderQuantity,quantityToBeDisplayed,lastTransaction);

            // Priniting the execution details into terminal also writing this details into output file
            cout << "order " << order.getOrderId() << " " << quantityToBeDisplayed << " shares purchased at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            cout << "order " << firstOrder.getOrderId() << " " << quantityToBeDisplayed << " shares sold at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            cout << endl;
            outputfile << "order " << order.getOrderId() << " " << quantityToBeDisplayed << " shares purchased at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            outputfile << "order " << firstOrder.getOrderId() << " " << quantityToBeDisplayed << " shares sold at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;

            // If the top order of sellOrder priority queue has left out quantity then we need to update it's quantity 
            // we can't just use .setQuantitycfunction to update the quanity in priority queue we need to pop it out first and then again push in if quantity > 0 else remove that order from queue
            sellOrder.pop();
            if(firstOrder.getOrderQuantity() > 0)
            {
                sellOrder.push(firstOrder);
            } 

        }
    }
    else if(order.isSelling())
    {
        while(!buyOrder.empty() && order.getOrderQuantity() > 0)
        {
            // Top order of buyOrder priority_queue
            Order firstOrder = buyOrder.top();

            // Initializing the terms which are used in match order function
            int currentSellOrderQuantity = 0;
            int currentBuyOrderQuantity = 0;
            int quantityToBeDisplayed = 0;

            // If both are limit orders and selling price is greater than buying price , don't do anything
            if(order.getOrderLimitPrice() > firstOrder.getOrderLimitPrice() && !order.isMarketOrder() && !firstOrder.isMarketOrder())
            {
                break;
            }

            // A copy of sellOrder priority_queue is created so that we can push this lastest read order into it and display it in terminal 
            priority_queue<Order,vector<Order>,Order::sellComparator>sellOrder2 = sellOrder;
            sellOrder2.push(order);
            displayOrders(buyOrder,sellOrder2,lastTransaction);
            cout << endl;

            executeOrder(firstOrder,order,currentSellOrderQuantity,currentBuyOrderQuantity,quantityToBeDisplayed,lastTransaction);

            // Priniting the execution details into terminal also writing this details into output file
            cout << "order " << firstOrder.getOrderId() << " " << quantityToBeDisplayed << " shares purchased at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            cout << "order " << order.getOrderId() << " " << quantityToBeDisplayed << " shares sold at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            cout << endl;
            outputfile << "order " << firstOrder.getOrderId() << " " << quantityToBeDisplayed << " shares purchased at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;
            outputfile << "order " << order.getOrderId() << " " << quantityToBeDisplayed << " shares sold at price " << std::fixed << std::setprecision(2) << lastTransaction << endl;

            // If the top order of buyOrder priority queue has left out quantity then we need to update it's quantity 
            // we can't just use .setQuantitycfunction to update the quanity in priority queue we need to pop it out first and then again push in if quantity > 0 else remove that order from queue
            buyOrder.pop();
            if(firstOrder.getOrderQuantity() > 0)
            {
                buyOrder.push(firstOrder);
            }

        }
    }
}

//Executes the order
void StockMarket :: executeOrder(Order &order, Order &firstOrder, int &currentSellOrderQuantity, int &currentBuyOrderQuantity, int &quantityToBeDisplayed, float &lastTransaction)
{
    // If both are Market Orders
    if(order.isMarketOrder() && firstOrder.isMarketOrder())
    {
        currentSellOrderQuantity = firstOrder.getOrderQuantity();
        currentBuyOrderQuantity = order.getOrderQuantity();

        // Quantity to be executed
        quantityToBeDisplayed = std::min(currentSellOrderQuantity,currentBuyOrderQuantity);

        // Changing the quantity after execution
        order.setOrderQuantity(currentBuyOrderQuantity-quantityToBeDisplayed);
        firstOrder.setOrderQuantity(currentSellOrderQuantity-quantityToBeDisplayed);
    }

    // If one of the order is market order
    else if(order.isMarketOrder() || firstOrder.isMarketOrder())
    {
        currentSellOrderQuantity = firstOrder.getOrderQuantity();
        currentBuyOrderQuantity = order.getOrderQuantity();

        // Quantity to be executed
        quantityToBeDisplayed = std::min(currentSellOrderQuantity,currentBuyOrderQuantity);

        // Changing the quantity after execution
        order.setOrderQuantity(currentBuyOrderQuantity-quantityToBeDisplayed);
        firstOrder.setOrderQuantity(currentSellOrderQuantity-quantityToBeDisplayed);

        // Setting the last Transaction price = limit price of order which is limit order
        if(order.isMarketOrder())
        {
            lastTransaction = firstOrder.getOrderLimitPrice();
        }
        else
        {
            lastTransaction = order.getOrderLimitPrice();
        }
    }

    // If both others are limit orders
    else if(order.getOrderLimitPrice() >= firstOrder.getOrderLimitPrice())
    {
        currentSellOrderQuantity = firstOrder.getOrderQuantity();
        currentBuyOrderQuantity = order.getOrderQuantity();

        // Quantity to be executed
        quantityToBeDisplayed = std::min(currentSellOrderQuantity,currentBuyOrderQuantity);

        // Changing the quantity after execution
        order.setOrderQuantity(currentBuyOrderQuantity-quantityToBeDisplayed);
        firstOrder.setOrderQuantity(currentSellOrderQuantity-quantityToBeDisplayed);

        // If both are limit orders, last transaction price depends upon the order which arrives first
        if(order.getOrderSequence() < firstOrder.getOrderSequence())
        {
            lastTransaction = order.getOrderLimitPrice();
        }
        else
        {
            lastTransaction = firstOrder.getOrderLimitPrice();
        }         
    }
}

// Displays the single order in the terminal (Helper function for displayOrders)
void StockMarket :: displaySingleOrder(Order &order)
{
    cout << std::left << std::setw(15) << order.getOrderId(); // left defines the orientation and setw is for the width
    if(order.isMarketOrder())
    {
        cout << std::left << std::setw(15) << "M" << std::setw(20) << order.getOrderQuantity();
    }
    else
    {
        cout << std::left << std::setw(15)<< std::fixed << std::setprecision(2) << order.getOrderLimitPrice() << std::setw(20) << order.getOrderQuantity();
    }
}


// Prints the order details in terminal in specific format
void StockMarket :: displayOrders(priority_queue<Order,vector<Order>,Order::buyComparator>buyOrderToBeDisplayed,priority_queue<Order,vector<Order>,Order::sellComparator>sellOrderToBeDisplayed,float tradingPrice)
{
    // Display the latest trading price with 2 decimals
    cout << "Last Trading Price: " << std::fixed << std::setprecision(2) << tradingPrice << endl;
    cout << std::left << std::setw(50) << "Buy" << std::setw(50) << "| Sell" << endl;
    cout << "=======================================================================================" << endl;
    while(!buyOrderToBeDisplayed.empty() && !sellOrderToBeDisplayed.empty())
    {
        
        Order buyOrder = buyOrderToBeDisplayed.top();
        displaySingleOrder(buyOrder);
        buyOrderToBeDisplayed.pop();
        cout << "| "  ;
        Order sellOrder = sellOrderToBeDisplayed.top();
        displaySingleOrder(sellOrder);
        sellOrderToBeDisplayed.pop();
        cout << endl;
    }

    // If any one of them is empty
    while(!buyOrderToBeDisplayed.empty() || !sellOrderToBeDisplayed.empty())
    {
        // if buyOrder queue is empty display the empty string to show the blank gap and them display sellOrder queue
        if(buyOrderToBeDisplayed.empty())
        {
            cout << string(50,' ') << "| "  ;
            Order sellOrder = sellOrderToBeDisplayed.top();
            displaySingleOrder(sellOrder);
            sellOrderToBeDisplayed.pop();
            cout << endl;
        }
        
        // if sellOrder queue is empty display buyOrder queue and then display the empty string
        else if(sellOrderToBeDisplayed.empty())
        {
            Order buyOrder = buyOrderToBeDisplayed.top();
            displaySingleOrder(buyOrder);
            buyOrderToBeDisplayed.pop();
            cout << "| " << string(50, ' ') << endl;
        }
    }
}

// writes the unexecuted order details in the outputfile
void StockMarket :: unexecutedOrders(priority_queue<Order,vector<Order>,Order::buyComparator>&buyOrder,priority_queue<Order,vector<Order>,Order::sellComparator>&sellOrder,ofstream &outputfile)
{
    // queue declared with sequence comparator
    priority_queue<Order,vector<Order>,Order::sequenceComparator>exeOrder;

    // copying the unexecuted buy orders
    while(!buyOrder.empty())
    {
        Order order = buyOrder.top();
        exeOrder.push(order);
        buyOrder.pop() ;
    }

    // copying the unexecuted sell orders
    while(!sellOrder.empty())
    {
        Order order = sellOrder.top();
        exeOrder.push(order);
        sellOrder.pop() ;
    }

    // Writing the unexecuted orders in the output file
    while(!exeOrder.empty())
    {
        outputfile << "order " << exeOrder.top().getOrderId() << " " << exeOrder.top().getOrderQuantity() << " shares unexecuted" << endl;
        exeOrder.pop() ;
    }
}