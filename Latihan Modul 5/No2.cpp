#include <iostream>
using namespace std;

//fungsi untuk menerima parameter x y z passing by reference
void opMate(int *x, int y, int *z){
    int n = 1; // inisialisasi variable n
    for(int i = n; i <= y; i++){//logika foor loop dengan batas y
        *x += i * i; // menjumlahkan nilai dari x dengan hasil i x i (kuadrat)
        
        *z *= 2 * i - 1; //mengalikan nilai dari z dengan hasil 2 x i - 1
    }
    //output
    cout << "Hasil x : " << *x << endl;
    cout << "Hasil z : " << *z << endl;
}


int main()
{
    //deklarasi dan inisialisasi variable x, y, z
    int x = 0, y, z = 1;
    
    cout << "Input : ";//output
    cin >> y;//input
    
    opMate(&x, y, &z);//memanggil fungsi opMate dengan isi parameter x, y, z by reference
}