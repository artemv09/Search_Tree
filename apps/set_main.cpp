#include "set_adapter.hpp"
#include "command_runner.hpp"

#include <functional>

int main()
{
    search_tools::Set_Adapter<int, std::less<int>> container;
    return search_tree_apps::run_commands(container);
}
