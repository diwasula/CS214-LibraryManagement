#pragma once
#include "LinkedList.h"
using namespace std;

using BookIterator = map<string, Book>::iterator;

void library::EditBookTitle() {
    string title, isbn;

    cout << "Enter the ISBN of the book you want to edit: " << endl;
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        cout << "Enter the new title: " << endl;
        getline(cin, title);

        it->second.SetTitle(title);

        Node* temp = head;

        while (temp != NULL) {
            if (temp->book.GetIsbn() == isbn) {
                temp->book.SetTitle(title);
                break;
            }
            temp = temp->next;
        }

        SaveBooks();
        cout << "\nTitle edited successfully\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}

void library::EditBookAuthor() {
    string author, isbn;

    cout << "Enter the ISBN of the book you want to edit: " << endl;
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        cout << "Enter the new author: " << endl;
        getline(cin, author);

        it->second.SetAuthor(author);

        Node* temp = head;

        while (temp != NULL) {
            if (temp->book.GetIsbn() == isbn) {
                temp->book.SetAuthor(author);
                break;
            }
            temp = temp->next;
        }

        SaveBooks();
        cout << "\nAuthor edited successfully\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}

void library::EditBookYear() {
    int year = 0;
    string isbn;

    cout << "Enter the ISBN of the book you want to edit: " << endl;
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        cout << "Enter the new Year: " << endl;
        cin >> year;
        cin.ignore();

        it->second.SetYear(year);

        Node* temp = head;

        while (temp != NULL) {
            if (temp->book.GetIsbn() == isbn) {
                temp->book.SetYear(year);
                break;
            }
            temp = temp->next;
        }

        SaveBooks();
        cout << "\nYear edited successfully\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}

void library::EditBookPublisher() {
    string publisher, isbn;

    cout << "Enter the ISBN of the book you want to edit: " << endl;
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        cout << "Enter the new publisher: " << endl;
        getline(cin, publisher);

        it->second.SetPublisher(publisher);

        Node* temp = head;

        while (temp != NULL) {
            if (temp->book.GetIsbn() == isbn) {
                temp->book.SetPublisher(publisher);
                break;
            }
            temp = temp->next;
        }

        SaveBooks();
        cout << "\nPublisher edited successfully\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}

void library::EditBookISBN() {
    string isbn, newIsbn;

    cout << "Enter the ISBN of the book you want to edit: " << endl;
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        cout << "Enter the new ISBN: " << endl;
        getline(cin, newIsbn);

        if (newIsbn != isbn &&
            booksMap.find(newIsbn) != booksMap.end()) {
            cout << "This ISBN already exists" << endl;
            return;
        }

        Node* temp = head;

        while (temp != NULL) {
            if (temp->book.GetIsbn() == isbn) {
                break;
            }
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Book not found in Linked List" << endl;
            return;
        }

        Book updatedBook = it->second;
        updatedBook.SetIsbn(newIsbn);

        temp->book.SetIsbn(newIsbn);

        booksMap.erase(it);
        booksMap[newIsbn] = updatedBook;

        SaveBooks();
        cout << "\nISBN edited successfully\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}

void library::SearchBook() {
    string isbn;

    cout << "Enter the isbn of the book: ";
    getline(cin, isbn);

    BookIterator it = booksMap.find(isbn);

    if (it != booksMap.end()) {
        Book foundBook = it->second;

        cout << "TITLE: " << foundBook.GetTitle() << " | ";
        cout << "AUTHOR: " << foundBook.GetAuthor() << " | ";
        cout << "ISBN: " << foundBook.GetIsbn() << " | ";
        cout << "PUBLISHER: " << foundBook.GetPublisher() << " | ";
        cout << "YEAR: " << foundBook.GetYear();

        cout << "\n-------------------------------------" << endl;
        cout << "\n" << endl;
    }
    else {
        cout << "Book not found" << endl;
    }
}
