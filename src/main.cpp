#include <iostream>

#include "access_control.hpp"
#include "audit_logger.hpp"

int main() {

    const User alice{
        "user-001",
        "Alice",
        Role::Developer
    };

    const Resource database{
        "production-db",
        "database"
    };

    const AccessControl accessControl;
    const AuditLogger logger(std::cout);

    const auto result = accessControl.authorize(
        alice,
        database,
        Action::Delete
    );

    logger.log(
        alice,
        database,
        Action::Delete,
        result
    );

    return result.allowed ? 0 : 1;
}