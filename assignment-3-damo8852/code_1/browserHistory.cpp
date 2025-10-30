/*************************************************************/
/*                BrowserHistory Definition                  */
/*************************************************************/
/* TODO: Implement the member functions of BrowserHistory    */
/*     This class uses a linked-list of WebPage structs to   */
/*     represent the schedule of web pages                   */
/*************************************************************/

#include "browserHistory.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>

using namespace std;

/*
 * Purpose: Constructor for empty linked list
 * @param none
 * @return none
 */
BrowserHistory::BrowserHistory() {
    /*
    DO NOT MODIFY THIS
    This constructor is already complete. 
    */
    head = nullptr;
}

/*
 * Purpose: Check if list is empty
 * @return true if empty; else false
 */
bool BrowserHistory::isEmpty() {
    /* finished. do not touch. */
    return (head == NULL);
}

/*
 * Purpose: prints the current list of pages 
 * in the given format.
 * [ID::1]-(URL::url1) -> ... -> NULL
 * @param none
 * @return none
 */
void BrowserHistory::displayHistory() {
    // TODO
    cout << "== CURRENT BROWSER HISTORY ==" << endl;

    WebPage *temp = head;
    if(temp == nullptr)
    {
        cout << "Empty History" << endl;
        cout  <<  "NULL\n===\n";
    }
    else{
        while (temp != nullptr){
            cout  <<  "[ID:: "  <<  temp->id  <<  "]-(URL::"  <<  temp->url  <<  ") -> ";
            temp = temp->next;
        }
        cout  <<  "NULL\n===\n";
    }
}

/*
 * Purpose: Add a new webpage to the browser history LL
 *   between the previous and the page that follows it in the list.
 * @param previousPage, the show that comes before the new page
 * @param newPage, the webpage to be added. 
 * @return none
 */
void BrowserHistory::addWebPage(WebPage* previousPage, WebPage* newPage) {
    // TODO
    if(previousPage == NULL)
    {
        WebPage *temp = head;
        head = newPage;
        newPage->next = temp;
        cout << "adding: [" << newPage->id << "]-" << newPage->url << " (HEAD)\n";
    }
    else{
        newPage->next = previousPage->next;
        previousPage->next = newPage;
        cout << "adding: " << "[" << newPage->id << "]-" << newPage->url << " (prev: " << "[" << previousPage->id << "])\n";
    }
}

/*
 * Purpose: populates the BrowserHistory with the predetermined pages
 * @param none
 * @return none
 */
void BrowserHistory::buildBrowserHistory() {
    // TODO
    WebPage *prev = nullptr;
    WebPage* one = new WebPage;
    one->url = "https://www.colorado.edu/";
    one->id = 10;
    one->next = nullptr;
    one->views = 0;
    one->owner = "";
    addWebPage(prev, one);
    prev = one;
    WebPage* two = new WebPage;
    two->url = "https://www.wikipedia.org/";
    two->id = 11;
    two->next = nullptr;
    two->views = 0;
    two->owner = "";
    addWebPage(prev, two);
    prev = two ;
    WebPage* three = new WebPage;
    three->url = "https://brilliant.org/";
    three->id = 12;
    three->next = nullptr;
    three->views = 0;
    three->owner = "";
    addWebPage(prev, three);
    prev = three;
    WebPage* four = new WebPage;
    four->url = "https://www.khanacademy.org/";
    four->id = 13;
    four->next = nullptr;
    four->views = 0;
    four->owner = "";
    addWebPage(prev, four);
    prev = four;
    WebPage* five = new WebPage;
    five->url = "https://www.numberphile.com/";
    five->id = 14;
    five->next = nullptr;
    five->views = 0;
    five->owner = "";
    addWebPage(prev, five);
}


/*
 * Purpose: Search the BrowserHistory for the specified 
 * web page by ID and return a pointer to that node.
 * @param int id - ID of the web page to look for in LL.
 * @return pointer to node of page, or NULL if not found
 *
 */
WebPage* BrowserHistory::searchPageByID(int id) {
    // TODO
    WebPage *temp = head;
    while (temp != nullptr && temp->id != id){
        temp = temp->next;
    }
    return temp;
}


/*
 * Purpose: Search the BrowserHistory for the specified 
 * web page by the URL and return a pointer to that node.
 * @param string url - url of the web page to look for in LL.
 * @return pointer to node of page, or NULL if not found
 *
 */
WebPage* BrowserHistory::searchPageByURL(std::string url) {
    // TODO
    WebPage *temp = head;
    while (temp != nullptr && temp->url != url){
        temp = temp->next;
    }
    return temp;
}

/*
 * Purpose: Give an owner to a web page.
 * @param receiver - name of the show that is receiving the rating
 * @param rating - the rating that is being given to a show
 * @return none
 */
void BrowserHistory::addOwner(std::string url, string owner) {
    // TODO
    WebPage *temp = searchPageByURL(url);
    if(temp == nullptr){
    cout << "Page not found" << endl;
    }
    else{
        temp->owner = owner;
        cout << "The owner (" << temp->owner << ") has been added for the ID - "<< temp->id << endl;
    }
}

void BrowserHistory::updateViews(string url) {
    // TODO
    WebPage *temp = head;
    while (temp != nullptr){
        if(temp->url == url)
        {
            temp->views++;
        }
        temp = temp->next;
    }
}
