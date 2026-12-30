#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <variant>

#include "../json/json.hpp"
#include "../lib/node_lib.hpp"

namespace logging {

    class LogData {
        public:
            static constexpr std::string_view typeName = "LogData";

            /* This fucntion is explicit so that we have some guidance regarding ownership.
                * This class has its own message to own.
                * This message is copied from the parsed messag string (a sink).
                * As such, the message_ value will not conflict with the source message and its owner.
                */
            explicit LogData(std::string message) : message_(std::move(message))
            {}

            friend auto describe(const LogData*) {
                return std::make_tuple(
                        json::createField("message", &LogData::message_));
            }

            const std::string& message() const noexcept { 
                return message_; 
            }

        private:
            std::string message_;
    };

    class FileLogData : public LogData {
        public:
            static constexpr std::string_view typeName = "FileLogData";

            FileLogData(std::string message, 
                std::filesystem::path path,
                std::string fileType, 
                std::size_t size) 
                : LogData(std::move(message)), 
                path_(std::move(path)), 
                fileType_(std::move(fileType)), 
                size_(size) 
            {}

            friend auto describe(const FileLogData*) {
                return std::tuple_cat(
                        describe(static_cast<const LogData*>(nullptr)),
                        std::make_tuple(
                            json::createField("path", &FileLogData::path_),
                            json::createField("fileType", &FileLogData::fileType_),
                            json::createField("size", &FileLogData::size_)
                ));
            }

            const std::filesystem::path& path() const noexcept {
                return path_;
            }

            const std::string& fileType() const noexcept {
                return fileType_;
            }

            std::size_t size() const noexcept {
                return size_;
            }

        private:
            std::filesystem::path path_;
            std::string fileType_;
            std::size_t size_;
    };

    using LogVariant = std::variant<LogData, FileLogData>;

}
