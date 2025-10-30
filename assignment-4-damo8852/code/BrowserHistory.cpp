
#include "BrowserHistory.hpp"

BrowserHistory::BrowserHistory()
{
    // No changes needed
}

BrowserHistory::~BrowserHistory()
{
    // No changes needed
}

/*
 * Purpose: Has to detect if a defect is present in the linkedlist pointed by head
 * @param none
 * @return integer length of defect if one exists. If defect not present return -1
 */
int BrowserHistory::findDefectLength(){

    // TODO START =============================================
    WebPage *fast = head;
    WebPage *slow = head;
    int count = 1;
    while(fast != nullptr)
    {
        slow = slow->next;
        if(fast->next != nullptr)
        {
            if(fast->next->next != nullptr)
            {
                fast = fast->next->next;
            }
            else{
                return -1;
            }
        }
        else{
            return -1;
        }
        
        if(fast == slow)
        {
            return count;
        }
        count++;
    }
    
    
    return -1;
    // TODO END ==================================================
}

/*
 * Purpose: Has to remove all the WebPage nodes from [start, end] inclusive.
 * Has to print appropriate messages on cout like below if the linkedlist is empty
 * or if the values of start/ end are improper
 * follow the same order for couts in the writeup - check empty list first, then check wrong start/end values
 * @param integers start and end (1 based indexing not 0 based)
 * @return none
 */
void BrowserHistory::removeWebPages(int start, int end){

    // TODO START ===================================================
    WebPage *current = head;
    WebPage *prev = head;
    WebPage *temp = head;
    int index = 0;
    if(isEmpty())
    {
        cout << "Browsing history is Empty\n";
        return;
    }
    while(temp != nullptr)
    {
        temp = temp->next;
        index++;
    }
    if(index < end || end < start)
    {
        cout << "Invalid start or end values" << endl;
        return;
    }

    for(int i = 1; i < start && current->next; i++)
    {
        prev = current; 
        current = current->next;
    }
    if(start == 1)
    {
        while(start <= end)
        {
            head = current->next;
            current = head;
            start++;
        }
    }
    else{
        while (start <= end)
        {
            prev->next = current->next;
            current->next = nullptr;
            current = prev->next;
            start++;
        }
    }

    // TODO END ===================================================
}


/*
 * Purpose: Interweave the webpages alternatively into a new linkedlist 
 * starting with the first webpage in the list one
 * Assign the head of the new interweaved list to the head of this BrowserHistory
 * DO NOT create new nodes and copy the data, just use the same nodes from one and two and change pointers
 * If one of them runs out of length append the remaining of the other one at end
 * @param two linkedlist heads one and two
 * @return none
 */
void BrowserHistory::mergeTwoHistories(WebPage *headOne, WebPage * headTwo){

    if(headOne == nullptr && headTwo == nullptr)
    {
        head = nullptr;
        return;
    }
    if(!headOne)
    {
        head = headTwo;
        return;
    }
    if(!headTwo)
    {
        head = headOne;
        return;
    }
    head = headOne;
    WebPage *temp = head;
    WebPage *temp2 = temp->next;
    WebPage *temp3 = headTwo;
    WebPage *temp4 = temp3->next;
    // TODO START =============================================
    while(temp != nullptr && temp3 != nullptr && temp3->next != nullptr && temp->next != nullptr)
    {
        temp2 = temp->next;
        temp4 = temp3->next;
        temp->next = temp3;
        temp3->next = temp2;
        temp = temp2;
        temp3 = temp4;
        if(temp2->next== nullptr)
        {
            temp->next = temp3->next;
        }
        if(temp4->next == nullptr)
        {
            temp3->next = temp->next;
        }
        temp2 = temp2->next;
        temp4 = temp4->next;
        if(temp4 == nullptr && temp2 == nullptr)
        {
            temp->next = temp3;
            temp3->next = nullptr;
        }
    }
    
    // TODO END ==================================================
}
