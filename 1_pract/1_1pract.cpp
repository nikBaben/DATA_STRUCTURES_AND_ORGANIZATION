#include <iostream>
#include <string>
#include<fstream>

using namespace std;

//Структура игрушки.
struct Toy{
    string name;
    string type;
    double price; 
    int count; 
    int age_restrictions;
    
};


//Класс для односвязаного списка.
template<class Type>
class List {
    class Node {
    public:
        Type data;
        Node* next;

        Node(const Type& t = Type(), Node* n = nullptr) : data(t), next(n) {}
    };

    Node* head;
    int size;

public:
    //Конструктор.
    List() : head(nullptr), size(0) {}
    //Деструктор.
    ~List() { clear(); }

    //Функция добавления элемента в конец.
    void push_back(const Type& value);
    //Функция получения длины списка.
    int GetSize() const { return size; }
    //Перегруженный оператор(по аналогии с массивом).
    Type& operator[](int index);
    //Функция удаления элемента в начале.
    void pop_front();
    //Функция удаления элемента в конце.
    void pop_back();
    //Функция отчистки/удаления всего списка.
    void clear();
    //Функция вставки элемента по индексу.
    void insert(const Type& value, int index);
    //Функция удаления элемента по индексу.
    void removeAt(int index);
    //Функция отображения списка.
    void get_table() const;
    //Функция посика по ключам (возраст и цена).
    void f_age_price(const int age, int price) const;
    //Функция поиска самого дорого элемента.
    void exp_toy() const;
    //Функция сохранения изменений в файл.
    void sfile(const string& file_name) const;
   //Функция заполнения списка данными из бинарного файла.
    void lfile(const string& file_name);
};


//Функция добавления элемента в конец.
template<class Type>
void List<Type>::push_back(const Type& value) {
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


//Перегруженный оператор(по аналогии с массивом).
template<class Type>
Type& List<Type>::operator[](int index) {
    if (index < 0 || index >= size)
        throw out_of_range("Index out of range");
    Node* current = head;
    for (int i = 0; i < index; ++i)
        current = current->next;
    return current->data;
}


//Функция удаления элемента в начале.
template<class Type>
void List<Type>::pop_front() {
    if (head == nullptr)
        return;
    Node* temp = head;
    head = head->next;
    delete temp;
    size--;
}


//Функция удаления элемента в конце.
template<class Type>
void List<Type>::pop_back() {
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


//Функция отчистки/удаления всего списка.
template<class Type>
void List<Type>::clear() {
    while (head != nullptr)
        pop_front();
}


//Функция вставки элемента в список.
template<class Type>
void List<Type>::insert(const Type& value, int index) {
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


//Функция удаления элемента по индексу.
template<class Type>
void List<Type>::removeAt(int index) {
    if (index >= size || index < 0)
        throw out_of_range("Invalid index");
    if (index == 0) {
        pop_front();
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


//Функция отображения списка.
template<class Type>
void List<Type>::get_table() const {
    int k = 0;
    cout << "\n+==================+===================+==========+============+========================+" << endl;
    cout << "|     Название     |     Категория     |   Цена   | Количество | Возрастные ограничения |" << endl;
    cout << "+==================+===================+==========+============+========================+" << endl;
    Node* current = head;
    while (current != nullptr) {
        cout << "| "<< setw(17 +  current -> data.name.length()/2)<< left << current->data.name << "| " << setw(17 +  current -> data.type.length()/2)<< left<< current->data.type << " | " <<setw(8) << left << current->data.price << " | " <<setw(10) << left << current->data.count << " | "<<setw(22) << left
            << current->data.age_restrictions << " |" << endl;
        current = current->next;
        cout << "+------------------+-------------------+----------+------------+------------------------+" << endl;
    }
}


//Функция посика по ключам (возраст и цена).
template<class Type>
void List<Type>::f_age_price(const int age, int price) const {
    system("clear");
    bool f = false;
    Node* current = head;
    cout << "\n+==================+" << endl;
    cout << "|     Название     |" << endl;
    cout << "+==================+" << endl;
    while (current != nullptr) {
        if ((current->data.age_restrictions <= age) && (current->data.price <= price)) {
            f = true;
        }
        if (f){
            cout << "| "<< setw(17 +  current -> data.name.length()/2)<< left << current->data.name << "|"<<endl;
            cout << "+------------------+" << endl;
        }
        current = current->next;
    }
    if(f!=true){
        cout << "Нет подходящих игрушек" << endl;
    }
}


//Функция посика самой дорогой игрушки.
template<class Type>
void List<Type>::exp_toy() const {
    if (head == nullptr) {
        cout << "Список пуст!" << endl;
        return;
    }
    Node* exp = head;
    Node* current = head->next;
    while (current != nullptr) {
        if (current->data.price > exp->data.price)
            exp = current;
        current = current->next;
    }
    cout << "\nСамая дорогая игрушка: "<<endl;
    cout << "+==================+===================+==========+============+========================+" << endl;
    cout << "|     Название     |     Категория     |   Цена   | Количество | Возрастные ограничения |" << endl;
    cout << "+==================+===================+==========+============+========================+" << endl;
    cout << "| "<< setw(17 +  exp -> data.name.length()/2)<< left << exp->data.name << "| " << setw(17 +  exp -> data.type.length()/2)<< left<< exp->data.type << " | " <<setw(8) << left << exp->data.price << " | " <<setw(10) << left << exp->data.count << " | "<<setw(22) << left
            << exp->data.age_restrictions << " |" << endl;
    cout << "+------------------+-------------------+----------+------------+------------------------+" << endl;
}


//Функция поиска самого дорого элемента.
template<class Type>
void List<Type>::sfile(const string& file_name) const {
    ofstream file(file_name, ios::binary);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла! " << file_name << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr){
        file.write(reinterpret_cast<const char*>(&current->data), sizeof(Type));
        current = current->next;
    }
    cout << "Изменения записаны в файл: " << file_name << endl;
    file.close();
}


//Функция заполнения списка данными из бинарного файла.
template<class Type>
void List<Type>::lfile(const string& file_name) {
    clear();
    ifstream file(file_name, ios::binary);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла: " << file_name << endl;
        return;
    }
    Type temp;
    while (file.read(reinterpret_cast<char*>(&temp), sizeof(Type)))
        push_back(temp);
    cout << "Данные получены из файла: " << file_name <<endl;
    file.close();
}


int main(int argc, char *argv[]){
    setlocale(LC_ALL, "RU");

    int user;
    string file_name;

    if(argc > 1){
        file_name = argv[1];
    }
    else{
        file_name = "data.bin";
    }

    
    List<Toy> toy;

    toy.lfile(file_name);

    system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );

    do 
    {
        system("clear");
        cout << "Главное меню:" << endl;
        cout << "1 - Добавить игрушку." << endl;
        cout << "2 - Удалить последнюю игрушку." << endl;
        cout << "3 - Показать все игрушки." << endl;
        cout << "4 - Поиск самой дорогой игрушки." << endl;
        cout << "5 - Поиск игрушки по критериям." << endl;
        cout << "6 - Сохранить изменения в файл." << endl;
        cout << "7 - Заврешение работы." << endl;
        cin >> user;

        switch(user)
        {
            case 1: 
            {
                system("clear");
                cout << "Выбран пункт 1." << endl;
                cout << "\n================================" << endl;
                Toy ntoy;
                cout << "Заполинте данные игрушки." <<endl;
                cout << "Название: "; 
                //Чистим буфер ввода;
                cin.ignore(); 
                getline(cin, ntoy.name);
                cout << "Тип игрушки: ";
                getline(cin,ntoy.type);
                cout << "Цена: "; 
                cin >> ntoy.price;
                cout << "Количество: ";
                cin >> ntoy.count; 
                cout << "Возрастные ограничения: ";
                cin >> ntoy.age_restrictions; 
                toy.push_back(ntoy);
                cout << "================================" << endl;
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;
            }

            case 2: 
                cout << "Удален послдений элемент списка" << endl;
                toy.pop_back();
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;

            case 3:
                system("clear");
                cout << "Выбран пункт 3." << endl;
                toy.get_table();
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;

            case 4:
                system("clear");
                cout << "Выбран пункт 4." << endl;
                toy.exp_toy();
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;

            case 5:
                system("clear");
                cout << "Выбран пункт 5." << endl;
                int age, price;
                cout << "\nВведите возраст: ";
                cin >> age;
                cout << "\nВведите цену: ";
                cin >> price;
                toy.f_age_price(age,price);
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;
            
            case 6: 
                system("clear");
                cout << "Выбран пункт 6." << endl;
                toy.sfile(file_name);
                system( "read -n 1 -s -p \"Нажмите enter, чтобы продолжить..\"" );
                break;
        }
    } while (user != 7);

    return 0;
}