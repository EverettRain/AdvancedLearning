#include <iostream>

#define LOG(x) std::cout << x << std::endl

// 这里通过 extern 访问 Log.cpp 中的全局变量 variable
// 但这里无法通过 extern 访问到同样属于全局变量的 privateVar，因为该变量有 static 关键字
extern int variable;

class Log {
public:
    enum Level {
        LevelError = 0, LevelWarning, LevelInfo
    };

    const int ErrorLogLevel = 0;
    const int WarningLogLevel = 1;
    const int MessageLogLevel = 2;
private:
    Level m_LogLevel = LevelInfo;
public:
    void SetLevel(const Level level) {
        m_LogLevel = level;
    }

    void Warn(const char* message) const {
        if (m_LogLevel >= LevelWarning)
            std::cout << "[WARNING] " << message << std::endl;
    }

    void Error(const char* message) const {
        if (m_LogLevel >= LevelError)
            std::cout << "[ERROR] " << message << std::endl;
    }

    void Info(const char* message) const {
        if (m_LogLevel >= LevelInfo)
            std::cout << "[INFO] " << message << std::endl;
    }
};

int main() {
    Log log;
    log.SetLevel(Log::LevelWarning);
    log.Info("Hello!");
    log.Warn("Hello!");
    log.Error("Hello!");
    // 这里的 variable 获取的是 main.cpp 中的 variable 全局变量
    LOG(variable);
    return 0;
}