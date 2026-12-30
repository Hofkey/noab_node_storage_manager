#pragma once

#include <fstream> // std;:ifstream and std::ofstream
#include <ostream> 
#include <stdexcept> // runtime exceptions
#include <filesystem> // std::filesystem::path
#include <string>
#include <string_view>
#include <tuple> 
#include <utility> // std::move

#include "../json/json.hpp"

/*
 * TODO: check wether the Model has a describe function.
 * Otherwise the describe method for any given model type which does
 * not declare such a functions fails.
 * It either throws or there is unintented behaviour.
 */

namespace storage {
    template<class Model>
    class Repository {
        public:
            explicit Repository(std::filesystem::path storageFile) :
                storageFile_(std::move(storageFile))
            {}

            static std::string serialize(const Model& model) {
                std::string out = "{";

                std::apply(
                    [&](const auto&... fields) {
                        bool first = true;

                        const auto append = [&](std::string_view name, const auto& value) {
                            if (!first) {
                                out += ", ";
                            }

                            first = false;

                            json::helpers::appendQuoted(out, name);
                            out += ":";
                            json::helpers::appendValue(out, value);
                        };
                        (append(fields.name, model.*(fields.value)), ...);
                    },
                    describe(static_cast<const Model*>(nullptr))); // describe from hidden friend.

                out += "}";

                return out;
            }

            void store(const Model& model) const {
                std::ofstream out(storageFile_, std::ios::app);

                if (!out) {
                throw std::runtime_error("Could not open " + storageFile_.string());
                }

                out << serialize(model) << '\n';

                if(!out.flush()) {
                    throw std::runtime_error("Could not write to " + storageFile_.string());
                }
            }

            template<class Other>
            void store(const Other&) const = delete;

            void printStore(std::ostream& os) const {
                std::ifstream in(storageFile_);
                std::string line;

                while (std::getline(in, line)) {
                    os << line << '\n';
                }
            }

            const std::filesystem::path& storePath() const noexcept { 
                return storageFile_; 
            }

        private:
            std::filesystem::path storageFile_;
    };

}

