#pragma once
#include "executor.h"
#include <chrono>
#include <coroutine>

struct SleepFor{
    Executor& exec;
    std::chrono::milliseconds duration;

    bool await_ready();
    void await_suspend(std::coroutine_handle<> h) const;
    void await_resume() const noexcept {};
};
