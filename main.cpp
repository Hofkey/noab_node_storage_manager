#include <iostream>

#include "log_data.hpp"
#include "repository.hpp"

int main() {
    const logging::LogData log("Hallo!! \n");
    const std::string serialized = storage::Repository<logging::LogData>::serialize(log);

    std::cout << serialized;
}
