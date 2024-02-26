#include <iostream>
#include <string>
using namespace std;



//Шаблон, чтобы использовать большое количество типа данных.
template<typename _Type>
class List
{
    public: 
        //Конструктор пустого списка.
        List();
        ~List();

        void push_back(_Type data);
        int GetSize() {return size;}
        void pop_front();
        void clear();
        void push_front(_Type data);
        void insert(_Type value, int index);
        void pop_back();
        void removeAt(int index);
        _Type & operator[](const int index);

    private:

        template<typename Type_>
        class Node
        {
            public:
                Node *pNext;
                Type_ data;
            
            Node(Type_ data = Type_(), Node *pNext= nullptr){
                this -> data = data;
                this -> pNext = pNext;
            }
            
        };
    
    int size;
    Node <_Type> *head;

};

template <typename _Type>
List<_Type>::List()
{
    size = 0;
    head = nullptr;
}


//При вызове деструктора автоматическое удаление списка и чистка памяти.
template <typename _Type>
List<_Type>::~List()
{
    clear();
}

//Добавление элемента в конец списка.
template <typename _Type>
void List<_Type>::push_back(_Type data)
{
    //Если список пустой.
    if (head == nullptr){
        head = new Node <_Type>(data);
    }
    //Если список не пустой и имеет элемент.
    else{
        Node<_Type> *current = this -> head;
        while(current -> pNext != nullptr)
        {
            current = current -> pNext;
        }
        current -> pNext = new Node<_Type>(data);

    }

    size++;
}

//Удаление первого элемента списка.
template <typename _Type>
void List<_Type>::pop_front()
{
    //Запоминаем бывший 1 элемент.
    Node<_Type> *temp = head;
    head = head -> pNext;
    //Чистим память первого элемента.
    delete temp;
    size--;

}

//Удаление всего списка.
template <typename _Type>
void List<_Type>::clear()
{
    while(size){
        pop_front();
    }
}


//Добавление элемента в начало списка.
template <typename _Type>
void List<_Type>::push_front(_Type data)
{
    head = new Node<_Type>(data, head);
    size++;
}

//Добавление элемента по индексу в списке.
template <typename _Type>
void List<_Type>::insert(_Type value, int index)
{

    //Если список пуст, или первый элемент списка.
    if(index == 0){
        push_front(value);
    }
    else{
        Node<_Type> *previous = this -> head;
    
        for(int i = 0; i < index - 1; i++){
            previous = previous -> pNext;
        }
        Node <_Type>*newNode  = new Node<_Type>(value,previous -> pNext);
        previous -> pNext = newNode;

        size++;
    }
    
}


//Удаление элемента по индексу в списке.
template <typename _Type>
void List<_Type>::removeAt(int index)
{
    if(index == 0){
        pop_front();
    }
    else{
        Node<_Type> *previous = this -> head;
    
        for(int i = 0; i < index - 1; i++){
            previous = previous -> pNext;
        }
        Node <_Type>*toDel = previous -> pNext;
        previous -> pNext = toDel -> pNext;

        delete toDel;
        size--;
    }
}

//Удаление последнего элемента списка.
template <typename _Type>
void List<_Type>::pop_back()
{
    removeAt(size-1);
}

// Поиск элемента по индексу.
template <typename _Type>
_Type &List<_Type>::operator[](const int index)
{
    
    int counter = 0;
    Node <_Type> *current = this -> head;

    while(current != nullptr){
        if(counter == index)
        {
            return current -> data;
        }
        current = current->pNext;
        counter++;
    }
}

int main(){
    setlocale(LC_ALL, "RU");

    List<int> lst;
    //Добавление элемента в список.
    lst.push_back(5);
    lst.push_back(10);
    lst.push_back(20);

    //Добавление элемента в начало списка.
        //lst.push_front(1);

    //удаление всего списка.
        //lst.clear();
    
    //Удаление первого элемента спика.
        //lst.pop_front();

    //Добавление элемента в список по индексу.
        //lst.insert(99,1);

    //Удаление элемента в списке по индексу.
        //lst.removeAt(1);

    //Удаление последнего элемента в списке.
        //lst.pop_back();
        
    //Вывод односвязаного списка.
    for(int i = 0; i< lst.GetSize();i++){
        //При помощи перегруженной операции скобочек [], аналогично массиву.
        cout << lst[i]<<endl;
    }



    return 0;
}

