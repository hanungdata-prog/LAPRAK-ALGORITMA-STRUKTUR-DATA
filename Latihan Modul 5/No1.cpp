#include <iostream>
using namespace std;

//fungsi untuk menerima parameter x dan y
void ganjil(int *x, int y){
    int i = 0; //pembatas dan penambah variable x
    while(i <= y){ //logika untuk menentukan batas i
        if(i % 2 != 0){ //logika untuk menentukan nilai ganjil dari i
            *x += i; // menambah variable x menggunakan i ganjil
        }
        i++;//increment variable i
    }
    cout << *x;//menampilkan output hasil
}


int main()
{
    int x = 0, y;//inisialisasi dan deklarasi
    
    cout << "Input : ";//input
    cin >> y;//memasukkan input ke variable y
    
    ganjil(&x, y);//memasukkan nilai ke fungsi ganjil
    
}