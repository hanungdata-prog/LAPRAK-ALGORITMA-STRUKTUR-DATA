#include <iostream>
using namespace std;


int main()
{
    int n; //deklarasi variable n
    cout << "Masukkan jumlah elemen : ";
    cin >> n; //input variable n
    
    int arr[n]; //deklarasi array dengan elemen n
    int *ptr = arr; //menggunakan pointer untuk menunjuk array
    
    //input isi array
    for(int i = 0; i < n; i++){
        cin >> *(ptr + i); //memasukkan nilai ke array index 0 ... n
    }
    cout << endl;
    //array sebelum dibalik
    cout << "Array sebelum dibalik : ";
    for(int i = n - 1; i >= 0; i--){
        cout << *(ptr + i) << " ";//ouput nilai array index 0 ... n
    }
    cout << endl;
    //array sesudah dibalik
    cout << "Array sesudah dibalik : ";
    for(int i = n - 1; i >= 0; i--){
        cout << *(ptr + i) << " ";//output nilai array terbalik index 0 ... n
    }
}