#pragma once

#include <variant>
#include <vector>

#include "../../core/lib/node_lib.hpp"
#include "../../core/logging/log_data.hpp"
#include "../../core/logging/log_repository.hpp"

namespace app {

    namespace service {

        class LogService {
            public:
                LogService(logging::LogRepository<logging::LogData> logRepository, 
                    logging::LogRepository<logging::FileLogData> fileLogRepository)
                    : logRepository_(std::move(logRepository)), 
                    fileLogRepository_(std::move(fileLogRepository))
                {}

                /*
                * I do beleive that moving it is the right move here.
                * It moves the log to a pending log list.
                * The log then sinks into pendingLogs_ for further processing.
                * It is not meant to live on after this
                * The reason why is that the log will only be 
                * used further in the LogRepository flow.
                * 
                * Also not const, because it does change data in this class.
                * 
                * When we are to deal with network traffice, it may also be easier
                * to implement proper locks here.
                */
                void addPendingLog(logging::LogVariant log) {
                    pendingLogs_.emplace_back(std::move(log));
                }

                const void processPendingLogs() {
                    for (const logging::LogVariant& entry : pendingLogs_) {
                        std::visit(lib::functionCallPack {
                            [&](const logging::LogData& log) { logRepository_.store(log); },
                            [&](const logging::FileLogData& fileLog) { fileLogRepository_.store(fileLog); }
                        }, entry);
                    }
                }

            private:
                std::vector<logging::LogVariant> pendingLogs_;

                logging::LogRepository<logging::LogData> logRepository_;
                logging::LogRepository<logging::FileLogData> fileLogRepository_;

        };

    }

}