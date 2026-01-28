#ifndef LIST_H
#define LIST_H

#include <stdexcept>

template <typename T>
class List {
private:
    struct Node {
        T data;
        Node* next;
        Node(T d, Node* n = nullptr) : data(d), next(n) {}
    };

    Node* head;
    int count;

public:
    List() : head(nullptr), count(0) {}

    ~List() {
        while (!empty()) {
            remove(0);
        }
    }

    bool empty() {
        return count == 0;
    }

    int size() {
        return count;
    }

    void prepend(T e) {
        head = new Node(e, head);
        count++;
    }

    void append(T e) {
        if (empty()) {
            prepend(e);
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = new Node(e);
        count++;
    }

    void insert(int pos, T e) {
        if (pos < 0 || pos > count)
            throw std::out_of_range("insert: posición inválida");

        if (pos == 0) {
            prepend(e);
            return;
        }

        Node* curr = head;
        for (int i = 0; i < pos - 1; i++) {
            curr = curr->next;
        }

        curr->next = new Node(e, curr->next);
        count++;
    }

    T remove(int pos) {
        if (pos < 0 || pos >= count)
            throw std::out_of_range("remove: posición inválida");

        Node* toDelete;

        if (pos == 0) {
            toDelete = head;
            head = head->next;
        } else {
            Node* curr = head;
            for (int i = 0; i < pos - 1; i++) {
                curr = curr->next;
            }
            toDelete = curr->next;
            curr->next = toDelete->next;
        }

        T value = toDelete->data;
        delete toDelete;
        count--;
        return value;
    }

    T get(int pos) {
        if (pos < 0 || pos >= count)
            throw std::out_of_range("get: posición inválida");

        Node* curr = head;
        for (int i = 0; i < pos; i++) {
            curr = curr->next;
        }
        return curr->data;
    }

    int search(T e) {
        Node* curr = head;
        int index = 0;

        while (curr != nullptr) {
            if (curr->data == e)
                return index;
            curr = curr->next;
            index++;
        }
        return -1;
    }
};

#endif

