#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>

#include "WaitableQueue.hpp"

using namespace ilrd;

void Write(WaitableQueue<int,PriorityQueue<int>>& q, std::atomic<bool>& start, int val)
{
    while (!start)
    {
        std::this_thread::yield();
    }
    std::cout << "writer pushing " << val << std::endl;
    q.Push(val);
    std::cout << "writer pushed  " << val << std::endl;
}

void Read(WaitableQueue<int,PriorityQueue<int>>& q, std::atomic<bool>& start, int id)
{
    while (!start)
    {
        std::this_thread::yield();
    }
    int val = 0;
    std::cout << "reader " << id << " waiting..." << std::endl;
    q.Pop(val, std::chrono::milliseconds(5));
    std::cout << "reader " << id << " got " << val << std::endl;
}

int main()
{
    WaitableQueue<int,PriorityQueue<int>> q;
    std::atomic<bool> start(false);
    
    const size_t count = 5;

    std::vector<std::thread> writers;
    std::vector<std::thread> readers;
    writers.reserve(count);
    readers.reserve(count);

    for (size_t i = 0; i < count; i++)
    {
        readers.emplace_back(Read, std::ref(q), std::ref(start), int(i));
    }

    for (size_t i = 0; i < count; i++)

    {
        writers.emplace_back(Write, std::ref(q), std::ref(start), int(i));
    }

    std::cout << "main - all threads ready, releasing..." << std::endl;
    start = true;

    for (auto& t : writers)
    {
        t.join();
    }
    for (auto& t : readers)
    {
        t.join();
    }

    return 0;
}
