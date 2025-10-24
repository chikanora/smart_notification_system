//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_USER_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_USER_H

#include <string>
#include <vector>

// Role types
enum class Role {
    Admin, Editor, Viewer
};

// Subscription types
enum class Subscription {
    Free, Standard, Premium
};

// User model
struct User {
    std::string username;
    bool isActive;
    bool isLoggedIn;
    Role role;
    Subscription subscription;
    std::vector<std::string> permissions;
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_USER_H