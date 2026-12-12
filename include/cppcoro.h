
#pragma once
#include <coroutine>
struct Promise{};

using Handle=std::coroutine_handle<Promise>;
struct State{
    struct Promise{
        State get_return_object();
        std::suspend_always initial_suspend() noexcept;
        std::suspend_never final_suspend() noexcept;
        void return_void();
        void unhandled_execption();
    };

    std::coroutine_handle<Promise> promise;
    State(std::coroutine_handle<Promise> p);
    State();
    State(State&& other) noexcept;
    State(const State&) = delete;
    ~State() = default;
    

    // TO continue the work for a specific state machine
    void resume();
};

