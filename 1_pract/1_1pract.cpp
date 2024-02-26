#include <iostream>
#include <string>
#include<fstream>

using namespace std;




int main(int argc, char *argv[]){
    setlocale(LC_ALL, "RU");

    int user;
    int n = 1;
    
    if(argv[1] == NULL){
        char file_name[100];
        cout << "Файл не обнаружен\nЧтобы продолжить работу введите название файла с раширением .bin"<<endl;
        cin >> file_name;
        strcpy(*argv,file_name);
        n = 0;
    }

    while(user != 7){
        system("clear");
        cout << "1 - Создать файл." << endl;
        cout << "2 - Просмотреть файл." << endl;
        cout << "3 - Добавить запись в файл." << endl;
        cout << "4 - Удалить запись в файле." << endl;
        cout << "5 - Поиск в файле." << endl;
        cout << "7 - Выход." << endl;
        cin >> user;

        switch(user){
            case 1:
                //create_binary_file(argv[n]);break;
        }

    }

    return 0;
}