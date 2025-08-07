#include "MyQueue.h"

std::mutex mtx;
std::condition_variable cv;
MyQueue q;

void MyQueue::Enqueue(std::function<void()> f, int prio) {
    std::unique_lock<std::mutex> lock(mtx);
    Node* newNode = new Node(f, prio);
    if (!front || prio < front->priority) {
        newNode->next = front;
        front = newNode;
        if (!rear) rear = newNode;
    }
    else {
        Node* current = front;
        while (current->next && current->next->priority <= prio) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        if (!newNode->next) rear = newNode;
    }
    cv.notify_one();
}

std::function<void()> MyQueue::Dequeue() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return done || front != nullptr; });
    if (!front) return nullptr;
    Node* temp = front;
    auto fun = temp->func;
    front = front->next;
    if (!front) rear = nullptr;
    delete temp;
    return fun;
}

bool MyQueue::isEmpty() {
    std::unique_lock<std::mutex> lock(mtx);
    return front == nullptr;
}

void MyQueue::markedDone() {
    std::unique_lock<std::mutex> lock(mtx);
    done = true;
    cv.notify_all();
}

MyQueue::~MyQueue() {
    while (front) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
}
