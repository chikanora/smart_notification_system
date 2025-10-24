//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_POLICY_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_POLICY_H

#include <string>
#include "User.h"

struct INotificationPolicy {
    virtual ~INotificationPolicy() = default;

    // Return true if the user is eligible to receive a notification for 'feature'
    virtual bool eligible(const User& u, const std::string& feature) const = 0;

    // Human-readable name for logging/debugging
    virtual const char* name() const = 0;
};

struct RoleOrSubscribedPolicy : public INotificationPolicy {
    bool eligible(const User& u, const std::string& feature) const override;
    const char* name() const override {
        return "RoleOrSubscribedPolicy";
    }
};

struct StrictPolicy : public INotificationPolicy {
    bool eligible(const User& u, const std::string& feature) const override;
    const char* name() const override {
        return "StrictPolicy";
    }
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_POLICY_H