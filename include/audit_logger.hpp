#pragma once

#include <iosfwd>

#include "access_control.hpp"

class AuditLogger {
public:
    explicit AuditLogger(std::ostream& output);

    void log(
        const User& user,
        const Resource& resource,
        Action action,
        const AccessResult& result
    ) const;

private:
    std::ostream& output_;
};