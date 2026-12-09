#include "audit_logger.hpp"

#include <iomanip>
#include <ostream>

AuditLogger::AuditLogger(std::ostream& output)
    : output_(output) {}

void AuditLogger::log(
    const User& user,
    const Resource& resource,
    Action action,
    const AccessResult& result
) const {

    output_
        << "user_id=" << std::quoted(user.id)
        << " role=" << to_string(user.role)
        << " action=" << to_string(action)
        << " resource_id=" << std::quoted(resource.id)
        << " decision=" << (result.allowed ? "ALLOW" : "DENY")
        << " reason=" << std::quoted(result.reason)
        << '\n';
}