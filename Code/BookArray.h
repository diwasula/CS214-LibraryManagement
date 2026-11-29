#pragma once
#include "LinkedList.h"
using namespace std;

class BookArray {
private:
    Book books[100];
    int count;

public:
    BookArray(){
        count = 0;
    }

    bool IsEmpty(){
        return count == 0;
    }

    bool IsFull(){
        return count ==100;
    }

    bool AddBook(Book b){
        if (IsFull()){return false;}
        books[count] = b;
        count++;
        return true;
    }

    void Clear(){
        count = 0;
    }

    void DisplayAll(int firstNumber){
        if (IsEmpty()) {
            cout<< "Library is empty" << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << "Book number "<< firstNumber + i <<endl;
            books[i].BookDisplay();
            cout <<"-------------------------------------" << endl;
        }
    }
};

void library::DisplayBooks(){
    if (head == NULL) {
        cout << "Library is empty" << endl;
        return;
    }

    int totalBooks = 0;
    Node* temp = head;
    while (temp != NULL){
        totalBooks++;
        temp = temp->next;
    }
    cout<< "Number of books: " << totalBooks << endl;
    cout << "-------------------------------------" << endl;

    BookArray tempArray;
    int firstNumber = 1;
    temp = head;
    while (temp != NULL){
        tempArray.AddBook(temp->book);
        temp = temp->next;
        if (tempArray.IsFull() || temp == NULL){
            tempArray.DisplayAll(firstNumber);
            firstNumber += 100;
            tempArray.Clear();
        }
    }
}
