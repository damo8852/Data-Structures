#include "fundamentals.hpp"

void insertStockInfo(stockInfo stocks[], string company_name, double stock_prices_arr[], int index) {
    double sum = 0;
    for(int i = 0; i < 5; ++i)
    {
        sum+=stock_prices_arr[i];
        stocks[index].stock_prices_arr[i] = stock_prices_arr[i];
    }
    sum = sum/5.0;
    stocks[index].company_name = company_name;
    stocks[index].average = sum;
    return;
}

void displaySortedStocks(stockInfo stock, ofstream& file){
    for(int j = 0; j < 4; j++)
    {
        for(int i = 0; i < 4; i++)
        {
            if(stock.stock_prices_arr[i + 1] < stock.stock_prices_arr[i])
            {
                double temp = stock.stock_prices_arr[i + 1];
                stock.stock_prices_arr[i + 1] = stock.stock_prices_arr[i];
                stock.stock_prices_arr[i] = temp;
            }
        }
    }

    file << stock.company_name << "," << stock.average << ",";
    cout << stock.company_name << "," << stock.average << ",";
    for(int i = 0; i < 5; i++)
    {
        if(i != 4)
        {
            file << stock.stock_prices_arr[i] << ",";
            cout << stock.stock_prices_arr[i] << ",";
        }
        else
        {
            file << stock.stock_prices_arr[i] << endl;
            cout << stock.stock_prices_arr[i] << endl;
        }
    }    
    return;
}