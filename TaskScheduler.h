#pragma once
#include <thread>
#include <iostream>
#include <functional>
#include "MyQueue.h"
#include "DynamicArray.h"

void Schedule();
void enqueueTask(int priority);
void startSingleConsumer();
bool isQueueEmpty();
void markQueueDone();
