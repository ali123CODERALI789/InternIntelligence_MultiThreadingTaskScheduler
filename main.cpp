
#include "crow_all.h"
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <string>

using namespace std;

std::mutex mtx;
std::condition_variable cv;
// ================= VectorArray ===================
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
        for (int i = 0; i <= size - 1; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
    void push_back(Temp newRow) {
        Temp* ptr = new Temp[size + 1];
        for (int i = 0; i < size; i++) {
            ptr[i] = move(arr[i]);
        }
        ptr[size] = move(newRow);
        delete[] arr;
        arr = ptr;
        size++;
    }
    void pop_back() {
        if (size > 0)
            size--;
    }
    int getsize() {
        return size;
    }
    void clear() {
        delete[] arr;
        arr = nullptr;
        size = 0;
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
    ~VectorArray() {
        if (arr) delete[] arr;
    }
};

// ================= MyQueue ===================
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
    void Enqueue(std::function<void()> f, int prio) {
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
    std::function<void()> Dequeue() {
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
    bool isEmpty() {
        std::unique_lock<std::mutex> lock(mtx);
        return front == nullptr;
    }
    void markedDone() {
        std::unique_lock<std::mutex> lock(mtx);
        done = true;
        cv.notify_all();
    }
    ~MyQueue() {
        while (front) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

MyQueue q;

// ================= Scheduler ===================
void markQueueDone() {
    q.markedDone();
}
bool isQueueEmpty() {
    return q.isEmpty();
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

// ================= Crow API ===================
struct TaskRecord {
    int id;
    int priority;
    string description;
    string threadId;
    string timestamp;
};

VectorArray<TaskRecord> history;
VectorArray<pair<int, string>> taskQueueView;
mutex historyMtx;
int globalTaskId = 0;

string getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    time_t now_c = std::chrono::system_clock::to_time_t(now);
    tm local_tm;
    localtime_s(&local_tm, &now_c);
    std::ostringstream ss;
    ss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void enqueueTaskAPI(int priority, const string& desc) {
    {
        lock_guard<mutex> lock(historyMtx);
        taskQueueView.push_back({ priority, desc });
    }
    int id = ++globalTaskId;
    q.Enqueue([=]() {
        stringstream ss;
        ss << this_thread::get_id();
        TaskRecord rec{ id, priority, desc, ss.str(), getCurrentTimestamp() };
        {
            lock_guard<mutex> lock(historyMtx);
            history.push_back(rec);
        }
        cout << "[Executed] ID: " << id
            << ", Desc: " << desc
            << ", Priority: " << priority
            << ", Thread: " << rec.threadId << endl;
        }, priority);
}

void runCrowServerWithTaskScheduler() {
    crow::SimpleApp app;

    CROW_ROUTE(app, "/scheduler/enqueue/<int>")
        ([](const crow::request& req, crow::response& res, int priority) {
        const char* desc = req.url_params.get("desc");
        std::string description = desc ? desc : "No description";
        enqueueTaskAPI(priority, description);
        res.code = 200;
        res.set_header("Content-Type", "text/plain");
        res.write("Task enqueued: " + description + " with priority " + std::to_string(priority));
        res.end();
            });


    CROW_ROUTE(app, "/scheduler/start")([] {
        startSingleConsumer();
        return crow::response(200, "Consumer thread started.");
        });

    CROW_ROUTE(app, "/scheduler/stop")([] {
        markQueueDone();
        return crow::response(200, "Queue marked done.");
        });

    CROW_ROUTE(app, "/scheduler/status")([] {
        return crow::response(isQueueEmpty() ? "Queue is empty." : "Tasks are pending.");
        });

    CROW_ROUTE(app, "/scheduler/viewqueue")([] {
        std::string result = "[\\n";
        {
            lock_guard<mutex> lock(historyMtx);
            for (int i = 0; i < taskQueueView.getsize(); ++i) {
                result += "  {\\\"priority\\\": " + to_string(taskQueueView[i].first) +
                    ", \\\"description\\\": \\\"" + taskQueueView[i].second + "\\\"},\\n";
            }
        }
        result += "]";
        return crow::response(result);
        });

    CROW_ROUTE(app, "/scheduler/history")([] {
        std::string result = "[\\n";
        {
            lock_guard<mutex> lock(historyMtx);
            for (int i = 0; i < history.getsize(); ++i) {
                const auto& rec = history[i];
                result += "  {\\\"id\\\": " + to_string(rec.id) +
                    ", \\\"priority\\\": " + to_string(rec.priority) +
                    ", \\\"description\\\": \\\"" + rec.description +
                    "\\\", \\\"threadId\\\": \\\"" + rec.threadId +
                    "\\\", \\\"timestamp\\\": \\\"" + rec.timestamp +
                    "\\\"},\\n";
            }
        }
        result += "]";
        return crow::response(result);
        });

    app.port(18080).multithreaded().run();
}


// ================= Main ===================
int main() {
    int choice;
    std::cout << "Choose:\n1. CLI Mode\n2. Start API\n";
    std::cin >> choice;

    if (choice == 1)
        Schedule();
    else if (choice == 2)
        runCrowServerWithTaskScheduler();
    else
        std::cout << "Invalid choice\n";

    return 0;
}
