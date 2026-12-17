#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lab06 {

template <typename Base, typename... Args>
class FactoryRegistry {
public:
    using Factory = std::function<std::unique_ptr<Base>(Args...)>;

    void Register(std::string name, Factory factory);

    std::unique_ptr<Base> Create(const std::string& name, Args... args) const;

    std::vector<std::string> Names() const;

private:
    std::map<std::string, Factory> factories_;
};

template <typename Base, typename... Args>
void FactoryRegistry<Base, Args...>::Register(std::string name, Factory factory) {
    if (name.empty()) {
        throw std::invalid_argument("name cannot be empty");
    }
    if (!factory) {
        throw std::invalid_argument("factory cannot be empty");
    }

    const auto result = factories_.try_emplace(std::move(name), std::move(factory));
    if (!result.second) {
        throw std::invalid_argument("registry already has this factory");
    }
}

template <typename Base, typename... Args>
std::unique_ptr<Base> FactoryRegistry<Base, Args...>::Create(const std::string& name, Args... args) const {
    const auto& factory = factories_.at(name);
    auto result = factory(std::forward<Args>(args)...);
    if (result == nullptr) {
        throw std::runtime_error("factory returned a nullptr");
    }

    return result;
}

template <typename Base, typename... Args>
std::vector<std::string> FactoryRegistry<Base, Args...>::Names() const {
    std::vector<std::string> result;
    result.reserve(factories_.size());

    std::transform(factories_.begin(), factories_.end(), std::back_inserter(result), [](const auto& pair) {
        return pair.first;
    });

    return result;
}

}  // namespace lab06
