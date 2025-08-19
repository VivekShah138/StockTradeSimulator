#include "StockMarket.h"

using namespace std;
int main(int argc, char *argv[])
{
    // argc is argument count it should be 2 only i.e. ./main Input1.txt
    if(argc != 2)
    {
        cout << "Usage : ./main input*.txt" << endl;
        return 1;
    }
    
    // initializing the inputfile with 1st argument provided by user
    ifstream inputfile(argv[1]);
    if(!inputfile)
    {
        cout << "unable to read the input file" << endl;
        return 1;
    }

    string inputFileName = argv[1];
    string inputFileNumber = "";
    
    // Get the file number from inputfile
    for(char c : inputFileName)
    {
        if(isdigit(c))
        {
            inputFileNumber += c;
        }
    }
    // Create a output file of same number
    string outputFileName = "output" + inputFileNumber + ".txt";

    ofstream outputfile(outputFileName);
    if (!outputfile)
    {
        cout << "Error: Unable to create the output file" << endl;
        return 1;
    }

    priority_queue<Order,vector<Order>,Order::buyComparator>buyOrder;
    priority_queue<Order,vector<Order>,Order::sellComparator>sellOrder;

    StockMarket :: processOrders(buyOrder,sellOrder,inputfile,outputfile);
    StockMarket :: unexecutedOrders(buyOrder,sellOrder,outputfile);
}