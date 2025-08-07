

---
## Intern Intelligence, *Muhammad Ali Sajjad*

## **Task 2 – Multithreaded Task Scheduler with Crow API**

### **Overview**

This task demonstrates a multithreaded task scheduling system developed in C++. It features:

* A **priority-based task queue** (singly linked list)
* Multiple **producer** and **consumer** threads using `std::thread`
* Thread-safe operations via **mutex** and **condition\_variable**
* A RESTful **Crow API** for interacting with the scheduler via browser or API tools
* Integration of a **custom `DynamicArray`** to log:

  * Pending tasks
  * Executed task history (with timestamp and thread ID)

---

### **Key Features**

* **Priority Queue** implementation via singly linked list.
* **Multithreading** (multiple producers/consumers).
* **Thread-safe design** with condition variables and mutex.
* **Custom `DynamicArray`** to store task logs.
* **RESTful API** with extended endpoints:

  * Enqueue task (with optional description)
  * Start consumer
  * Check if queue is empty
  * View pending tasks
  * View task execution history
  * Stop scheduler
* **Modular Design**:

  * Task logic: `TaskScheduler.h`
  * REST API routes: `API.h`

---

### **Modes of Operation**

| Mode     | Description                                                          |
| -------- | -------------------------------------------------------------------- |
| CLI Mode | Runs a multi-threaded simulation of the scheduler via `Schedule()`   |
| API Mode | Runs a Crow-based RESTful API via `runCrowServerWithTaskScheduler()` |

---

### **API Endpoints**

| Route                                    | Method | Description                                                               | Example                               |
| ---------------------------------------- | ------ | ------------------------------------------------------------------------- | ------------------------------------- |
| `/scheduler/enqueue/<priority>?desc=...` | GET    | Enqueues a task with specified priority and description (optional)        | `/scheduler/enqueue/2?desc=Data Sync` |
| `/scheduler/start`                       | GET    | Starts a consumer thread                                                  | `/scheduler/start`                    |
| `/scheduler/status`                      | GET    | Checks if the queue is empty                                              | `/scheduler/status`                   |
| `/scheduler/stop`                        | GET    | Marks the scheduler as done and notifies consumers                        | `/scheduler/stop`                     |
| `/scheduler/viewqueue`                   | GET    | Lists pending tasks with priorities and descriptions                      | `/scheduler/viewqueue`                |
| `/scheduler/history`                     | GET    | Lists executed tasks with priority, description, thread ID, and timestamp | `/scheduler/history`                  |

---

### **What I Learned**

* Practical implementation of **thread synchronization** using `mutex` and `condition_variable`.
* Importance of **task prioritization** and safe resource sharing in concurrent programs.
* Creating **modular C++ code** by separating CLI and API logic.
* Basics of RESTful API development in C++ using **Crow**.
* Usage of custom **dynamic data structures** (`DynamicArray`) for logging.

---

### **Environment Setup Instructions (Crow API + Visual Studio)**

#### **Prerequisites**

* Visual Studio (2019 or later)
* C++17 or later
* `crow_all.h` header file
* Standalone Asio (e.g., `asio-1.28.1.zip`)

#### **Steps**

1. **Download Required Files:**

   * Place `crow_all.h` in your project directory.
   * Extract `asio-1.28.1.zip` to a known location (e.g., `C:\libraries\asio-1.28.1`).

2. **Configure Visual Studio Project:**

   * Right-click your project > Properties

3. **C++ Version:**

   * `Configuration Properties` → `C/C++` → `Language` → `C++ Language Standard`
   * Set to `/std:c++17` or `/std:c++20`

4. **Add Include Paths:**

   * `Configuration Properties` → `C/C++` → `General` → `Additional Include Directories`
   * Add:

     * `$(ProjectDir)`
     * `C:\libraries\asio-1.28.1\include`

5. **Define ASIO\_STANDALONE Macro:**

   * At the top of your `main.cpp` (or equivalent):

     ```cpp
     #define ASIO_STANDALONE
     ```

---

### **Running the Project**

#### **CLI Version (Manual Testing)**

* Build and run the project.
* Choose option `1` (CLI Mode) from console.
* Observe console output as threads produce and consume prioritized tasks.

#### **API Version (Browser/Postman)**

* Choose option `2` (API Mode) from console.
* Use browser or Postman to test endpoints:

  * `http://localhost:18080/scheduler/enqueue/2?desc=CacheRefresh`
  * `http://localhost:18080/scheduler/start`
  * `http://localhost:18080/scheduler/viewqueue`
  * `http://localhost:18080/scheduler/history`
  * `http://localhost:18080/scheduler/status`
  * `http://localhost:18080/scheduler/stop`

---
