#pragma once

#include <string>
#include <string_view>

enum class Role {
    Admin,
    Developer,
    ReadOnly,
    SecurityAuditor
};

constexpr std::string_view to_string(Role role) {
    switch (role) {
        case Role::Admin:           return "Admin";
        case Role::Developer:       return "Developer";
        case Role::ReadOnly:        return "ReadOnly";
        case Role::SecurityAuditor: return "SecurityAuditor";
    }

    return "Unknown";
}

struct User {
    std::string id;
    std::string name;
    Role role;
};