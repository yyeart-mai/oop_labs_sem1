#include <iostream>

#include "lab06/library_commands.hpp"
#include "lab06/library_queries.hpp"
#include "lab06/library_storage.hpp"
#include "lab06/menu.hpp"
#include "lab06/registries.hpp"

int main() {
    lab06::LibraryStorage storage;
    lab06::LibraryCommands commands(storage);
    const lab06::LibraryQueries queries(storage);
    const auto loans = lab06::CreateLoanRegistry();
    const auto criteria = lab06::CreateCriterionRegistry();
    lab06::Menu menu(storage, commands, queries, loans, criteria, std::cin, std::cout);
    menu.Run();
    return 0;
}
