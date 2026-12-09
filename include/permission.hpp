#pragma once

#include <string_view>

enum class Action {
    Read,
    Create,
    Update,
    Delete,
    ReadLogs,
    List
};

constexpr std::string_view to_string(Action action) {
    switch (action) {
        case Action::Read:     return "READ";
        case Action::Create:   return "CREATE";
        case Action::Update:   return "UPDATE";
        case Action::Delete:   return "DELETE";
        case Action::ReadLogs: return "READ_LOGS";
        case Action::List:     return "LIST";
    }

    return "UNKNOWN";
}