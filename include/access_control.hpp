#pragma once

#include <string>

#include "permission.hpp"
#include "resource.hpp"
#include "user.hpp"

struct AccessResult {
    bool allowed;
    std::string reason;
};

class AccessControl {
public:
    [[nodiscard]]
    AccessResult authorize(
        const User& user,
        const Resource& resource,
        Action action
    ) const;
};