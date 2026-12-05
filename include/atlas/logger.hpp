#pragma once
#include <string>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <ctime>

enum class LogLevel{
    INFO,
    WARN,
    ERROR,
};

inline const char* logLevelToString(LogLevel level){
    switch(level){
        case LogLevel::INFO:
        return "INFO";
        case LogLevel::WARN:
        return "WARN";
        case LogLevel::ERROR:
        return "ERROR";
        }
    return "UNKNOWN";
}

class Logger{
    public:
    ~Logger(){
        std::cout<<"logger is destroyed."<<std::endl;
    }
    void log(LogLevel level, const std::string& message){
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
        auto milliseconds = ms.count()%1000;
        std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);  
        std::tm localTime = *std::localtime(&currentTime);
        std::cout << "["
            << std::put_time(&localTime, "%H:%M:%S")
            << "."
            << std::setfill('0') << std::setw(3) << milliseconds
            << "] "
            << logLevelToString(level)
            << ": " << message
            << '\n';
        };
};