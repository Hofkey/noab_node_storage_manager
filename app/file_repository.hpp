#pragma once

#include <algorithm>    // for std::copy
#include <cstddef>       // for std::size
#include <filesystem>
#include <fstream>
#include <istream>
#include <iterator>     // for std::istreambuf_iterator, std::ostreambuf_iterator
#include <stdexcept>    // to handle exceptions such as: std::invalid_argument and std::runtime_error
#include <string>       
#include <utility>      // for std::move

#include "../core/logging/log_data.hpp"
#include "../core/logging/log_repository.hpp"

namespace app {

    class FileRepository {
        public:
            FileRepository(std::filesystem::path directory,
                    logging::LogRepository<logging::FileLogData> fileLogs)
                : directory_(std::move(directory)), fileLogs_(std::move(fileLogs)) {
                std::filesystem::create_directories(directory_);
            }

            std::filesystem::path store(std::istream& source, const std::filesystem::path& fileName) const {
                const std::filesystem::path name = fileName.filename();

                if (name.empty() || name == "." || name == "..") {
                    throw std::invalid_argument("Not a valid filename : " + fileName.string());
                }

                const std::filesystem::path target = directory_ / name;

                /*
                * I did not know that this existed, but it is incredibly practicle.
                * Apparently you can easily do something with a disposable value of which the resource
                * needs to be released as quickly as possible.
                *
                * For this function int makes perfects sense:
                * 1) we copy data directly from a stream owned  elsewhere
                * 2) we want to gather some data of this stream, and not mutate/delete it.
                * 3) we save the data into another stream which we do not need again after.
                * 4) we analyze the data.
                * And the source is untainted and we have gotten what we want.
                * No need to bother with the resource when it has a different owner that
                * would be responsible for it.
                * Hence that the source parameter is a reference to an std::istream, and
                * the parameter we take for the target is a simple path.
                */
                {
                    std::ofstream out(target, std::ios::binary);

                    if (!out) {
                        throw std::runtime_error("Failed to read target: " + target.string());
                    }

                    /* So, here we iterate over every char in the source stream.
                    * Then we move this iterator along with the output stream.
                    * At least, that is what I think is the exact implmentation behind this.
                    * There's probably a better explanation on cppreference.com.
                    */
                    const auto end = std::copy(std::istreambuf_iterator<char>(source),
                            std::istreambuf_iterator<char>(),
                            std::ostreambuf_iterator<char>(out));
                    
                    if (end.failed() || !out.flush()) {
                        throw std::runtime_error("Unable to write and iterate through: " + target.string());
                    }
                } // now we have moved data from a source to a target by itterating per character along two streams.

                // the output stream is gone now. We do not need it. Step 4 comes now.
                const auto size = static_cast<std::size_t>(std::filesystem::file_size(target));

                std::string fileType = name.extension().string();

                if (!fileType.empty()) {
                    fileType.erase(0, 1);
                }

                fileLogs_.store(logging::FileLogData("File stored.", target, fileType, size));

                return target;
            }
        private:
            std::filesystem::path directory_;
            logging::LogRepository<logging::FileLogData> fileLogs_;
    };

}
