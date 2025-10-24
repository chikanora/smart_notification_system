//
// Created by chika on 2025/10/20.
//

#include "../include/User.h"

// Convert enums to readable text
std::string roleToString(Role r) {
    switch (r) {
        case Role::Admin: return "Admin";
        case Role::Editor: return "Editor";
        case Role::Viewer: return "Viewer";
    }

    // Returns unknown if it is not either of those three
    return "Unknown";
}

std::string subscriptionToString(Subscription s) {
    switch (s) {
        case Subscription::Free: return "Free";
        case Subscription::Standard: return "Standard";
        case Subscription::Premium: return "Premium";
    }

    // Returns unknown if it is not either of those three
    return "Unknown";
}