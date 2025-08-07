#pragma once
#include <iostream>
//#include "Sorting.h"
using namespace std;
template<typename Temp>
class VectorArray {
private:
    Temp* arr;
    int size;
    
public:
    VectorArray() {
        size = 0;
        arr = nullptr;
    }
    void show() {
        for (int i = 0; i <= size-1; i++)
            cout<<arr[i] << " ";
        cout << endl;
    }
    void push_back(Temp newRow) {
        Temp* ptr = new Temp[size + 1];
        for (int i = 0; i < size; i++) {
            ptr[i] = move(arr[i]);  //  move existing elements
        }
        ptr[size] = move(newRow);   //  move the new element
        delete[] arr;
        arr = ptr;
        size++;
    }
    //void push_back(Temp&& newRow) { // move version
    //    Temp* ptr = new Temp[size + 1];

    //    for (int i = 0; i < size; i++) {
    //        ptr[i] = std::move(arr[i]);
    //    }
    //    ptr[size] = std::move(newRow); // move here

    //    delete[] arr;
    //    arr = ptr;
    //    size++;
    //}


    void pop_back() {
        if (size > 0)
            size--;
        else
            cout << "Vector is already empty\n";
    }

    int getsize() {
        return size;
    }
    void resize(int val) {
        if (val < 0) {
            cout << "\nInvalid size";
            return;
        }
        if (val > size) {
            Temp* ptr = new Temp[val];

            for (int i = 0; i < size; i++)
                ptr[i] = arr[i];
            for (int i = size; i < val; i++) {
                ptr[i] = 0;
            }
            delete[] arr;
            arr = ptr;

            size=val;
        }
        else if (val < size) {
            Temp* ptr = new Temp[val];
            /*while (size != val) {
                remove(size);
            }*/
            for (int i = 0; i < val; i++)
                ptr[i] = arr[i];
            delete[] arr; 
            arr = ptr;
            size = val;

        }
        else if (val == 0) {
            clear(); 
        }
    }
    void erase(int index) {
        if (index < 1 || index > size) {
            cout << "\nInvalid index." << endl;
            return ;
        }
        for (int i=index-1;i<size;i++)
            arr[i] = arr[i+1];
        size--;


        //arr = ptr; size--;
    }
    void erase(int first,int last) {
        if (first >= last || first<1 || last>size) {
            cout << "\nInvalid index." << endl;
            return;
        }
        for (int i = first - 1; i < last; i++) {
            erase(first);
        }


        //arr = ptr; size--;
    }
    /*void clear() {
        int temp = getsize();
        if (temp == 0) {
            cout << "\nAlready empty" << endl; return;
        }
        for (int i = 0; i < temp; i++) {
            erase(1);
        }
    }*/
    void clear() {
        delete[] arr;
        arr = nullptr;
        size = 0;
    }

    
    void insert(Temp val,int index) {
        if (index < 1 || index > size) {
            cout << "\nInvalid index." << endl;
            return;
        }

        Temp* ptr = new Temp[size + 1];
        for (int i = 0; i < index-1; i++) {
            ptr[i] = arr[i];
        }

        ptr[index-1] = val;
        for (int i = size ; i > index-1; i--)
            ptr[i] = arr[i - 1];
        delete[] arr;


        arr = ptr; size++;
    }
    void insert(Temp val, int first, int last) {
        if (first>=last ||first<1 ||last>size) {
            cout << "\nInvalid index." << endl;
            return;
        }
        for(int i=first-1;i<last;i++)
            insert(val, first);
        
    }void assign(Temp val,int index) {
        if (index < 1 || index > size) {
            cout << "\nInvalid index." << endl;
            return;
        }
        arr[index-1] = val;
    }
    void assign(Temp val, int first,int last) {
        if (first >= last || first<1 || last>size) {
            cout << "\nInvalid index." << endl;
            return;
        }
        for (int i = first - 1; i < last; i++)
            assign(val,i);
    }
    Temp& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds in VectorArray");
        }
        return arr[index];
    }

    const Temp& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds in VectorArray");
        }
        return arr[index];
    }

    int find(Temp cal) {
        
        for( int i = 0;i<size;i++)
            if (arr[i] == cal) {
                cout << "\nFound element " << cal << " at index: " << i + 1 << endl;
                return i+1;
            }
        cout << "\nNot found"; return -1;
    }
    ~VectorArray() {
        if (arr)
        delete[] arr;// Once this is deleted, ptr (which was created locally) is also deleted as it references to the newly created pointer
       
    }
};

