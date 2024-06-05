#include <iostream>
#include <fstream>
#include <istream>
#include <climits> 

using namespace std;


//Шаблонный класс vector.
template<typename Type>
class Vector{                   
	private:
  		Type* arr;										//Адрес вектора.
		int Size;                    					//Размер вектора.
  		int Capacity;              						//Кол-во памяти, выделенной под вектор.

	public:  
  		Vector();										//Конструктор копирования.
		Vector(int valueSize);            				//Конструктор с одним параметром.
		Vector(int valueSize, Type value); 				//Конструктор с 2 параметрами.
  		Vector(const Vector<Type>& v);  				//Конструктор копирования.
		~Vector();										//Деструктор.

		//Перегруженные операторы.
		Type& operator[](int index);            		//Оператор [].
  		Type& operator=(const Vector<Type>& v);    		//Оператор присваивания.     
  		Vector* operator ->(){return this;}        		//Оператор ->.     

		//Основные методы.
		int size(){return Size;}                     	//Возвращает размер вектора.
  		int getCapacity(){return Capacity;}        		//Возвращает информацию о том, сколько памяти выделено под вектор.
 		void pop(){Size--;}                    			//Удаление элемента.
  		void reserve(int n);                       		//Выделение дополнительной памяти для вектора.
		void resize(int n, const Type& value = Type()); //Изменение размера вектора.
  		void push_back(const Type& value);				//Добавление элемента в конец вектора.
		void clear();									//Отчиска вектора.

		typedef Type* iterator; 
  
		//Итераторы.
  		Vector<Type>::iterator begin(){return arr;}    	//Указывает на первый элемент вектора.
  		Vector<Type>::iterator end(){return arr+size();}//Указывает на последний элемент вектора.

};

//Описание методов.
template <typename Type>
Vector<Type>::Vector()
{
	arr = new Type[1];
    Size = 0;
    Capacity = 1;
}

template <typename Type>
Vector<Type>::Vector(int valueSize)
{
	Size = valueSize;
	Capacity = valueSize;
    arr = new Type[valueSize];
}

template <typename Type>
Vector<Type>::Vector(int valueSize, Type value)
{
	Size = valueSize;
	Capacity = valueSize;;
	arr = new Type[valueSize];
	for (int i = 0; i < Size; i++){
		arr[i] = value;
	}
}

template <typename Type>
Vector<Type>::Vector(const Vector<Type> &v)
{
	Size = v.Size;
	Capacity = v.Capacity;
    arr = new Type[Size];
    for (int i = 0; i < Size; i++){
      	arr[i] = v.arr[i];
    }
}

template <typename Type>
Vector<Type>::~Vector()
{
	clear();
}

template <typename Type>
Type &Vector<Type>::operator[](int index)
{
    if (index < 0 || index > Capacity){
		cout << "Error: Index is out of range" << endl;
		exit(0);
	}
	return arr[index];
}

template <typename Type>
Type &Vector<Type>::operator =(const Vector<Type>& v)
{
    Size = v.Size;
    Capacity = v.Capacity;
    arr = new Type[Size];
    for (int i = 0; i < size(); i++){
      arr[i] = v.arr[i];
    }
    return *this;
}

template <typename Type>
void Vector<Type>::reserve(int n)
{
	if (n <= Capacity){return;}

    Type* newArr = new Type[n];
    for (int i = 0; i < Size; i++) {
      	newArr[i] = arr[i];
    }
	
    delete[] arr;
    arr = newArr;
    Capacity = n;
}

template <typename Type>
void Vector<Type>::resize(int n, const Type &value)
{
	if (n > Capacity) reserve(n);
    for (int i = Size; i < n; i++) {
      	arr[i] = value;
    }

    if (n < Size) {
      	Size = n;
    }
}

template <typename Type>
void Vector<Type>::push_back(const Type &value)
{
	if (Capacity == Size){              //если выделенная память равняется размеру массива,
      	reserve(2*Size);                  //выделяется дополнительная память 
    }
    arr[Size] = value;
    ++Size;
}

template <typename Type>
void Vector<Type>::clear()
{
	Size = 0;
	Capacity = 0; 
	arr = NULL; 
	delete arr;
}


struct edge{                        //ребро графа
  	int to,weight;                  //направление ребра и его вес
};  


Vector<int> dijkstra(Vector<Vector<edge>> &graph, int start){
  	Vector<int> dist(graph.size(),INT_MAX);
  
  	dist[start] = 0;
	
	Vector<int> visited(graph.size(),0);      //матрица посещенных вершин

	for(int i=0;i<graph.size();i++){
		int nearest = -1;
		for (int v = 0; v<graph.size();v++){
			if (visited[v]==0 && (nearest==-1 || (dist[nearest]>dist[v]))){
				nearest = v;
			}
		}
		visited[nearest] = 1;
		for(auto it = graph[nearest].begin(); it != graph[nearest].end(); ++it){
			auto& to = it->to;
			auto& weight = it->weight;
			if (dist[to]>dist[nearest]+weight){
				dist[to] = dist[nearest]+weight;
			}
		}
	}
	
	return dist;
}


int main(int argc, char *argv[]){

	int startNode, endNode, weight; 	//Начальная вершина, конечная вершина, вес ребра.
	int min = INT_MAX, sum = 0, name;
	int nodes, edges;         			//кол-во вершин и кол-во ребер в графе
  
	//Открытие файла.
	int ar=1;
    if (argv[1] == NULL){
        char fileName[100];
        printf("Введите название файла c расширением .txt: ");
        scanf("%s", fileName);
        strcpy(*argv, fileName);
        ar = 0;
    }
  
  	ifstream file(argv[ar]);
  
	if	(!file.is_open()){
		cout << "Ошибка открытия файла!" << endl;
		cout << "Завершение работы программы...";
		exit(0);                         
	}

	//Подсчет количества вершин и ребер графа.
    if(file)
    {
        string str;
	 	char last_node; 
        while(getline(file,str) )
        {
			if(str[0] != last_node){
				last_node = str[0];
				nodes++;
			}
            edges++;
        }
    }
    file.clear();
    file.seekg(0);

	//Заполнение вектора данными из файла.
	Vector<Vector<edge>> graph(nodes);
	for (int i=0;i<edges;i++){
		file >> startNode >> endNode >> weight;
		graph[startNode].push_back({endNode,weight});
		startNode=endNode=weight=0;
	}
	
	//Алгоритм дейкстры.
	cout << "Матрица кратчайших путей: " << endl;
	for (int i = 0;i<nodes;i++){
		cout << "X" <<i+1<< " ";
		Vector<int> shortestPath = dijkstra(graph,i);
		for (auto val:shortestPath){
			if (val!=INT_MAX){
				cout << setw(2)<< val << ' ';
				sum+=val;
			} 
			else cout << "none ";
		}
		if (sum<min){
			min = sum;
			name = i;
		}
		sum = 0;
		cout << "\n";
	}

	cout << "Лучше всего устроить Континентальный Купеческий Конгресс в стране №" << name+1 << endl;
	cout << "Расходы на пересичение из этой страны в остальные " << min << endl; 
	return 0;
}

