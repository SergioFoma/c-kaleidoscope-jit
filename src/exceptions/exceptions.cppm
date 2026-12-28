module;

#include <iostream>
#include <source_location>
#include <stdexcept>
#include <utility>

export module exceptions;

namespace exception {

export class KaleidoscopeError : public std::runtime_error {
 public:
  const std::source_location& GetLocation() const { return location_; };

 protected:
  KaleidoscopeError(const char* message, std::source_location location)
      : std::runtime_error(message), location_(std::move(location)) {}

 private:
  std::source_location location_;
};

export class FileError : public KaleidoscopeError {
 public:
  explicit FileError(const char* message, std::source_location location =
                                              std::source_location::current())
      : KaleidoscopeError(message, std::move(location)) {}
};

export class EnvError : public KaleidoscopeError {
 public:
  explicit EnvError(const char* message, std::source_location location =
                                              std::source_location::current())
      : KaleidoscopeError(message, std::move(location)) {}
};
}  // namespace exception
