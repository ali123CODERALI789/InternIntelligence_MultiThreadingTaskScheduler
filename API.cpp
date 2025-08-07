#include "crow_all.h"
#include <mutex>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

#include "TaskScheduler.h"
#include "MyQueue.h"
#include "DynamicArray.h"

using namespace std;
using namespace crow;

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
        ([](int priority, const request& req) {
        auto desc = req.url_params.get("desc");
        string description = desc ? desc : "No description";
        enqueueTaskAPI(priority, description);
        return response(200, "Task enqueued: " + description + " with priority " + to_string(priority));
            });

    CROW_ROUTE(app, "/scheduler/start")([] {
        startSingleConsumer();
        return response(200, "Consumer thread started.");
        });

    CROW_ROUTE(app, "/scheduler/stop")([] {
        markQueueDone();
        return response(200, "Queue marked done.");
        });

    CROW_ROUTE(app, "/scheduler/status")([] {
        return isQueueEmpty() ? "Queue is empty." : "Tasks are pending.";
        });

    CROW_ROUTE(app, "/scheduler/viewqueue")([] {
        json::wvalue result;
        lock_guard<mutex> lock(historyMtx);
        for (int i = 0; i < taskQueueView.getsize(); ++i) {
            result[i]["priority"] = taskQueueView[i].first;
            result[i]["description"] = taskQueueView[i].second;
        }
        return result;
        });

    CROW_ROUTE(app, "/scheduler/history")([] {
        json::wvalue result;
        lock_guard<mutex> lock(historyMtx);
        for (int i = 0; i < history.getsize(); ++i) {
            result[i]["id"] = history[i].id;
            result[i]["priority"] = history[i].priority;
            result[i]["description"] = history[i].description;
            result[i]["threadId"] = history[i].threadId;
            result[i]["timestamp"] = history[i].timestamp;
        }
        return result;
        });

    app.port(18080).multithreaded().run();
}
