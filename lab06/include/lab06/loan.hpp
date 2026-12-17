#pragma once

#include <chrono>

namespace lab06 {

inline constexpr char kNullLoanError[] = "loan cannot be a nullptr";

class Loan {
    int book_id_;
    int reader_id_;
    std::chrono::sys_days issued_date_;

public:
    Loan(int book_id, int reader_id, std::chrono::sys_days issued_date);
    virtual ~Loan();

    int book_id() const;
    int reader_id() const;
    std::chrono::sys_days issued_date() const;

    virtual std::chrono::sys_days DueDate() const = 0;
};

class HomeLoan final : public Loan {
public:
    HomeLoan(int book_id, int reader_id, std::chrono::sys_days issued_date);

    std::chrono::sys_days DueDate() const override;
};

class ReadingRoomLoan final : public Loan {
public:
    ReadingRoomLoan(int book_id, int reader_id, std::chrono::sys_days issued_date);

    std::chrono::sys_days DueDate() const override;
};

}  // namespace lab06
