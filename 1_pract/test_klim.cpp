#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Construction {
    string name;
    string location;
    string type;
    string architect;
    int year;
};

template<class T>
class List {
    class Node {
    public:
        T data;
        Node* next;

        Node(const T& t = T(), Node* n = nullptr) : data(t), next(n) {}
    };

    Node* head;
    int size;

public:
    List() : head(nullptr), size(0) {}
    ~List() { clear(); }

    void pushBack(const T& value);
    int getSize() const { return size; }
    T& operator[](int index);
    void popFront();
    void popBack();
    void clear();
    void insert(const T& value, int index);
    void removeAt(int index);
    void displayTable() const;
    void searchByTypeAndYear(const string& type, int year) const;
    void findOldestMonument() const;
    void saveToFile(const string& filename) const;
    void loadFromFile(const string& filename);
};

template<class T>
void List<T>::pushBack(const T& value) {
    if (head == nullptr)
        head = new Node(value);
    else {
        Node* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = new Node(value);
    }
    size++;
}

template<class T>
T& List<T>::operator[](int index) {
    if (index < 0 || index >= size)
        throw out_of_range("Index out of range");
    Node* current = head;
    for (int i = 0; i < index; ++i)
        current = current->next;
    return current->data;
}

template<class T>
void List<T>::popFront() {
    if (head == nullptr)
        return;
    Node* temp = head;
    head = head->next;
    delete temp;
    size--;
}

template<class T>
void List<T>::popBack() {
    if (head == nullptr)
        return;
    if (size == 1) {
        delete head;
        head = nullptr;
        size = 0;
        return;
    }
    Node* current = head;
    while (current->next->next != nullptr)
        current = current->next;
    delete current->next;
    current->next = nullptr;
    size--;
}

template<class T>
void List<T>::clear() {
    while (head != nullptr)
        popFront();
}

template<class T>
void List<T>::insert(const T& value, int index) {
    if (index > size || index < 0)
        throw out_of_range("Invalid index");
    if (index == 0) {
        head = new Node(value, head);
        size++;
        return;
    }
    Node* current = head;
    for (int i = 0; i < index - 1; ++i)
        current = current->next;
    current->next = new Node(value, current->next);
    size++;
}

template<class T>
void List<T>::removeAt(int index) {
    if (index >= size || index < 0)
        throw out_of_range("Invalid index");
    if (index == 0) {
        popFront();
        return;
    }
    Node* current = head;
    for (int i = 0; i < index - 1; ++i)
        current = current->next;
    Node* temp = current->next;
    current->next = temp->next;
    delete temp;
    size--;
}

template<class T>
void List<T>::displayTable() const {
    cout << "----------------------------------------" << endl;
    cout << "|   Name   |  Location  |   Type   | Architect | Year |" << endl;
    cout << "----------------------------------------" << endl;
    Node* current = head;
    while (current != nullptr) {
        cout << "| " << current->data.name << " | " << current->data.location << " | "
            << current->data.type << " | " << current->data.architect << " | "
            << current->data.year << " |" << endl;
        current = current->next;
    }
    cout << "----------------------------------------" << endl;
}

template<class T>
void List<T>::searchByTypeAndYear(const string& type, int year) const {
    bool found = false;
    Node* current = head;
    while (current != nullptr) {
        if (current->data.type == type && current->data.year < year) {
            found = true;
            break;
        }
        current = current->next;
    }
    if (found)
        cout << "Found construction of type '" << type << "' built before " << year << "." << endl;
    else
        cout << "No constructions found matching the criteria." << endl;
}

template<class T>
void List<T>::findOldestMonument() const {
    if (head == nullptr) {
        cout << "List is empty." << endl;
        return;
    }
    Node* oldest = head;
    Node* current = head->next;
    while (current != nullptr) {
        if (current->data.year < oldest->data.year)
            oldest = current;
        current = current->next;
    }
    cout << "Oldest monument:" << endl;
    cout << "Name: " << oldest->data.name << endl;
    cout << "Location: " << oldest->data.location << endl;
    cout << "Type: " << oldest->data.type << endl;
    cout << "Architect: " << oldest->data.architect << endl;
    cout << "Year: " << oldest->data.year << endl;
}

template<class T>
void List<T>::saveToFile(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file for writing: " << filename << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr) {
        file.write(reinterpret_cast<const char*>(&current->data), sizeof(T));
        current = current->next;
    }
    file.close();
}

template<class T>
void List<T>::loadFromFile(const string& filename) {
    clear();
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file for reading: " << filename << endl;
        return;
    }
    T temp;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(T)))
        pushBack(temp);
    file.close();
}

int main(int argc, char* argv[]) {
    string filename;
    if (argc > 1) {
        filename = argv[1];
    }
    else {
        filename = "dat2.bin"; // Имя файла по умолчанию
    }

    List<Construction> constructions;

    // Загрузка данных из файла при запуске программы
    constructions.loadFromFile(filename);

    int choice;
    do {
        cout << "Menu:" << endl;
        cout << "1. Add construction" << endl;
        cout << "2. Display constructions" << endl;
        cout << "3. Remove last construction" << endl;
        cout << "4. Search constructions by type and year" << endl;
        cout << "5. Find the oldest construction" << endl;
        cout << "6. Save to file" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            Construction newConstruction;
            cout << "Enter construction details:" << endl;
            cout << "Name: ";
            cin.ignore(); // Очистить буфер ввода
            getline(cin, newConstruction.name);
            cout << "Location: ";
            getline(cin, newConstruction.location);
            cout << "Type: ";
            getline(cin, newConstruction.type);
            cout << "Architect: ";
            getline(cin, newConstruction.architect);
            cout << "Year: ";
            cin >> newConstruction.year;
            constructions.pushBack(newConstruction);
            break;
        }
        case 2:
            constructions.displayTable();
            break;
        case 3:
            constructions.popBack();
            break;
        case 4: {
            string searchType;
            int searchYear;
            cout << "Enter construction type: ";
            cin >> searchType;
            cout << "Enter year: ";
            cin >> searchYear;
            constructions.searchByTypeAndYear(searchType, searchYear);
            break;
        }
        case 5:
            constructions.findOldestMonument();
            break;
        case 6:
            constructions.saveToFile(filename);
            break;
        case 7:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 7);

    return 0;
}
