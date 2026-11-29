#pragma once

#include <iostream>
#include <fstream>
#include <map>
#include <string>
using namespace std;

class Book {
private:
    string title, author, publisher;
    int year;
    string Isbn;

public:
    Book() {
        year = 0;
    }

    string GetTitle() {
        return title;
    }

    string GetAuthor() {
        return author;
    }

    string GetPublisher() {
        return publisher;
    }

    int GetYear() {
        return year;
    }

    string GetIsbn() {
        return Isbn;
    }

    void SetTitle(string tit) {
        title = tit;
    }

    void SetAuthor(string auth) {
        author = auth;
    }

    void SetPublisher(string pub) {
        publisher = pub;
    }

    void SetYear(int yea) {
        year = yea;
    }

    void SetIsbn(string isbn) {
        Isbn = isbn;
    }

    void BookDisplay() {
        cout<<"Book title: "<< title << endl;
        cout <<"Book author: "<< author <<endl;
        cout <<"Book publisher: "<< publisher<< endl;
        cout <<"Relased year: "<< year << endl;
        cout <<"Book ISBN: "<< Isbn << endl;
    }
};

struct Node {
    Book book;
    Node* next;
};

class library {
private:
    Node* head;
    Node* tail;

    // Member 3: Index the books in the list by ISBN and keep the map in sync when books change.
    map<string, Book> booksMap;

public:
    library() {
        head = NULL;
        tail = NULL;
        LoadBooks();
    }

    ~library() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
    }

    void SaveBooks() {
        ofstream file("library_data.txt");
        Node* temp = head;
        while (temp != NULL && file) {
            Book& b = temp->book;
            file << b.GetTitle() <<'\n' <<b.GetAuthor()<<'\n'
                 << b.GetPublisher()<<'\n'<<b.GetYear() <<'\n'
                 << b.GetIsbn() <<'\n';
            temp = temp->next;
        }
        file.close();
        if (!file) {
            cout <<"Sorry.\nCould not save the library to the disk." <<endl;}
    }

    void LoadBooks() {
        ifstream file("library_data.txt");
        string title, author, publisher, isbn;
        int year;
        while (getline(file, title) && getline(file, author) &&
               getline(file, publisher) && (file >> year)) {
            file.ignore();
            if (!getline(file, isbn)) {
                break;
            }
            if (booksMap.count(isbn)) {
                continue;
            }
            Book book;
            book.SetTitle(title);
            book.SetAuthor(author);
            book.SetPublisher(publisher);
            book.SetYear(year);
            book.SetIsbn(isbn);
            Node* newNode = new Node{book, NULL};
            if (head == NULL) {
                head = newNode;}
            else {
                tail->next = newNode;}
            tail = newNode;
            booksMap[isbn] = book;
        }
    }

    void AddBook() {
        string title, author, isbn, publisher;
        int year;

        cout <<"Enter the title of the book: "<<endl;
        getline(cin, title);
        cout <<"Enter the author of the book: "<<endl;
        getline(cin, author);
        cout << "Enter the publisher of the book: " << endl;
        getline(cin, publisher);
        cout << "Enter the year of the book: "<< endl;
        cin>> year;
        cin.ignore();
        cout<< "Enter the ISBN of the book: "<< endl;
        getline(cin, isbn);

        if (booksMap.find(isbn) == booksMap.end()) {
            Book newBook;
            newBook.SetTitle(title);
            newBook.SetAuthor(author);
            newBook.SetPublisher(publisher);
            newBook.SetYear(year);
            newBook.SetIsbn(isbn);

            Node* newNode = new Node;
            newNode->book = newBook;
            newNode->next = NULL;

            if (head == NULL) {
                head = newNode;
            } else {
                Node* temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
            tail = newNode;
            booksMap[isbn] = newBook;
            SaveBooks();
            cout << "\nBook added successfully\n"
                 << endl;
        } else {
            cout << "This book is already exists" << endl;
        }
    }

    void RemoveBook() {
        string isbn;
        char removeChoice;

        if (head == NULL) {
            cout<< "Library is empty"<< endl;
            return;
        }

        cout <<"Enter the ISBN of the book that you want to delete: ";
        getline(cin, isbn);

        Node* temp = head;
        Node* prev = NULL;
        while(temp != NULL && temp->book.GetIsbn() != isbn) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Book not found" << endl;
            return;
        }

        cout <<"I want to delete: [" << temp->book.GetTitle() << "] (y / n)" << endl;
        cin>>removeChoice;
        cin.ignore();

        if (removeChoice == 'y' || removeChoice == 'Y') {
            if (temp == head) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }
            if (temp == tail) {
                tail = prev;
            }
            booksMap.erase(isbn);
            delete temp;
            SaveBooks();
            cout << "\nBook deleted successfully\n";
        } 
        else if (removeChoice == 'n' || removeChoice == 'N') {
            cout<<"Backing to menu..." << endl;
        } 
        else {
            cout<<"please enter 'y' or 'n'"<< endl;
        }
    }

    void ClearBooks() {
        char clearChoice;
        cout << "Do you want to CLEAR your library? (y/n)" << endl;
        cin >> clearChoice;

        if (clearChoice == 'y' || clearChoice == 'Y') {
            while (head != NULL) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            tail = NULL;
            booksMap.clear();
            SaveBooks();
            cout << "\nLibrary cleared successfully" << endl;
        }

        else if (clearChoice == 'n' || clearChoice == 'N') {
            cout << "Backing to menu..." << endl;
        } else {
            cout << "please enter 'y' or 'n'" << endl;
        }
    }

    void EditBookTitle();
    void EditBookAuthor();
    void EditBookYear();
    void EditBookPublisher();
    void EditBookISBN();
    void SearchBook();
    void DisplayBooks();
};
