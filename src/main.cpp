#include <iostream>
#include <coroutine>

struct MyCoroutine {
    struct promise_type {
        int value;
        MyCoroutine get_return_object() {
            return MyCoroutine{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }  // start suspended
        std::suspend_always final_suspend() noexcept { return {}; }    // keep frame until destroy
        int return_void() {return v;}
        void unhandled_exception() { std::terminate(); }
    };

    std::coroutine_handle<promise_type> h;
    explicit MyCoroutine(std::coroutine_handle<promise_type> h) : h(h) {}
    MyCoroutine(MyCoroutine&& other) noexcept : h(other.h) { other.h = {}; }
    MyCoroutine(const MyCoroutine&) = delete;
    ~MyCoroutine() { if (h) h.destroy(); }

    void resume() { if (h && !h.done()) h.resume(); }
};

MyCoroutine myCoroutineFunction() {
    std::cout << "Start of coroutine\n";
    co_await std::suspend_always{};  // will pause here
    std::cout << "Resume of coroutine\n";
    co_await std::suspend_always{};
    std::cout<< "Nigger";
}

int main() {
    auto coro = myCoroutineFunction();  // created suspended
    coro.resume();                      // prints "Start of coroutine", then suspends at co_await
    coro.resume();                      // prints "Resume of coroutine"
}
