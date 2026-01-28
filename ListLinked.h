#ifndef LISTLINKED_H
#define LISTLINKED_H
#include <ostream>
#include "Node.h"
#include "List.h"

template <typename T>
class ListLinked : public List<T> {
	private:
		Node<T>* first;  //Puntero a la cabeza de la lista
		int n; //Contador de elementos
	
	public:
		ListLinked();
		~ListLinked(); //Es muy importante, si no se podría sobrecargar la memoria
			       //
		T operator[](int pos);
		friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list){
			out << "[";
			Node<T>* current = list.first;
			while(current != nullptr){
				out << current->data;
				if (current->next != nullptr){
					out << ", ";
			}
			current = current->next;
		}
		out << "]";
		return out;
	}
	
	void insert(int pos, T e); //inserta en cualquier posición
	void append(T e);
	void prepend(T e);
	T remove(int pos); //elimina un nodo, un dato

	T get(int pos); //nos dice que dato contiene la posición que le hemos dado
	int search(T e);
	bool empty();
	int size();
};


template <typename T>
ListLinked<T>::ListLinked() {
    first = nullptr;
    n = 0;
}

template <typename T>
ListLinked<T>::~ListLinked() {
    Node<T>* current = first;
    while(current != nullptr){
        Node<T>* aux = current->next;
        delete current;
        current = aux;
    }
}

template <typename T>
void ListLinked<T>::insert(int pos, T e) {
    if(pos < 0 || pos > n){
        throw std::out_of_range("Invalid position");
    }
    
    if(pos == 0){
        first = new Node<T>(e, first);
    } else {
        Node<T>* prev = first;
        for(int i = 0; i < pos - 1; i++){
            prev = prev->next;
        }
        prev->next = new Node<T>(e, prev->next);
    }
    n++;
}

template <typename T>
void ListLinked<T>::append(T e) {
    insert(n, e);
}

template <typename T>
void ListLinked<T>::prepend(T e) {
    insert(0, e);
}

template <typename T>
T ListLinked<T>::remove(int pos) {
    if(pos < 0 || pos >= n){
        throw std::out_of_range("Invalid position");
    }
    
    T data;
    
    
    if(pos == 0){
        Node<T>* aux = first;
        data = aux->data;
        first = first->next;
        delete aux;
    } else {
        
	Node<T>* prev = first;
        for(int i = 0; i < pos - 1; i++){
            prev = prev->next;
        }
        Node<T>* toDelete = prev->next;
	data = toDelete->data;
        prev->next = toDelete->next;
        delete toDelete;
    }
    n--;
    return data;
}

template <typename T>
T ListLinked<T>::get(int pos) {
    if(pos < 0 || pos >= n){
        throw std::out_of_range("Invalid position");
    }
    
    Node<T>* current = first;
    for(int i = 0; i < pos; i++){
        current = current->next;
    }
    return current->data;
}

template <typename T>
T ListLinked<T>::operator[](int pos) {
    return get(pos);
}

template <typename T>
int ListLinked<T>::search(T e) {
    Node<T>* current = first;
    int pos = 0;
    while(current != nullptr){
        if(current->data == e){
            return pos;
        }
        current = current->next;
        pos++;
    }
    return -1; 
}

template <typename T>
bool ListLinked<T>::empty() {
    return n == 0;
}

template <typename T>
int ListLinked<T>::size() {
    return n;
}

#endif




























			
