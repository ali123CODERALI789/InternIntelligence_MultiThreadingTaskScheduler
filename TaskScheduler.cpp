#include "TaskScheduler.h"

void enqueueTask(int priority) {
    q.Enqueue([priority]() {
        std::cout << "API Task running with priority " << priority
            << " on thread " << std::this_thread::get_id() << "\n";
        }, priority);
}

void startSingleConsumer() {
    std::thread([]() {
        while (true) {
            auto fun = q.Dequeue();
            if (fun) fun();
            else break;
        }
        }).detach();
}

bool isQueueEmpty() {
    return q.isEmpty();
}

void markQueueDone() {
    q.markedDone();
}

void producer(int id) {
    for (int i = 0; i < 5; ++i) {
        q.Enqueue([i, id]() {
            std::cout << "Executing task " << i << " from producer " << id
                << " on thread " << std::this_thread::get_id() << "\n";
            }, i);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void consumer(int id) {
    while (true) {
        auto fun = q.Dequeue();
        if (fun) {
            std::cout << "[Consumed] " << id << " running task\n";
            fun();
        }
        else break;
    }
}

void Schedule() {
    const int numProducers = 3;
    const int numConsumers = 3;

    VectorArray<std::thread> producers, consumers;

    for (int i = 0; i < numConsumers; ++i)
        consumers.push_back(std::thread([i] { consumer(i); }));

    for (int i = 0; i < numProducers; ++i)
        producers.push_back(std::thread([i] { producer(i); }));

    for (int i = 0; i < producers.getsize(); ++i)
        producers[i].join();

    markQueueDone();

    for (int i = 0; i < consumers.getsize(); ++i)
        consumers[i].join();

    std::cout << "All tasks completed.\n";
}
