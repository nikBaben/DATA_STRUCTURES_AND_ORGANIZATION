#include <iostream>
#include <string> 
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cstdlib>
using namespace std;


//Дэк.
template<typename Type>
class Deque {
    struct node{
        node* next, *prev;
        Type value;
        node(const Type& v):next(NULL), prev(NULL), value(v){}
    };

    private:
    node*  head, *tail;
    size_t size;

    public:
    Deque(void):head(NULL), tail(NULL), size(0){}
    ~Deque(){ clear(); }
 
    Deque(const Deque&);
    Deque& operator = (const Deque&);

    //добавить в начало дека.
    void add_left(const Type& v){
        node* p = new node(v);
        if(head == NULL)
            head = tail = p;
        else {
            p->next = head;
            head->prev = p;
            head = p;
        }
        ++size;
    }
 

    //добавить в конец дека.
    void add_rigth(const Type& v){
        node* p = new node(v);
        if(head == NULL)
            head = tail = p;
        else {
            p->prev = tail;
            tail->next = p;
            tail = p;
        }
        ++size;
    }
 
    //удаление левого элемента.
    void pop_left(void){
        node* t;
        if(head != NULL){
            t  = head;
            head = head->next;
            delete t;
            if(head == NULL)
                tail = NULL;
            else
                head->prev = NULL;
            --size;
        }
    }
 
    //удаление правого элемента.
    void pop_rigth(void){
        node* t;
        if(tail != NULL){
            t  = tail;
            tail = tail->prev;
            delete t;
            if(tail == NULL)
                head = NULL;
            else
                tail->next = NULL;
            --size;
        }
    }
 
    //удаление всех элементов.
    void clear(void){
        node* t;
        while(head != NULL){
            t  = head;
            head = head->next;
            delete t;
        }
        tail  = NULL;
        size = 0;
    }
    
    //Самый левый элемент.
    Type& left(void)  { return head->value; }
    //Самый правый элемент.
    Type& right(void)   { return tail->value; }
    //Вывод всех элементов.
    void printDeque(void) { 
        if(head != NULL){
            node *temp_head = head;
            for(int i =0;i<size;i++){
                cout << left() << " ";
                head = head->next;
            }
            head = temp_head;
            cout << endl;
        }
        else{
            cout << "Дэк пуст" << endl;
        }

    }
    const   Type& left(void) const { return head->value;}
    const   Type& right(void)  const { return tail->value;}
    bool    empty(void) const { return (head == NULL); }
    size_t  sizeDeque(void)  const { return size;}
};





//Вспомогательный список.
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


//Функция поедания блинов.
int eat(Deque<string> &pancake, int maxi,int side){
    if(side){
        if((pancake.sizeDeque() >0) && (maxi > 0)){
        cout << "Внук съел блин с рисунком: " << pancake.left()<< endl;
        pancake.pop_left(); 
        maxi-=1;
        }
    }
    else{
        if((pancake.sizeDeque() >0) && (maxi > 0)){
        cout << "Внук съел блин с рисунком: " << pancake.right()<< endl;
        pancake.pop_rigth(); 
        maxi-=1;
        }
    }
    return maxi;
}

//Функция приготовления блинов.
void add_pancake(Deque<string> &pancake, List <string> &artpancake,int maxi,int randNum,int side){
    if(side){
        if((pancake.sizeDeque() < 50)){
        pancake.add_left(artpancake[randNum]);
        cout << "бабушка испекла блин: "<< pancake.left() <<"\n" <<endl;
        }
    }
    else{
        if((pancake.sizeDeque() < 50)){
        pancake.add_rigth(artpancake[randNum]);
        cout << "бабушка испекла блин: "<< pancake.right() <<"\n" <<endl;
        }
    }

}


int main(){

    int grandsons;              //Кол-во внуков.
    List <string> artpancakes;  //Список с возможнымии рисунками блинов.
    List <int> max_eat;         //Список сколько блинов хочет съесть каждый внук.

    //Заполнение списка возмодными рисунками.
    artpancakes.push_back("цветочек");
    artpancakes.push_back("котенок");
    artpancakes.push_back("грибочек");

    cout << "\nВведите количество внуков у бабушки: ";
    cin >> grandsons;

    //Для генерации случайных чисел.
    srand(time(NULL));
    

    /*Заполенение дэка блинами, которые испекла бабушка.
    Заполенение списка кто сколько блинов хочет съесть.
    */
    int randNum;
    Deque <string> pancakes; //Дэк с блинами.
    for(int i = 0; i < 25; i++){
        randNum = rand() % (2 - 0 + 1) + 0;
        pancakes.add_rigth(artpancakes[randNum]);
        if(i < grandsons){
            int max;
            max = rand() % (15 - 8 + 1) + 8;
            max_eat.push_back(max);
            cout << "Внук "<< i+1 << " хочет съесть "<< max << " блинов"<< endl;
        }
    }

    cout << "\nБабушка испекла 25 блинов:\n(правый край самый последний испеченный блин)"<<endl;
    pancakes.printDeque();
    cout << endl;
    int i = 0;


    //Основной алгоритм программы.
    cout << "Внуки пришли к столу" << endl;
    while((pancakes.sizeDeque() >0 )&& (i < grandsons) && (pancakes.sizeDeque() < 50)){
        int maxi = max_eat[i];
        while((maxi > 0) && (pancakes.sizeDeque() > 0)&& (pancakes.sizeDeque() < 50)){
            randNum = rand() % (2 - 0 + 1) + 0;
            maxi = eat(pancakes, maxi,1);
            maxi = eat(pancakes, maxi,1);
            add_pancake(pancakes,artpancakes,maxi,randNum,1);
            maxi = eat(pancakes, maxi,0);
            maxi = eat(pancakes, maxi,0);
            add_pancake(pancakes,artpancakes,maxi,randNum,0);          
        }
        if(maxi == 0){
            cout << "Внук " << i+1 << " Полностью наелся" << endl; 
        }
        else{
            cout << "Внуку " << i+1 << " Не хватило блинов, он съел " << max_eat[i] - maxi << endl;
        }
        i+=1;
    }

    if(i != grandsons){
        cout << "Внукам не хватило блинов" << endl;
    }
    if( pancakes.sizeDeque() < 0){
        cout<<"Блинов не осталось(" << endl;
    }
    else{
        cout << "Осталось " <<pancakes.sizeDeque()<< " блинов" << endl;
    }
    return 0;
}