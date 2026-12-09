#include "access_control.hpp"

AccessResult AccessControl::authorize(
    const User& user,
    const Resource& resource,
    Action action
) const {
    // Validate input
    if (user.id.empty()) {
        return {false, "Invalid user ID"};
    }

    if (resource.id.empty() || resource.type.empty()) {
        return {false, "Invalid resource"};
    }

    switch (action) {
        case Action::Read:
        case Action::Create:
        case Action::Update:
        case Action::Delete:
            break;

        default:
            return {false, "Unknown action"};
    }

    // RBAC policy
    switch (user.role) {

        case Role::Admin:
            return {true, "Admin access granted"};

        case Role::Developer:
            switch (action) {
                case Action::Read:
                case Action::Create:
                case Action::Update:
                case Action::List:
                    return {true, "Developer permission granted"};

                default:
                    return {false, "Developer cannot delete resources"};
            }
            break;

        case Role::ReadOnly:
            switch (action) {
                case Action::Read:
                case Action::List:
                    return {true, "ReadOnly permission granted"};

                default:
                    return {false, "ReadOnly role cannot modify resources"};
            }

        case Role::SecurityAuditor:
            switch (action) {
                case Action::ReadLogs:
                case Action::Read:
                    return {true, "ReadLogs permission granted"};

                default:
                    return {false, "SecurityAuditor can only read data and logs"};
            }
            break;
    }

    // Default deny
    return {false, "Access denied by default"};
}