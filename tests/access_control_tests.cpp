#include <iostream>
#include <stdexcept>

#include "access_control.hpp"

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int main() {
    const AccessControl accessControl;

    const User admin{
        "admin-1", "Admin", Role::Admin
    };

    const User developer{
        "dev-1", "Developer", Role::Developer
    };

    const User reader{
        "reader-1", "Reader", Role::ReadOnly
    };

    const Resource database{
        "db-1", "database"
    };

    // Admin should be allowed to delete.
    check(
        accessControl.authorize(
            admin, database, Action::Delete
        ).allowed,
        "Admin should be allowed to delete"
    );

    // Developer should not be allowed to delete.
    check(
        !accessControl.authorize(
            developer, database, Action::Delete
        ).allowed,
        "Developer should not be allowed to delete"
    );

    // Developer should be allowed to update.
    check(
        accessControl.authorize(
            developer, database, Action::Update
        ).allowed,
        "Developer should be allowed to update"
    );

    // ReadOnly should be allowed to read.
    check(
        accessControl.authorize(
            reader, database, Action::Read
        ).allowed,
        "ReadOnly should be allowed to read"
    );

    // ReadOnly should not be allowed to update.
    check(
        !accessControl.authorize(
            reader, database, Action::Update
        ).allowed,
        "ReadOnly should not be allowed to update"
    );

    // Invalid resource should be denied.
    const Resource invalidResource{"", "database"};

    check(
        !accessControl.authorize(
            admin, invalidResource, Action::Read
        ).allowed,
        "Invalid resource should be denied"
    );

    // Unknown action should be denied.
    const auto unknownAction = static_cast<Action>(999);

    check(
        !accessControl.authorize(
            admin, database, unknownAction
        ).allowed,
        "Unknown action should be denied"
    );

    // User Admin without granted id
    const User noId{
        "", "Admin", Role::Admin
    };

    check(
        !accessControl.authorize(
            noId, database, Action::Update
        ).allowed,
        "User, even admin can not do anthing without granted ID"
    );

    auto unknownRole = static_cast<Role>(999);
    const User unknownRoleUser{
        "unknownRoleUser-1", "Admin", unknownRole
    };

    check(
        !accessControl.authorize(
            unknownRoleUser, database, Action::Update
        ).allowed,
        "Unknown Role should be denied"
    );

    std::cout << "All tests passed!\n";

    return 0;
}