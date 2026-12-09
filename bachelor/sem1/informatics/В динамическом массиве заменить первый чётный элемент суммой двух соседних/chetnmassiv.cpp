#include <iostream>
using namespace std;

int main() {
    cout <<"Введите количество элементов массива: ";
    int n;
    int a[n];
    cin >> n;
    for (int i = 0; i<n;i++){
        cout <<"Введите элемент массива: ";
        cin >> a[i];
    }
    for (int i = 0; i<n; i++){
        if (a[i]%2==0){
            if (i==0 || i==n-1){
                a[i]=0;
            }
            else{
                a[i]=a[i-1]+a[i+1];
            }
        }
    }
    for (int i = 0; i<n; i++){
        cout << a[i] << " ";
    }
    return 0;
}