#ifndef WRAPPER_H
#define WRAPPER_H

#include <unordered_map>
#include <string>
#include <any>
#include <tuple>
#include <vector>
#include <stdexcept>
#include <type_traits>

using DefaultArgs = std::unordered_map<std::string, std::any>;

class WrapperBase {
public:
    virtual ~WrapperBase() = default;
    virtual std::any execute(const DefaultArgs& args) = 0;
};

template<typename T, typename Ret, typename... Args>
class Wrapper : public WrapperBase {
private:
    T* obj;
    Ret(T::* func)(Args...);
    std::vector<std::string> keys;

public:
    Wrapper(T* obj, Ret(T::* func)(Args...), const DefaultArgs& defaultArgs)
        : obj(obj), func(func) {
        for (const auto& [key, _] : defaultArgs) {
            keys.push_back(key);
        }
        if (keys.size() != sizeof...(Args)) {
            throw std::runtime_error("Argument count mismatch");
        }
    }

    std::any execute(const DefaultArgs& args) override {
        auto tupleArgs = collectArguments(args);
        return call(tupleArgs, std::index_sequence_for<Args...>{});
    }

private:
    template<std::size_t... Is>
    std::any call(std::tuple<Args...>& tupleArgs, std::index_sequence<Is...>) {
        if constexpr (std::is_void_v<Ret>) {
            (obj->*func)(std::get<Is>(tupleArgs)...);
            return std::any{};
        }
        else {
            Ret result = (obj->*func)(std::get<Is>(tupleArgs)...);
            return std::any(result);
        }
    }

    std::tuple<Args...> collectArguments(const DefaultArgs& args) {
        return collectHelper(args, std::index_sequence_for<Args...>{});
    }

    template<std::size_t... Is>
    std::tuple<Args...> collectHelper(const DefaultArgs& args, std::index_sequence<Is...>) {
        return std::make_tuple(
            std::any_cast<Args>(args.at(keys[Is]))...
        );
    }
};

#endif
