#include <fstream>
#include <climits> 
#include <iostream>

using namespace std;


void Floyd (int size, float *C, float *A){
    int i, j, k;
    for (i=0; i<size; i++)
        for (j=0; j<size; j++){
            A[i*size+j] = C[i*size+j];
        }

    for (i=0; i<size; i++)
        A[i*size+i] = 0;
        
    for (k=0; k<size; k++){
        for (i=0; i<size; i++){
            for (j=0; j<size; j++){
                if ( A[i*size+k] + A[k*size+j] < A[i*size+j] ){ /* если путь через k короче */
                    A[i*size+j] = A[i*size+k] + A[k*size+j]; /* запоминаем длину пути */
                }
            }
        }
    }
}
 

int main(int argc, char *argv[]){

    //Открытие файла.
	int ar=1;
    if(argv[1] == NULL){
        char fileName[100];
        printf("Введите название файла c расширением .txt: ");
        scanf("%s", fileName);
        strcpy(*argv, fileName);
        ar = 0;
    }
    int size = 0; //к-во Вершин и ребер в графе.  
    int g;
    ifstream file(argv[ar]); 
    if(file){
        string str;
        while(getline(file,str)){
            size++;// считаете строки
        }
    }
    file.clear();
    file.seekg(0);

    float C[size][size]; //Инцииализиурем матрицу смежности из файла.

    //Заполняем матрицу смежности данными из файла.
    cout << "Матрица смежности графа: " << endl;
    for (int i=0; i<size; i++){
        for (int j=0; j<size; j++){
            file >> C[i][j];
            if (C[i][j] == 0){
                C[i][j] = INT_MAX;
                cout <<setw(5) << left << "oo" << " ";
            }
            else{
                cout <<setw(5) << left<< C[i][j] << " ";
            }
        }
        cout << endl;
    }

    float A[size][size];
    double min=10000, sum = 0, nameOfMin;
    int nullCounter=0, nullCounterMin = 10000, name;
      
    Floyd(size,(float*)C,(float*)A);
    cout << "\nМатрица кратчайших путей: " << endl;
    for (int i=0; i<size; i++){
        for (int j=0; j<size; j++){
            if(A[i][j] == INT_MAX){
                cout << setw(5) << left<<"оо" << ' ';
            }
            else{
                cout<<setw(5) << left<< A[i][j] << ' ';
            }
        }
        cout << endl;
    }

    for (int i=0; i<size; i++){
        for (int j=0; j<size; j++){
        if (j!=i && A[i][j]==0){ 
            nullCounter++;
        }
        sum+=A[i][j];
        }
        if (sum < min){
            min=sum;
            name = i;
        }
        sum = 0;
    }

    cout << "Лучше всего устроить Континентальный Купеческий Конгресс в стране №" << name+1 << endl;
    cout << "Расходы на пересичение из этой страны в остальные " << min << endl; 
    return 0;
}