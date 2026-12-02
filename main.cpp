//шукає в рядку підрядок "***" і замінює його на "!!"
#include <iostream>
#include <cstdio>
using namespace std;

bool Find(FILE* file);

#ifndef UNIT_TEST
int main(){
    FILE* file = fopen("t.txt", "r"); //відкриває файл для читання

    if(Find(file) == true){
        cout << "*** знайдені" << endl;
    }else{
        cout << "*** НЕ знайдені" << endl;
    }

    fclose(file); //закриває файл після завершення роботи

    return 0;
}
#endif

bool Find(FILE* file){
    int c1, c2, c3;

    c1 = fgetc(file); //читає символи з файлу
    c2 = fgetc(file);
    c3 = fgetc(file);

    while (c3 != EOF){
        if(c1 == '*' && c2 == '*' && c3 == '*'){
            return true;
        }

        c1 = c2;
        c2 = c3;
        c3 = fgetc(file);
    }

    return false;
}