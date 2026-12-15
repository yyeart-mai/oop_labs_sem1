#include <cstddef>
#include <iostream>

#include "lab05/selection.hpp"
#include "lab05/selector.hpp"
#include "lab05/student.hpp"
#include "lab05/student_tree.hpp"

namespace lab05 {
namespace {

void PrintSelection(const Selection& selection) {
    std::cout << "Размер выборки: " << selection.size() << '\n';
    std::size_t expired{};
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (const auto student = selection[i].lock()) {
            std::cout << student->name() << ' ' << student->group() << ' ' << student->grade() << '\n';
        } else {
            std::cout << "[ссылка истекла]\n";
            ++expired;
        }
    }
    if (expired != 0) {
        std::cout << "Истекших ссылок: " << expired << '\n';
    }
}

}  // namespace
}  // namespace lab05

int main() {
    const lab05::Student students[]{
        {"Антонов", "806", 85},
        {"Гусев", "807", 75},
        {"Борисов", "807", 90},
        {"Волков", "806", 70},
        {"Ефимов", "807", 80},
        {"Дёмин", "806", 95},
    };
    lab05::StudentTree tree;
    for (const auto& student : students) {
        if (!tree.Insert(student)) {
            std::cerr << "Повторяющийся балл: " << student.grade() << '\n';
            return 1;
        }
    }

    std::cout << "Симметричный обход\n";
    lab05::PrintSelection(tree.Select(lab05::AllSelector{}));

    const auto selected = tree.Select(lab05::GradeSelector(70, 90));
    std::cout << "\nСтуденты с баллом в [70, 90)\n";
    lab05::PrintSelection(selected);

    if (!tree.Remove(lab05::Student(75))) {
        std::cerr << "Запись с баллом 75 не найдена\n";
        return 1;
    }
    std::cout << "\nИсходная выборка после удаления записи с баллом 75\n";
    lab05::PrintSelection(selected);
    return 0;
}
