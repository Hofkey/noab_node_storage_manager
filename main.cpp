#include <iostream>

#include "core/logging/log_data.hpp"
#include "app/service/log_service.hpp"

int main() {
    app::service::LogService logService(
        logging::LogRepository<logging::LogData>("logs.log"),
        logging::LogRepository<logging::FileLogData>("file_logs.log")
    );

    logService.addPendingLog(logging::LogData("Hallo!! \n"));

    logService.processPendingLogs();

    logService.printAllLogs(std::cout);
}
