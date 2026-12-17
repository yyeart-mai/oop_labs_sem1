#include "lab06/menu.hpp"

#include <algorithm>
#include <cstddef>
#include <format>
#include <istream>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "lab06/book_criterion.hpp"
#include "lab06/date.hpp"
#include "lab06/entities.hpp"
#include "lab06/input.hpp"
#include "lab06/library_commands.hpp"
#include "lab06/library_queries.hpp"
#include "lab06/loan.hpp"
#include "lab06/registries.hpp"
#include "lab06/storage.hpp"

namespace lab06 {
namespace {

constexpr std::string_view kBookId = "ID книги: ";
constexpr std::string_view kReaderId = "ID читателя: ";
constexpr std::string_view kChoice = "Выбор: ";
constexpr std::string_view kEmpty = "Нет записей\n";
constexpr std::string_view kNotFound = "Запись не найдена\n";

void PrintBook(std::ostream& os, const Book& book) {
    os << '#' << book.id() << " «" << book.title() << "», " << book.author() << ", " << book.year() << '\n';
}

void PrintReader(std::ostream& os, const Reader& reader) {
    os << '#' << reader.id() << ' ' << reader.full_name() << '\n';
}

template <typename T, typename Printer>
void PrintList(std::ostream& os, const std::vector<const T*>& items, Printer print) {
    if (items.empty()) {
        os << kEmpty;
    }

    std::for_each(items.begin(), items.end(), [print](const T* item) {
        print(*item);
    });
}

void PrintOptions(std::ostream& os, const std::vector<std::string>& names) {
    for (std::size_t i{}; i < names.size(); ++i) {
        os << i + 1 << ". " << names[i] << '\n';
    }
}

}  // namespace

Menu::Menu(
    const IReadStorage& storage,
    LibraryCommands& commands,
    const LibraryQueries& queries,
    const LoanRegistry& loans,
    const CriterionRegistry& criteria,
    std::istream& input,
    std::ostream& output
)
    : storage_(storage),
      commands_(commands),
      queries_(queries),
      loans_(loans),
      criteria_(criteria),
      input_(input),
      output_(output) {}

void Menu::Run() {
    while (input_.good()) {
        output_ << "\n1. Книги\n2. Читатели\n3. Выдачи\n4. Поиск книг\n5. Статистика\n0. Выход\n";
        const auto section = ReadNumber(input_, output_, kChoice, 0, 5);
        if (!section || *section == 0) {
            return;
        }
        if (*section == 4) {
            Search();
            continue;
        }
        while (input_.good()) {
            int limit = 5;
            if (*section == 3) {
                output_ << "\nВыдачи\n1. Все выдачи\n2. Найти по ID книги\n3. Выдать книгу\n"
                           "4. Изменить выдачу\n5. Вернуть книгу\n6. Книги читателя\n7. Вернуть все книги читателя\n";
                limit = 7;
            } else if (*section == 5) {
                output_ << "\nСтатистика\n1. Число просроченных выдач\n2. Средний срок выдачи\n3. Топ читателей\n";
                limit = 3;
            } else {
                output_ << (*section == 1 ? "\nКниги\n" : "\nЧитатели\n")
                        << "1. Список\n2. Найти по ID\n3. Добавить\n4. Изменить\n5. Удалить\n";
            }
            output_ << "0. Назад\n";
            const auto action = ReadNumber(input_, output_, kChoice, 0, limit);
            if (!action || *action == 0) {
                break;
            }
            try {
                switch (*section) {
                    case 1:
                        Books(*action);
                        break;
                    case 2:
                        Readers(*action);
                        break;
                    case 3:
                        Loans(*action);
                        break;
                    case 5:
                        Statistics(*action);
                        break;
                }
            } catch (const std::out_of_range&) {
                output_ << kNotFound;
            } catch (const std::invalid_argument&) {
                output_ << "Проверьте данные. Возможно, этот ID уже занят.\n";
            } catch (const std::logic_error&) {
                output_ << "Удаление невозможно. Сначала верните выданные книги.\n";
            } catch (const std::runtime_error& error) {
                output_ << "Ошибка: " << error.what() << '\n';
            }
        }
    }
}

void Menu::Books(int action) {
    if (action == 1) {
        PrintList(output_, storage_.GetBooks(), [this](const Book& book) {
            PrintBook(output_, book);
        });
        return;
    }
    const auto id = ReadNumber(input_, output_, kBookId);
    if (!id) {
        return;
    }
    const auto* current = storage_.FindBook(*id);
    if (action != 3 && !current) {
        output_ << kNotFound;
        return;
    }
    if (current) {
        PrintBook(output_, *current);
        if (action == 3) {
            output_ << "Книга с таким ID уже есть.\n";
            return;
        }
    }
    if (action == 2) {
        return;
    }
    if (action == 5) {
        commands_.RemoveBook(*id);
        output_ << "Книга удалена.\n";
        return;
    }
    auto title = ReadLine(input_, output_, "Название: ");
    auto author = ReadLine(input_, output_, "Автор: ");
    const auto year = ReadNumber(input_, output_, "Год издания: ");
    if (!title || !author || !year) {
        return;
    }
    Book book(*id, std::move(*title), std::move(*author), *year);
    if (action == 3) {
        commands_.AddBook(std::move(book));
    } else {
        commands_.UpdateBook(std::move(book));
    }
    output_ << "Книга сохранена.\n";
}

void Menu::Readers(int action) {
    if (action == 1) {
        PrintList(output_, storage_.GetReaders(), [this](const Reader& reader) {
            PrintReader(output_, reader);
        });
        return;
    }
    const auto id = ReadNumber(input_, output_, kReaderId);
    if (!id) {
        return;
    }
    const auto* current = storage_.FindReader(*id);
    if (action != 3 && !current) {
        output_ << kNotFound;
        return;
    }
    if (current) {
        PrintReader(output_, *current);
        if (action == 3) {
            output_ << "Читатель с таким ID уже есть.\n";
            return;
        }
    }
    if (action == 2) {
        return;
    }
    if (action == 5) {
        commands_.RemoveReader(*id);
        output_ << "Читатель удален.\n";
        return;
    }
    auto name = ReadLine(input_, output_, "ФИО: ");
    if (!name) {
        return;
    }
    Reader reader(*id, std::move(*name));
    if (action == 3) {
        commands_.AddReader(std::move(reader));
    } else {
        commands_.UpdateReader(std::move(reader));
    }
    output_ << "Читатель сохранен.\n";
}

void Menu::PrintLoan(const Loan& loan) const {
    const auto* book = storage_.FindBook(loan.book_id());
    const auto* reader = storage_.FindReader(loan.reader_id());
    output_ << "Книга #" << loan.book_id();
    if (book) {
        output_ << " «" << book->title() << "»";
    }
    output_ << ", читатель #" << loan.reader_id();
    if (reader) {
        output_ << ' ' << reader->full_name();
    }
    output_ << ", выдана " << FormatDate(loan.issued_date()) << ", вернуть до " << FormatDate(loan.DueDate())
            << " включительно\n";
}

void Menu::ReaderLoans(bool return_all) {
    const auto id = ReadNumber(input_, output_, kReaderId);
    if (!id) {
        return;
    }
    const auto items = queries_.GetReaderLoans(*id);
    PrintList(output_, items, [this](const Loan& loan) {
        PrintLoan(loan);
    });
    if (return_all && !items.empty()) {
        const auto answer = ReadNumber(input_, output_, "Вернуть все перечисленные книги? 1. Да  0. Отмена: ", 0, 1);
        if (answer && *answer == 1) {
            commands_.ReturnAllBooks(*id);
            output_ << "Возвращено книг: " << items.size() << '\n';
        }
    }
}

void Menu::Loans(int action) {
    if (action == 1) {
        PrintList(output_, storage_.GetLoans(), [this](const Loan& loan) {
            PrintLoan(loan);
        });
        return;
    }
    if (action >= 6) {
        ReaderLoans(action == 7);
        return;
    }
    const auto book_id = ReadNumber(input_, output_, kBookId);
    if (!book_id) {
        return;
    }
    const auto* current = storage_.FindLoan(*book_id);
    if (current) {
        PrintLoan(*current);
        if (action == 3) {
            output_ << "Книга уже выдана.\n";
            return;
        }
    } else if (action != 3) {
        output_ << "Активная выдача не найдена.\n";
        return;
    }
    if (action == 2) {
        return;
    }
    if (action == 5) {
        commands_.ReturnBook(*book_id);
        output_ << "Книга возвращена.\n";
        return;
    }
    if (!storage_.FindBook(*book_id)) {
        output_ << "Книга не найдена.\n";
        return;
    }
    const auto reader_id = ReadNumber(input_, output_, kReaderId);
    if (!reader_id) {
        return;
    }
    if (!storage_.FindReader(*reader_id)) {
        output_ << "Читатель не найден.\n";
        return;
    }
    const auto names = loans_.Names();
    PrintOptions(output_, names);
    const auto choice = ReadNumber(input_, output_, "Вид выдачи (0 для отмены): ", 0, static_cast<int>(names.size()));
    if (!choice || *choice == 0) {
        return;
    }
    const auto date = ReadDate(input_, output_, "Дата выдачи (ГГГГ-ММ-ДД): ");
    if (!date) {
        return;
    }
    auto loan = loans_.Create(names[*choice - 1], *book_id, *reader_id, *date);
    if (action == 3) {
        commands_.AddLoan(std::move(loan));
    } else {
        commands_.UpdateLoan(std::move(loan));
    }
    output_ << "Выдача сохранена.\n";
    if (const auto* saved = storage_.FindLoan(*book_id)) {
        PrintLoan(*saved);
    }
}

void Menu::Search() {
    auto names = criteria_.Names();
    std::vector<std::unique_ptr<BookCriterion>> filters;
    output_ << "\nПоиск по точному совпадению. Должны выполняться все выбранные условия.\n";
    while (!names.empty()) {
        PrintOptions(output_, names);
        output_ << "0. Показать результаты\n";
        const auto choice = ReadNumber(input_, output_, "Добавить условие: ", 0, static_cast<int>(names.size()));
        if (!choice) {
            return;
        }
        if (*choice == 0) {
            break;
        }
        const auto selected = names.begin() + (*choice - 1);
        const auto value = ReadLine(input_, output_, *selected + ": ");
        if (!value) {
            return;
        }
        try {
            filters.push_back(criteria_.Create(*selected, *value));
            names.erase(selected);
        } catch (const std::invalid_argument&) {
            output_ << "Недопустимое значение для условия «" << *selected << "».\n";
        } catch (const std::runtime_error& error) {
            output_ << "Ошибка: " << error.what() << '\n';
            return;
        }
    }
    const auto books = queries_.FindBooks(filters);
    output_ << "Найдено книг: " << books.size() << '\n';
    PrintList(output_, books, [this](const Book& book) {
        PrintBook(output_, book);
    });
}

void Menu::Statistics(int action) {
    if (action == 1) {
        const auto date = ReadDate(input_, output_, "Дата проверки (ГГГГ-ММ-ДД): ");
        if (date) {
            output_ << "Просрочено выдач: " << queries_.CountOverdueLoans(*date) << '\n';
        }
    } else if (action == 2) {
        const auto average = queries_.AverageLoanDuration();
        if (average) {
            output_ << std::format("Средний срок выдачи в днях: {:.2f}\n", *average);
        } else {
            output_ << "Нет активных выдач.\n";
        }
    } else {
        const auto n = ReadNumber(input_, output_, "Сколько читателей показать? ", 0);
        if (!n) {
            return;
        }
        const auto top = queries_.TopReaders(static_cast<std::size_t>(*n));
        if (top.empty()) {
            output_ << kEmpty;
        }
        for (const auto& [id, count] : top) {
            const auto* reader = storage_.FindReader(id);
            output_ << '#' << id;
            if (reader) {
                output_ << ' ' << reader->full_name();
            }
            output_ << ", книг на руках: " << count << '\n';
        }
    }
}

}  // namespace lab06
