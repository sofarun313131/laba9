#include <cstring>
#include <iostream>
using namespace std;

//создаёт копию строки
char* CopyString(const char* str){
    int len = 0;
    while (str[len] != '\0')
        len++;
    char* result = new char[len + 1];
    memcpy(result, str, len);
    result[len] = '\0';
    return result;
}

//соединяет две строки в одну новую строку
char* ConcatinateStrings(const char* a, const char* b){
    int lenA = 0;
    while (a[lenA] != '\0')
        lenA++;
    int lenB = 0;
    while (b[lenB] != '\0')
        lenB++;
    char* result = new char[lenA + lenB + 1];
    memcpy(result, a, lenA);
    memcpy(result + lenA, b, lenB);
    result[lenA + lenB] = '\0';
    return result;
}
int main(){
    char* a = CopyString("plus ");
    char* b = CopyString("ultra!");
    char* c = ConcatinateStrings(a, b);
    cout<<c;
    delete[] a;
    delete[] b;
    delete[] c;
    return 0;
}
