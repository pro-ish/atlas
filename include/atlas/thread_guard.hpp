    #pragma once
    #include <thread>
    #include <atomic>

    class ThreadGuard {
    private:
        
        // TODO: Reference to the atomic running flag
        std::atomic<bool>& running_;
        // TODO: Reference to the worker thread
        std::thread& t1_;
    public:
        // TODO: Constructor with initializer list
        ThreadGuard(std::atomic<bool>& running, std::thread& t1): running_(running), t1_(t1){};
        ThreadGuard(const ThreadGuard&) = delete;
        ThreadGuard& operator=(const ThreadGuard&) = delete;
        ~ThreadGuard() {
            running_ = false;
            if (t1_.joinable()) {
                // Join the thread
                t1_.join();
                std::cout << "ThreadGuard: Worker shutdown complete\n";
            }
        }
    };