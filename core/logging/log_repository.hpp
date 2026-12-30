#pragma once

#include <filesystem>   // path and create_directories.
#include <string>       
#include <type_traits>  // is_base_of_v - to check whether the model used is a derivative of LogData.

#include "log_data.hpp"
#include "../storage/repository.hpp"

namespace logging {

    template<class Log>
    class LogRepository : public storage::Repository<Log> {

        static_assert(std::is_base_of_v<LogData, Log>,
                "Log model must be a derivative of LogData.");

        public:
        explicit LogRepository(std::filesystem::path storageDirectory) 
            : storage::Repository<Log>(storageDirectory / (std::string(Log::typeName) + ".log")) {
            std::filesystem::create_directories(storageDirectory);
        }
    };

}
