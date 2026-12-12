#pragma once
#include <memory>
#include <pthread.h>
#include <sched.h>
#include <thread>
#include <iostream>
#include "ringbuffer.h"
#include "cppcoro.h"


class OSThread{
private:
    std::thread thread;
    std::shared_ptr<RingBuffer<State, 1024>> ring_buffer;

    void async();

public:
    OSThread(int cpu_core, std::shared_ptr<RingBuffer<State, 1024>> &&ring_buffer) : ring_buffer(ring_buffer){
        thread = std::thread([&cpu_core, this]{
                
                cpu_set_t cpuset;
                CPU_ZERO(&cpuset);
                CPU_SET(cpu_core, &cpuset);
                int rc = pthread_setaffinity_np(this->thread.native_handle(), sizeof(cpuset),&cpuset);
                if (rc != 0) {
                    std::cerr << "Error calling pthread_setaffinity_np: " << rc << "\n";
                }
                this->async();
            }
        );
    }
};
