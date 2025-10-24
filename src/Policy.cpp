//
// Created by chika on 2025/10/20.
//

#include "../include/Policy.h"
#include <algorithm>

// Check subscription entitlement
static inline bool isSubscribed(const User& u) {
    return u.subscription == Subscription::Standard ||
           u.subscription == Subscription::Premium;
}

// Check permission gate
static inline bool hasPermission(const User& u, const std::string& feature) {
    return std::find(u.permissions.begin(), u.permissions.end(), feature) != u.permissions.end();
}

// Role or subscription eligibility
bool RoleOrSubscribedPolicy::eligible(const User& u, const std::string& feature) const {
    // User must be active
    if (!u.isActive) {
        return false;
    }

    // User must be logged in
    if (!u.isLoggedIn) {
        return false;
    }

    bool entitled = (u.role == Role::Admin) || isSubscribed(u);

    // User must be admin OR subscribed
    if (!entitled) {
        return false;
    }

    // Must have feature permission
    if (!hasPermission(u, feature)) {
        return false;
    }

    // Return true if all passed
    return true;
}

bool StrictPolicy::eligible(const User& u, const std::string& feature) const {
    if (!u.isActive) {
        return false;
    }

    if (!u.isLoggedIn) {
        return false;
    }

    bool strictEntitled = (u.role == Role::Admin) && (u.subscription == Subscription::Premium);

    if (!strictEntitled) {
        return false;
    }

    if (!hasPermission(u, feature)) {
        return false;
    }

    return true;
}