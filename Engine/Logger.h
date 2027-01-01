#pragma once

#include <fstream>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace CustomEngine
{
    enum class LogLevel
    {
        INF,
        WARN,
        ERR
    };

    class LogSink
    {
      public:
        virtual void log(LogLevel level, const std::string &message) = 0;
        virtual ~LogSink() = default;
    };

    class ConsoleSink : public LogSink
    {
      private:
        std::string logLevelToString(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::INF:
                return "[INF]";
            case LogLevel::WARN:
                return "[WARN]";
            case LogLevel::ERR:
                return "[ERR]";
            default:
                return "[UNKNOWN]";
            }
        }

      public:
        void log(LogLevel level, const std::string &message) override
        {
            std::cout << logLevelToString(level) << " " << message << std::endl;
        }
    };

    class FileSink : public LogSink
    {
      private:
        std::ofstream logFile;

        std::string logLevelToString(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::INF:
                return "[INF]";
            case LogLevel::WARN:
                return "[WARN]";
            case LogLevel::ERR:
                return "[ERR]";
            default:
                return "[UNKNOWN]";
            }
        }

      public:
        FileSink(const std::string &filename)
        {
            logFile.open(filename, std::ios::app);
        }

        ~FileSink()
        {
            if (logFile.is_open())
                logFile.close();
        }

        void log(LogLevel level, const std::string &message) override
        {
            if (logFile)
            {
                logFile << logLevelToString(level) << " " << message << std::endl;
            }
        }
    };

    class Logger
    {
      private:
        std::vector<std::shared_ptr<LogSink>> sinks;
        std::mutex logMutex;

      public:
        void addSink(std::shared_ptr<LogSink> sink)
        {
            sinks.push_back(sink);
        }

        void log(LogLevel level, const std::string &message)
        {
            std::lock_guard<std::mutex> lock(logMutex);
            for (auto &sink : sinks)
            {
                sink->log(level, message);
            }
        }

        void info(const std::string &message)
        {
            log(LogLevel::INF, message);
        }
        void warn(const std::string &message)
        {
            log(LogLevel::WARN, message);
        }
        void error(const std::string &message)
        {
            log(LogLevel::ERR, message);
        }
    };

    class LoggerRegistry
    {
      private:
        std::unordered_map<std::string, std::shared_ptr<Logger>> loggers;
        std::shared_ptr<Logger> defaultLogger;
        std::mutex registryMutex;

        LoggerRegistry()
        {
            defaultLogger = std::make_shared<Logger>();
            defaultLogger->addSink(std::make_shared<ConsoleSink>());
        }

      public:
        void initializeDefaultLogger(const std::string &filename)
        {
            auto logger = std::make_shared<Logger>();
            logger->addSink(std::make_shared<ConsoleSink>());
            logger->addSink(std::make_shared<FileSink>(filename));

            std::lock_guard<std::mutex> lock(registryMutex);
            loggers["global"] = logger;
            defaultLogger = logger;
        }

        static LoggerRegistry &getInstance()
        {
            static LoggerRegistry instance;
            return instance;
        }

        std::shared_ptr<Logger> getLogger(const std::string &name)
        {
            std::lock_guard<std::mutex> lock(registryMutex);
            if (loggers.find(name) != loggers.end())
            {
                return loggers[name];
            }
            return defaultLogger;
        }

        void setDefaultLogger(std::shared_ptr<Logger> logger)
        {
            defaultLogger = logger;
        }

        void registerLogger(const std::string &name, std::shared_ptr<Logger> logger)
        {
            std::lock_guard<std::mutex> lock(registryMutex);
            loggers[name] = logger;
        }
    };

#define LOG_INFO(message) LoggerRegistry::getInstance().getLogger("global")->info(message)
#define LOG_WARNING(message) LoggerRegistry::getInstance().getLogger("global")->warn(message)
#define LOG_ERROR(message) LoggerRegistry::getInstance().getLogger("global")->error(message)
} // namespace CustomEngine
