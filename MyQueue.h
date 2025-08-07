// MyQueue.h
#pragma once
#include <functional>
#include <mutex>
#include <condition_variable>

class Node {
public:
    std::function<void()> func;
    int priority;
    Node* next;

    Node(std::function<void()> f, int d) : func(f), priority(d), next(nullptr) {}
};

class MyQueue {
private:
    Node* front, * rear;
    bool done = false;

public:
    MyQueue() : front(nullptr), rear(nullptr) {}

    void Enqueue(std::function<void()> f, int prio);
    std::function<void()> Dequeue();
    bool isEmpty();
    void markedDone();

    ~MyQueue();
};

extern std::mutex mtx;
extern std::condition_variable cv;
extern MyQueue q;
