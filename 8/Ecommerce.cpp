
#include <iostream>
using namespace std;

#define SIZE 10

// Structure for product records
struct Product
{
    int id;
    string name;
    float price;
    int quantity;

    Product *next;      // Linked List pointer
    Product *hashNext;  // Hash Table pointer
};

Product *head = NULL;
Product *table[SIZE] = {NULL};

// Hash function
int hashFunction(int id)
{
    return id % SIZE;
}

// Add new product
void addProduct()
{
    Product *p = new Product;

    cout << "Enter Product ID: ";
    cin >> p->id;

    int index = hashFunction(p->id);

    // Check duplicate Product ID
    Product *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == p->id)
        {
            cout << "Product ID already exists!\n";
            delete p;
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Enter Product Name: ";
    cin >> p->name;

    cout << "Enter Price: ";
    cin >> p->price;

    cout << "Enter Quantity: ";
    cin >> p->quantity;

    // Insert into Linked List
    p->next = head;
    head = p;

    // Insert into Hash Table using Chaining
    p->hashNext = table[index];
    table[index] = p;

    cout << "Product added successfully!\n";
}

// Search product using Product ID
void searchProduct()
{
    int id;

    cout << "Enter Product ID: ";
    cin >> id;

    int index = hashFunction(id);
    Product *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\nProduct Found!\n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Price: " << temp->price << endl;
            cout << "Quantity: " << temp->quantity << endl;
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Product not found!\n";
}

// Update product details
void updateProduct()
{
    int id;

    cout << "Enter Product ID: ";
    cin >> id;

    int index = hashFunction(id);
    Product *temp = table[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Enter New Name: ";
            cin >> temp->name;

            cout << "Enter New Price: ";
            cin >> temp->price;

            cout << "Enter New Quantity: ";
            cin >> temp->quantity;

            cout << "Product updated successfully!\n";
            return;
        }

        temp = temp->hashNext;
    }

    cout << "Product not found!\n";
}

// Remove discontinued product
void removeProduct()
{
    int id;

    cout << "Enter Product ID: ";
    cin >> id;

    int index = hashFunction(id);

    // Remove from Linked List
    Product *temp = head;
    Product *prev = NULL;

    while (temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Product not found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    // Remove from Hash Table
    Product *current = table[index];
    Product *previous = NULL;

    while (current != NULL && current->id != id)
    {
        previous = current;
        current = current->hashNext;
    }

    if (previous == NULL)
        table[index] = current->hashNext;
    else
        previous->hashNext = current->hashNext;

    delete temp;

    cout << "Product removed successfully!\n";
}

// Display all available products
void displayProducts()
{
    Product *temp = head;

    if (temp == NULL)
    {
        cout << "No products available!\n";
        return;
    }

    cout << "\n--- Available Products ---\n";

    while (temp != NULL)
    {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nPrice: " << temp->price;
        cout << "\nQuantity: " << temp->quantity << endl;

        temp = temp->next;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== E-COMMERCE SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. Search Product\n";
        cout << "3. Update Product\n";
        cout << "4. Remove Product\n";
        cout << "5. Display All Products\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                searchProduct();
                break;

            case 3:
                updateProduct();
                break;

            case 4:
                removeProduct();
                break;

            case 5:
                displayProducts();
                break;

            case 6:
                cout << "Exiting System...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
