#include <iostream>
#include <string> 
#include <vector>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cstdlib>
using namespace std;



template<typename T>
class tdeque {
    struct node {
        node* next, *prev;
        T val;
        node(const T& v):next(NULL), prev(NULL), val(v){}
    };
private:
    node*  hd, *tl;
    size_t cnt;
public:
    tdeque(void):hd(NULL), tl(NULL), cnt(0){}
    ~tdeque(){ clear(); }
    //Конструктор перемещения.
    tdeque(tdeque&& other) {
        hd = other.hd;
        tl = other.tl;
        cnt = other.cnt;
        other.hd = other.tl = other.cnt = 0;
    }
    tdeque(const tdeque&);
    tdeque& operator = (const tdeque&);

    //добавить в начало дека
    void add_left(const T& v){
        node* p = new node(v);
        if(hd == NULL)
            hd = tl = p;
        else {
            p->next  = hd;
            hd->prev = p;
            hd = p;
        }
        ++cnt;
    }
 
    //добавить в конец дека
    void add_rigth(const T& v){
        node* p = new node(v);
        if(hd == NULL)
            hd = tl = p;
        else {
            p->prev  = tl;
            tl->next = p;
            tl = p;
        }
        ++cnt;
    }
 
    //удаление первого элемента
    void pop_front(void){
        node* t;
        if(hd != NULL){
            t  = hd;
            hd = hd->next;
            delete t;
            if(hd == NULL)
                tl = NULL;
            else
                hd->prev = NULL;
            --cnt;
        }
    }
 
    //удаление последнего элемента
    void pop_back(void){
        node* t;
        if(tl != NULL){
            t  = tl;
            tl = tl->prev;
            delete t;
            if(tl == NULL)
                hd = NULL;
            else
                tl->next = NULL;
            --cnt;
        }
    }
 
    //удаление всех
    void clear(void){
        node* t;
        while(hd != NULL){
            t  = hd;
            hd = hd->next;
            delete t;
        }
        tl  = NULL;
        cnt = 0;
    }
 

    T& front(void) { return hd->val; }
    T& back(void)  { return tl->val; }
    void printstack(void) { 
        if(hd != NULL){
            node *temp_head = hd ;
            for(int i =0;i<cnt;i++){
                cout << front() << " ";
                hd = hd->next;
            };
            hd = temp_head;
            cout << endl;
        }
        else{
            cout << "Дэк пуст" << endl;
        }

    }
    const T& front(void) const { return hd->val; }
    const T& back(void)  const { return tl->val; }
    bool   empty(void) const { return (hd == NULL); }
    size_t size(void)  const { return cnt; }
};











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




int main(){


    int grandsons;
    List <string> artpancakes; 
    List <int> max_eat;

    artpancakes.push_back("цветочек");
    artpancakes.push_back("котенок");
    artpancakes.push_back("грибочек");

    cout << "\nВведите количество внуков у бабушки: ";
    cin >> grandsons;

    srand(time(NULL));
    

    int randNum;
    tdeque <string> pancakes;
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
    pancakes.printstack();
    cout << endl;
    int i = 0;
    cout << "Внуки пришли к столу" << endl;
    while((pancakes.size() >0 )&& (i < grandsons) && (pancakes.size() < 50)){
        int maxi = max_eat[i];
        while((maxi > 0) && (pancakes.size() > 0)){
            randNum = rand() % (2 - 0 + 1) + 0;
            if((pancakes.size() >0) && (maxi > 0)){
                cout << "Внук съел блин с рисунком: " << pancakes.front()<< endl;
                pancakes.pop_front(); 
                maxi-=1;
            }
            if((pancakes.size() > 0) && (maxi > 0)){
                cout << "Внук съел блин с рисунком: " << pancakes.front()<< endl;
                pancakes.pop_front();
                cout << endl;
                maxi-=1;
            }
            if((pancakes.size() < 50)  && (maxi > 0))
            {
                pancakes.add_left(artpancakes[randNum]);
                cout << "бабушка испекла блин: "<< pancakes.front() <<"\n" <<endl;
            }

            if((pancakes.size() >0 ) && (maxi > 0)){
                cout << "Внук съел блин с рисунком: " << pancakes.back()<< endl;;
                pancakes.pop_back();
                maxi -=1;
            }
            if((pancakes.size() >0 ) && (maxi > 0)){
                cout << "Внук съел блин с рисунком: " << pancakes.back()<< endl;;
                pancakes.pop_back();
                maxi -=1;
            }
            if((pancakes.size() < 50) && (maxi > 0))
            {
                pancakes.add_rigth(artpancakes[randNum]);
                cout << "\nБабушка испекла блин: "<< pancakes.back() << "\n"<<endl;
            }

           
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
    if( pancakes.size() < 0){
        cout<<"Блинов не осталось(" << endl;
    }
    else{
        cout << "Осталось " <<pancakes.size()<< " блинов" << endl;
    }
    return 0;
}