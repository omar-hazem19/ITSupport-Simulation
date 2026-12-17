#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
using namespace std;

template <typename T>
class Node {
    public:
    T data;
    Node<T>* next;
    Node(T v , Node<T>* p = nullptr){ // Constructor
        data = v;
        next = p;
    }
};

template <typename T>
class Queue {
    protected: //for the child
    Node<T>* front = nullptr;
    Node<T>* rear = nullptr;
    int count = 0; // Instead of iterate through the entire list each time 

    public:
    virtual void enqueue(T x){ // Child can change it
        Node<T>* n = new Node<T>(x);
        if (front == nullptr){
            front = rear = n;
        }
        else{
            rear->next = n;
            rear = n;
        }
        count = count + 1;
    }

    bool dequeue(T& out){ // Instead of -10000
        if (front == nullptr){
            return false;
        }
        Node<T>* old = front;
        out = old->data;
        front = front->next;
        if (front == nullptr){
            rear = nullptr;
        }
        delete old;
        count = count - 1;
        return true;
    }

    bool peek (T& out)const{
        if (front == nullptr){
            return false;
        }
        out = front->data;
        return true;
    }

    bool isEmpty ()const{
        return front == nullptr;
    }

    int getCount ()const{
        return count;
    }

    bool getEntry(int pos , T& out)const{
        if (pos < 1 || pos > count){
            return false;
        }
        Node<T>* cur = front;
        for (int i = 1 ; i < pos ; i = i + 1){
            cur = cur->next;
        }
        out = cur->data;
        return true;
    }

    virtual ~Queue(){ //Virtual to work both destructor (parent and child)
        while (front != nullptr){
            Node<T>* old = front;
            front = front->next;
            delete old;
        }
    }
};

template <typename T>
class PriQueue : public Queue<T> {
    protected: // childs only
    virtual bool isHigher(T a , T b) = 0; // to can't create direct object
    public:
    void enqueue(T item) override{ // to connect it with the parent
        Node<T>* n = new Node<T>(item);
        if (this->front == nullptr){ //(this) to see the inherited members
            this->front = this->rear = n;
        }
        else if (isHigher(item , this->front->data)){
            n->next = this->front;
            this->front = n;
        }
        else{
            Node<T>* cur = this->front;
            while (cur->next != nullptr && 
                   !isHigher(item , cur->next->data)){
                cur = cur->next;
            }
            n->next = cur->next;
            cur->next = n;
            if (n->next == nullptr){
                this->rear = n;
            }
        }
        this->count = this->count + 1;
    }
};

#endif