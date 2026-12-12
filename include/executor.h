#include <memory>
#include "ringbuffer.h"
#include "cppcoro.h"

#pragma once
// I need to be able somehow the executor to be notified when a state machine is avalaible to push into the ring buffer
class Executor{
private:
    std::shared_ptr<RingBuffer<Handle, 1024>> ring_buffer;

public:
    Executor(std::shared_ptr<RingBuffer<Handle, 1024>> &&rb) : ring_buffer(rb){};
    void push_available_state(Handle& h) { ring_buffer->push(h);}
    void notify(Handle &h) { push_available_state(h); }
    ~Executor() = default;
};
