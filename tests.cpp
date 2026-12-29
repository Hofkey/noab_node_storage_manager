#include <iostream>
#include <sstream>
#include <cassert>
#include <type_traits>
#include <string>

#include "json.hpp"
#include "log_data.hpp"
#include "repository.hpp"
#include "log_repository.hpp"

void testLogModels() {
    const logging::FileLogData fileLog("Stored", "files/a.csv", "csv", 22);

    assert(fileLog.message() == "Stored");
    assert(fileLog.path() == "files/a.csv");
    assert(fileLog.fileType() == "csv");
    assert(fileLog.size() == 22);
    assert(logging::FileLogData::typeName == "FileLogData");

    // Check if text is indeed not implicitly converted to LogData.
    static_assert(
            !std::is_convertible_v<const char*, logging::LogData>);

    // The generated move opperation will not throw an exception.
    static_assert(
            std::is_nothrow_move_constructible_v<logging::FileLogData>);
}

struct TestStruct {
    std::string text;
    int number;
    double doubleNumber;
};

void testJson() {
    using json::helpers::escapeText;
    using json::helpers::appendValue;
    
    // Escape text tests.
    assert(escapeText("plain") == "plain");
    assert(escapeText("a\\b\nc") == "a\\\\b\\nc");

    // appendValue tests.
    std::string out;
    appendValue(out, 42);
    appendValue(out, std::string("Some text."));
    appendValue(out, "T");
    appendValue(out, std::filesystem::path("main.cpp"));
    assert(out == "42\"Some text.\"\"T\"\"main.cpp\"");

    // fieldCreate tests
    const auto textField = json::createField("text", &TestStruct::text);

    static_assert(std::is_same_v<decltype(textField), 
            const json::Field<TestStruct, std::string>>);

    
}

void testRepository() {
    using logging::LogData;
    using logging::FileLogData;

    const FileLogData fileLogData("Stored file.", "test.json", "json", 22);

    assert(storage::Repository<FileLogData>::serialize(fileLogData) == R"({"message":"Stored file.", "path":"test.json", "fileType":"json", "size":22})");

    const std::filesystem::path path = "test_storage_file.json";
    const storage::Repository<LogData> logs(path);
    logs.store(LogData("Create test entry 1 for repository test."));
    logs.store(LogData("Create test entry 2 for repository test."));

    std::ostringstream shown;
    logs.printStore(shown);
    assert(shown.str() == "{\"message\":\"Create test entry 1 for repository test.\"}\n{\"message\":\"Create test entry 2 for repository test.\"}\n");
    std::filesystem::remove(path);
}

void testLogRepository() {
    using logging::LogData;
    using logging::FileLogData;

    const logging::LogRepository<FileLogData> fileLogRepository("test_logs");

    assert(fileLogRepository.storePath() == "test_logs/FileLogData.log");

    fileLogRepository.store(FileLogData("Stored file 1.", "test1.json", "json", 22));

    fileLogRepository.store(FileLogData("Stored file 2.", "test2.json", "json", 22));

    assert(std::filesystem::exists("test_logs/FileLogData.log"));
 }

int main() {
    testLogModels();
    testJson();
    testRepository();
    testLogRepository();
    std::cout << "all tests passed\n";
}

