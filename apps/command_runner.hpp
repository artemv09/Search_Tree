#ifndef SEARCH_TREE_COMMAND_RUNNER_HPP
#define SEARCH_TREE_COMMAND_RUNNER_HPP

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "input.hpp"

namespace search_tree_apps
{

template <typename Container>
[[nodiscard]] bool execution_command(Container& container, const input::Parsed_Command& command,
                                     std::ostream& results)
{
    using Key = typename decltype(container.select(command.index_one_based))::value_type;

    switch (command.type)
    {
        case input::Command::Insert:
            container.insert(Key(command.argument));
            return true;
        case input::Command::RangeCount:
            results << container.range_count(Key(command.argument), Key(command.right_bound));
            break;
        case input::Command::Select:
        {
            const auto value = container.select(command.index_one_based);
            if (!value)
            {
                return false;
            }
            results << *value;
            break;
        }
        case input::Command::CountLess:
            results << container.count_less(Key(command.argument));
            break;
        default:
            throw std::invalid_argument("unknown command type");
    }

    results << '\n';
    if (!results)
    {
        throw std::runtime_error("failed to write command result");
    }
    return true;
}

template <typename Container>
int run_commands(Container& container, std::istream& commands, std::ostream& results,
                 std::ostream& errors)
{
    for (std::size_t command_number = 1;; ++command_number)
    {
        try
        {
            input::Parsed_Command command;
            const auto status = input::read_command(commands, command, errors, command_number);

            if (status == input::Read_Status::EndOfInput)
            {
                if (!results)
                {
                    throw std::runtime_error("ошибка вывода результатов");
                }
                return EXIT_SUCCESS;
            }

            if (status == input::Read_Status::Error)
            {
                return EXIT_FAILURE;
            }

            if (!execution_command(container, command, results))
            {
                throw std::runtime_error("не удалось выполнить команду");
            }
        }

        catch (const std::exception& error)
        {
            errors << "Команда " << command_number << ": " << error.what() << '\n';
            return EXIT_FAILURE;
        }
    }
}

template <typename Container> int run_commands(Container& container)
{
    return run_commands(container, std::cin, std::cout, std::cerr);
}

} // namespace search_tree_apps

#endif
