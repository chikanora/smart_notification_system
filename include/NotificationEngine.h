//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_NOTIFICATIONENGINE_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_NOTIFICATIONENGINE_H

#include <string>
#include <vector>
#include <chrono>
#include "User.h"
#include "Policy.h"
#include "Deduper.h"
#include "Delivery.h"
#include "Logger.h"


struct EngineConfig {
    // Feature name to notify about
    std::string feature = "view_reports";

    // Optional per channel dedupe
    bool perChannelDedupe = false;
};

class NotificationEngine {
public:
    using Clock = std::chrono::steady_clock;
    using Seconds = std::chrono::seconds;

    NotificationEngine(const INotificationPolicy& policy, Deduper& deduper,
        DeliveryService& delivery, Logger& logger, EngineConfig cfg = {});

    // Run the notification pass over the user list
    void process(const std::vector<User>& users);

    // Adjust runtime
    void setFeature(const std::string& f) {
        cfg_.feature = f;
    }
    const std::string& feature() const {
        return cfg_.feature;
    }

private:
    const INotificationPolicy& policy_;
    Deduper& deduper_;
    DeliveryService& delivery_;
    Logger& logger_;
    EngineConfig cfg_;

    // Helpers that adds specific reasons for clarity
    bool checkEligibility(const User& u, std::string& outReason) const;
    bool checkDedupe(const User& u, const std::string& channelIfAny, std::string& outReason) const;
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_NOTIFICATIONENGINE_H