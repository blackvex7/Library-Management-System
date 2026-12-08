
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

class book
{
public:
    int id;
    string title;
    string author;
    bool issued;
};

class library
{
private:
    book books[100];
    int total;

public:
    library();
    void loadbooks();
    void savebooks();
    void addbook();
    void displaybooks();
    void searchbook();
    void issuebook();
    void returnbook();
    void deletebook();
};

int main()
{
    library lib;
    int choice;

    do
    {
        cout << "\n================================\n";
        cout << "   LIBRARY MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Delete Book\n";
        cout << "7. Exit\n";
        cout << "================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            lib.addbook();
            break;
        case 2:
            lib.displaybooks();
            break;
        case 3:
            lib.searchbook();
            break;
        case 4:
            lib.issuebook();
            break;
        case 5:
            lib.returnbook();
            break;
        case 6:
            lib.deletebook();
            break;
        case 7:
            cout << "Thank you for using the library system!\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }

    } while (true);

    return 0;
}

library::library()
{
    total = 0;
    loadbooks();
}

void library::loadbooks()
{
    ifstream file("books.txt");

    while (total < 100 && file >> books[total].id)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, books[total].title);
        getline(file, books[total].author);

        if (!(file >> books[total].issued))
            break;

        total++;
    }

    file.close();
}

void library::savebooks()
{
    ofstream file("books.txt");

    if (!file)
    {
        cout << "Unable to save records!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        file << books[i].id << endl;
        file << books[i].title << endl;
        file << books[i].author << endl;
        file << books[i].issued << endl;
    }

    file.close();
}

void library::addbook()
{
    if (total >= 100)
    {
        cout << "Library is full!\n";
        return;
    }

    int id;

    cout << "Enter book ID: ";

    if (!(cin >> id) || id <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid book ID!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (books[i].id == id)
        {
            cout << "Book ID already exists!\n";
            return;
        }
    }

    books[total].id = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter book title: ";
    getline(cin, books[total].title);

    cout << "Enter author name: ";
    getline(cin, books[total].author);

    if (books[total].title.empty() ||
        books[total].author.empty())
    {
        cout << "Title and author cannot be empty!\n";
        return;
    }

    books[total].issued = false;

    total++;
    savebooks();

    cout << "Book added successfully!\n";
}

void library::displaybooks()
{
    if (total == 0)
    {
        cout << "No books available!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        cout << "\n------------------------\n";
        cout << "Book ID: " << books[i].id << endl;
        cout << "Title: " << books[i].title << endl;
        cout << "Author: " << books[i].author << endl;

        if (books[i].issued)
            cout << "Status: Issued\n";
        else
            cout << "Status: Available\n";
    }

    cout << "\nTotal books: " << total << endl;
}

void library::searchbook()
{
    int id;

    cout << "Enter book ID: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (books[i].id == id)
        {
            cout << "\nBook found!\n";
            cout << "Title: " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;

            if (books[i].issued)
                cout << "Status: Issued\n";
            else
                cout << "Status: Available\n";

            return;
        }
    }

    cout << "Book not found!\n";
}

void library::issuebook()
{
    int id;

    cout << "Enter book ID to issue: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (books[i].id == id)
        {
            if (books[i].issued)
            {
                cout << "Book is already issued!\n";
                return;
            }

            books[i].issued = true;
            savebooks();

            cout << "Book issued successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

void library::returnbook()
{
    int id;

    cout << "Enter book ID to return: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (books[i].id == id)
        {
            if (!books[i].issued)
            {
                cout << "Book was not issued!\n";
                return;
            }

            books[i].issued = false;
            savebooks();

            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}

void library::deletebook()
{
    int id;

    cout << "Enter book ID to delete: ";

    if (!(cin >> id))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        if (books[i].id == id)
        {
            if (books[i].issued)
            {
                cout << "Return the book before deleting it!\n";
                return;
            }

            for (int j = i; j < total - 1; j++)
            {
                books[j] = books[j + 1];
            }

            total--;
            savebooks();

            cout << "Book deleted successfully!\n";
            return;
        }
    }

    cout << "Book not found!\n";
}
