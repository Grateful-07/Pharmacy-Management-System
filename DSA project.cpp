#include <iostream>
#include <string>
#include <limits>

#define RESET        "\033[0m"
#define BOLD_BLUE    "\033[1;34m"
#define RED          "\033[31m"
#define GREEN        "\033[32m"
#define LIGHT_BLUE   "\033[94m"

using namespace std;

const int MAX_MEDICINES = 100;

struct Medicine {
    int id;
    string name;
    string manufacturer;
    int quantity;
    float price;
    Medicine* left;
    Medicine* right;
};

Medicine* createMedicine(int id, string name, string manufacturer, int quantity, float price) {
    Medicine* med = new Medicine;
    med->id = id;
    med->name = name;
    med->manufacturer = manufacturer;
    med->quantity = quantity;
    med->price = price;
    med->left = med->right = NULL;
    return med;
}

Medicine* insertMedicine(Medicine* root, Medicine* newMed) {
    if (!root) return newMed;
    if (newMed->id == root->id) {
        cout << RED << "Error: Medicine with ID " << newMed->id << " already exists.\n" << RESET;
        delete newMed;
        return root;
    }
    if (newMed->id < root->id)
        root->left = insertMedicine(root->left, newMed);
    else
        root->right = insertMedicine(root->right, newMed);
    return root;
}

void displayMedicine(Medicine* med) {
    cout << GREEN << "ID: " << med->id
         << ", Name: " << med->name
         << ", Manufacturer: " << med->manufacturer
         << ", Quantity: " << med->quantity
         << ", Price: $" << med->price << RESET << endl;
}

Medicine* searchMedicine(Medicine* root, int id) {
    if (!root || root->id == id) return root;
    return (id < root->id) ? searchMedicine(root->left, id) : searchMedicine(root->right, id);
}

void updateMedicine(Medicine* root) {
    int id, quantity;
    float price;
    string newName, newManufacturer;

    cout << GREEN << "Enter ID of medicine to update: " << RESET;
    cin >> id;

    Medicine* med = searchMedicine(root, id);
    if (!med) {
        cout << RED << "Medicine not found.\n" << RESET;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << GREEN << "Enter new name: " << RESET;
    getline(cin, newName);
    cout << GREEN << "Enter new manufacturer: " << RESET;
    getline(cin, newManufacturer);
    cout << GREEN << "Enter new quantity: " << RESET;
    cin >> quantity;
    cout << GREEN << "Enter new price: " << RESET;
    cin >> price;

    med->name = newName;
    med->manufacturer = newManufacturer;
    med->quantity = quantity;
    med->price = price;

    cout << GREEN << "Medicine updated successfully.\n" << RESET;
}

Medicine* findMinNode(Medicine* root) {
    while (root && root->left) root = root->left;
    return root;
}

Medicine* deleteMedicine(Medicine* root, int id) {
    if (!root) return NULL;
    if (id < root->id)
        root->left = deleteMedicine(root->left, id);
    else if (id > root->id)
        root->right = deleteMedicine(root->right, id);
    else {
        if (!root->left) {
            Medicine* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Medicine* temp = root->left;
            delete root;
            return temp;
        } else {
            Medicine* temp = findMinNode(root->right);
            root->id = temp->id;
            root->name = temp->name;
            root->manufacturer = temp->manufacturer;
            root->quantity = temp->quantity;
            root->price = temp->price;
            root->right = deleteMedicine(root->right, temp->id);
        }
    }
    return root;
}

void storeToArray(Medicine* root, Medicine* arr[], int& count) {
    if (!root) return;
    storeToArray(root->left, arr, count);
    if (count < MAX_MEDICINES)
        arr[count++] = root;
    storeToArray(root->right, arr, count);
}

void sortById(Medicine* arr[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (arr[i]->id > arr[j]->id) {
                swap(arr[i], arr[j]);
            }
        }
    }
}
void displaySortedById(Medicine* root) {
    Medicine* medArray[MAX_MEDICINES];
    int count = 0;
    storeToArray(root, medArray, count);
    sortById(medArray, count);
    cout << GREEN << "\nMedicines (Sorted by ID):\n" << RESET;
    for (int i = 0; i < count; ++i) {
        displayMedicine(medArray[i]);
    }
}

void addMedicineFromUser(Medicine*& root) {
    int id, quantity;
    float price;
    string name, manufacturer;

    cout << GREEN << "Enter medicine ID (numbers only): " << RESET;
    while (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "Invalid input. Please enter a numeric medicine ID: " << RESET;
    }

    if (searchMedicine(root, id)) {
        cout << RED << "Medicine with ID " << id << " already exists.\n" << RESET;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << GREEN << "Enter medicine name: " << RESET;
    getline(cin, name);
    cout << GREEN << "Enter manufacturer: " << RESET;
    getline(cin, manufacturer);

    cout << GREEN << "Enter quantity: " << RESET;
    while (!(cin >> quantity) || quantity < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "Invalid quantity. Please enter a positive number: " << RESET;
    }

    cout << GREEN << "Enter price: " << RESET;
    while (!(cin >> price) || price < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "Invalid price. Please enter a positive value: " << RESET;
    }

    Medicine* newMed = createMedicine(id, name, manufacturer, quantity, price);
    root = insertMedicine(root, newMed);
    cout << GREEN << "Medicine added successfully.\n" << RESET;
}

void deleteTree(Medicine* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Medicine* root = NULL;
    int choice;

    root = insertMedicine(root, createMedicine(101, "Paracetamol", "PharmaA", 100, 0.99));
    root = insertMedicine(root, createMedicine(105, "Aspirin", "PharmaB", 80, 1.20));
    root = insertMedicine(root, createMedicine(103, "Cough Syrup", "PharmaC", 50, 3.50));

    cout << BOLD_BLUE << "\n\nWELCOME TO HAWASSA PHARMACY!\n\n" << RESET;

    do {
        cout << LIGHT_BLUE << "\n--- Medicine Management System ---\n" << RESET;
        cout << GREEN
             << "1. Add Medicine\n"
             << "2. Search Medicine\n"
             << "3. Update Medicine\n"
             << "4. Delete Medicine\n"
             << "5. Display All Medicines (by ID)\n"
             << "6. Exit\n"
             << "Enter your choice: " << RESET;
        cin >> choice;

        switch (choice) {
            case 1:
                addMedicineFromUser(root);
                break;
            case 2: {
                int id;
                cout << GREEN << "Enter ID to search: " << RESET;
                cin >> id;
                Medicine* found = searchMedicine(root, id);
                if (found) displayMedicine(found);
                else cout << RED << "Medicine not found.\n" << RESET;
                break;
            }
            case 3:
                updateMedicine(root);
                break;
            case 4: {
                int id;
                cout << GREEN << "Enter ID to delete: " << RESET;
                cin >> id;

                Medicine* toDelete = searchMedicine(root, id);
                if (!toDelete) {
                    cout << RED << "Medicine with ID " << id << " not found. Deletion aborted.\n" << RESET;
                } else {
                    root = deleteMedicine(root, id);
                    cout << GREEN << "Medicine with ID " << id << " deleted successfully.\n" << RESET;
                    }
                break;
            }
            case 5:
                displaySortedById(root);
                break;
            case 6:
                cout << GREEN << "Exiting program. Thank you!\n" << RESET;
                break;
            default:
                cout << RED << "Invalid choice. Try again.\n" << RESET;
        }
    } while (choice != 6);

    deleteTree(root);
    return 0;
}

//can u explain this for me line by line I have project presentation tomorrow