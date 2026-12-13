#include <thread>
#include <iostream>
#include <chrono>

int main() {
    {
        std::jthread worker([](std::stop_token token) {

            while (!token.stop_requested()) {
                std::cout << "Monitoring\n";

                std::this_thread::sleep_for(
                    std::chrono::milliseconds{200}
                );
            }

            std::cout << "Worker stopped\n";
        });

        std::this_thread::sleep_for(
            std::chrono::milliseconds{650}
        );
    }

    std::cout << "Main finished\n";
}