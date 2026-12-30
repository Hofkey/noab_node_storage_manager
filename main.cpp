#include <iostream>
#include <variant>
#include <vector>

#include "./core/lib/node_lib.hpp"
#include "./core/logging/log_data.hpp"
#include "./core/storage/repository.hpp"

int main() {
    std::vector<logging::LogVariant> pendingLogs;

    const logging::LogData log("Hallo!! \n");
    const std::string serialized = storage::Repository<logging::LogData>::serialize(log);

    std::cout << serialized;
}
