#include <iostream>
#include <string>

using namespace std;

class LibraryItem
{
private:
    string title;
    string author;
    string dueDate;
    int quantity;

public:
    void setTitle(string titleInput) { title = titleInput; }
    void setAuthor(string authorInput) { author = authorInput; }
    void setDueDate(string dueDateInput) { dueDate = dueDateInput; }
    void setQuantity(int quantityInput) { quantity = quantityInput; }

    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getDueDate() { return dueDate; }
    int getQuantity() { return quantity; }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    virtual ~LibraryItem() {}
};

class Book : public LibraryItem
{
public:
    void checkOut() { cout << "Book checked out." << endl; }
    void returnItem() { cout << "Book returned." << endl; }

    void displayDetails()
    {
        cout << "Item Type: Book" << endl;
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Quantity: " << getQuantity() << endl;
    }
};

class DVD : public LibraryItem
{
public:
    void checkOut() { cout << "DVD checked out." << endl; }
    void returnItem() { cout << "DVD returned." << endl; }

    void displayDetails()
    {
        cout << "Item Type: DVD" << endl;
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Quantity: " << getQuantity() << endl;
    }
};

class Magazine : public LibraryItem
{
public:
    void checkOut() { cout << "Magazine checked out." << endl; }
    void returnItem() { cout << "Magazine returned." << endl; }

    void displayDetails()
    {
        cout << "Item Type: Magazine" << endl;
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Quantity: " << getQuantity() << endl;
    }
};

int main()
{
    const int MAX_ITEMS = 10;
    LibraryItem *items[MAX_ITEMS];
    int totalItems = 0;

    int choice;

    do
    {
        try
        {
            cout << endl;
            cout << "-- -- -- Library Menu -- --  --" << endl;
            cout << "1 for Add Book" << endl;
            cout << "2 for Add DVD" << endl;
            cout << "3 for Add Magazine" << endl;
            cout << "4 for Display Items" << endl;
            cout << "5 for Check Out Item" << endl;
            cout << "6 for Return Item" << endl;
            cout << "7 for Exit" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail())
            {
                throw "Input must be a number!";
            }

            if (choice < 1 || choice > 7)
            {
                throw "Invalid menu choice!";
            }

            if (choice == 1 || choice == 2 || choice == 3)
            {
                if (totalItems >= MAX_ITEMS)
                {
                    throw "Library is full!";
                }

                string titleInput, authorInput, dueDateInput;
                int quantityInput;

                cout << "Enter Title: ";
                cin >> titleInput;

                cout << "Enter Author: ";
                cin >> authorInput;

                cout << "Enter Due Date: ";
                cin >> dueDateInput;

                cout << "Enter Quantity: ";
                cin >> quantityInput;

                if (quantityInput <= 0)
                {
                    throw "Quantity must be positive!";
                }

                if (choice == 1)
                {
                    items[totalItems] = new Book();
                }
                else if (choice == 2)
                {
                    items[totalItems] = new DVD();
                }
                else
                {
                    items[totalItems] = new Magazine();
                }

                items[totalItems]->setTitle(titleInput);
                items[totalItems]->setAuthor(authorInput);
                items[totalItems]->setDueDate(dueDateInput);
                items[totalItems]->setQuantity(quantityInput);

                totalItems++;
                cout << "Item added successfully..." << endl;
            }

            else if (choice == 4)
            {
                if (totalItems == 0)
                {
                    cout << "No items available." << endl;
                }
                else
                {
                    for (int i = 0; i < totalItems; i++)
                    {
                        cout<< endl << "-----------------" << endl;
                        items[i]->displayDetails();
                    }
                }
            }

            else if (choice == 5)
            {
                int index;
                cout << "Enter item index (0-" << totalItems - 1 << "): ";
                cin >> index;

                if (index < 0 || index >= totalItems)
                {   
                    throw "Invalid index!";
                }
                items[index]->checkOut();
            }

            else if (choice == 6)
            {
                int index;
                cout << "Enter item index (0-" << totalItems - 1 << "): ";
                cin >> index;

                if (index < 0 || index >= totalItems)
                {    
                    throw "Invalid index!";
                }
                items[index]->returnItem();
            }
        }
        catch (const char *errorMessage)
        {
            cout << "Error: " << errorMessage << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (choice != 7);

    for (int i = 0; i < totalItems; i++)
    {
        delete items[i];
    }
    return 0;
}