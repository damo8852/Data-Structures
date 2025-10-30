#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include "../code_1/browserHistory.hpp"

using namespace std;

void displayMenu();

int main(int argc, char* argv[]) {

    // DO NOT MODIFY THIS.
    
    if(argc>1) 
    {
        freopen(argv[1],"r",stdin);
    }
    // DO NOT MODIFY ABOVE.
    BrowserHistory ll = BrowserHistory();
    WebPage *temp = nullptr;
    WebPage *temp2 = nullptr;
    WebPage *newPage = new WebPage;

    string url_input;
    string prev_input;
    string owner_input;
    int id_input = 0;

    int input = 0;
    while(input != 6)
    {
        displayMenu();
        cin.clear();
        cin >> input;

        switch (input)
        {
        case 1:
            ll.buildBrowserHistory();
            ll.displayHistory();
            break;
        case 2:
            ll.displayHistory();
            break;
        case 3:
            cout << "Enter the new web page's url:" << endl;
            cin >> url_input;
            cout << "Enter the new web page's id:" << endl;
            cin >> id_input;
            temp2 = new WebPage;
            newPage = ll.searchPageByID(id_input);
            while(newPage != nullptr)
            {
                cout << "This ID already exists. Try again.\n";
                cout << "Enter the new web page's id:" << endl;
                cin.ignore();
                cin.clear();
                cin >> id_input;
                newPage = ll.searchPageByID(id_input);
            }
            cout << "Enter the previous page's url (or First):" << endl;
            cin >> prev_input;
            temp = ll.searchPageByURL(prev_input);
            while(temp == nullptr && prev_input != "First")
            {
                cout << "INVALID(previous page url)... Please enter a VALID previous page url!" << endl;
                cout << "Enter the previous page's url (or First):" << endl;
                cin >> prev_input;
                temp = ll.searchPageByURL(prev_input);
            }
            temp2->id = id_input;
            temp2->owner = "";
            temp2->url = url_input;
            temp2->views = 0;
            ll.addWebPage(temp, temp2);
            ll.updateViews(temp2->url);
            break;
        case 4:
            cout << "Enter url of the web page to add the owner:" << endl;
            cin >> url_input;
            temp = ll.searchPageByURL(url_input);
            while(temp == nullptr){
                cout << "Page not found. Try again." << endl;
                cout << "Enter url of the web page to add the owner:" << endl;
                cin >> url_input;
                temp = ll.searchPageByURL(url_input);
            }
            cout << "Enter the owner:";
            cin.ignore();
            cin.clear();
            getline(cin, owner_input);
            ll.addOwner(url_input, owner_input);
            break;
        case 5:
            cout << "Enter url of the web page to check the view count: " << endl;
            cin >> url_input;
            temp = ll.searchPageByURL(url_input);
            while(temp == nullptr){
                cout << "Page not found. Try again." << endl;
                cout << "Enter url of the web page to check the view count: " << endl;
                cin >> url_input;
                temp = ll.searchPageByURL(url_input);
            }
            cout << "View count for URL - " << url_input << " is " << temp->views << endl;
            break;
        default:
            // cout << "Invalid option. Please re-enter.\n";
            // cin.clear();
            // cin.ignore(INT32_MAX, '\n');
            break;
        }
    }
    cout << "Quitting...Goodbye!\n";
    return 0;
}




/************************************************
           Definitions for main_1.cpp
************************************************/
void displayMenu()
{
    // COMPLETE: You DO NOT need to edit this
    cout << "Select a numerical option:" << endl;
    cout << "+=====Main Menu=========+" << endl;
    cout << " 1. Build history " << endl;
    cout << " 2. Display history " << endl;
    cout << " 3. Add web page " << endl;
    cout << " 4. Add owner" << endl;
    cout << " 5. View count for a web page" << endl;
    cout << " 6. Quit " << endl;
    cout << "+-----------------------+" << endl;
    cout << "#> ";
}
