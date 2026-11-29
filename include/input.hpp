#ifndef INPUT_
#define INPUT_

#include <cstddef>
#include <iosfwd>
#include <string>
#include <string_view>

namespace input {

enum class Command 
{
    Insert,
    RangeCount,
    Select,
    CountLess
};

struct Parsed_Command 
{
    Command type = Command::Insert;
    int argument = 0;
    int right_bound = 0;
    std::size_t index_one_based = 0;
};

enum class Read_Status 
{
    CommandRead,
    EndOfInput,
    Error
};

namespace detail {

template <typename Integer>
Integer parse_integer(std::string_view token, const char* name);

bool read_token(std::istream& stream, std::string& token);

void read_argument(std::istream& stream, std::string& token, const char* name);

void report_error(std::ostream& errors, std::size_t command_number, const char* reason) noexcept;

} //namespace detail

[[nodiscard]] Read_Status read_command(std::istream& stream,
                                            Parsed_Command& output,
                                            std::ostream& errors,
                                            std::size_t command_number) noexcept; // Store the parsed command in output

} // namespace input

#endif 
