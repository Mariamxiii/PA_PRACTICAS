#ifndef LISTARRAY_H
#define LISTARRAY_H
#include <ostream>
#include <stdexcept>
#include "Shape.h"
#include "List.h"

template <typename T>
class ListArray : public List<T> {
	private:
		T *arr;
		int max;
		int n;
		static const int MINSIZE;
		void resize(int new_size);	
	public:
		ListArray();
		~ListArray();
		T operator[] (int pos);
		friend std::ostream& operator<< (std::ostream &out, 
				const ListArray<T> &list){
			out << "[";
			for (int i = 0; i < list.n; i++){
				out << list.arr[i] << (i == list.n -1 ? "" : ", ");
			}
			out << "]";
			return out;
		}
		
		// Declaración de métodos heredados
		void insert(int pos, T e);
		void append(T e);
		void prepend(T e);
		T remove(int pos);
		T get(int pos);
		int search(T e);
		bool empty();
		int size();
};

// IMPLEMENTACIÓN A CONTINUACIÓN
template <typename T>
const int ListArray<T>::MINSIZE = 2;

template <typename T>
ListArray<T>::ListArray() {
    max = MINSIZE;
    n = 0;
    arr = new T[max];
}

template <typename T>
ListArray<T>::~ListArray() {
    delete[] arr;
}

template <typename T>
void ListArray<T>::resize(int new_size) {
    T* nuevo = new T[new_size];
    for (int i = 0; i < n; i++) {
        nuevo[i] = arr[i];
    }
    delete[] arr;
    arr = nuevo;
    max = new_size;
}

template <typename T>
void ListArray<T>::insert(int pos, T e) {
    if (pos < 0 || pos > n) {
        throw std::out_of_range("Invalid position");
    }
    
    if (n == max) {
        resize(max * 2);
    }
    
    for (int i = n; i > pos; i--) {
        arr[i] = arr[i - 1];
    }
    
    arr[pos] = e;
    n++;
}

template <typename T>
void ListArray<T>::append(T e) {
    insert(n, e);
}

template <typename T>
void ListArray<T>::prepend(T e) {
    insert(0, e);
}

template <typename T>
T ListArray<T>::remove(int pos) {
    if (pos < 0 || pos >= n) {
        throw std::out_of_range("Invalid position");
    }
    
    T removed = arr[pos];
    
    for (int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    
    n--;
    
    if (n < max / 4 && max > MINSIZE) {
        resize(max / 2);
    }
    
    return removed;
}

template <typename T>
T ListArray<T>::get(int pos) {
    if (pos < 0 || pos >= n) {
        throw std::out_of_range("Invalid position");
    }
    return arr[pos];
}

template <typename T>
T ListArray<T>::operator[](int pos) {
    return get(pos);
}

template <typename T>
int ListArray<T>::search(T e) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == e) {
            return i;
        }
    }
    return -1;
}

template <typename T>
bool ListArray<T>::empty() {
    return n == 0;
}

template <typename T>
int ListArray<T>::size() {
    return n;
}
#endif
