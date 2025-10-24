//
// Created by chika on 2025/10/20.
//

#include "../include/NotificationEngine.h"
#include <algorithm>

NotificationEngine::NotificationEngine(const INotificationPolicy& policy, Deduper& deduper, DeliveryService& delivery, Logger& logger, EngineConfig cfg)
    : policy_(policy), deduper_(deduper), delivery_(delivery), logger_(logger), cfg_(std::move(cfg)) {}

bool NotificationEngine::checkEligibility(const User& u, std::string& outReason) const {
    // Mirror the detailed reasons used elsewhere for transparancy
    if (!u.isActive) {
        outReason = "Inactive";
        return false;
    }

    if (!u.isLoggedIn) {
        outReason = "NotLoggedIn";
        return false;
    }

    // Policy encapsulates entitlement & permission logic
    if (!policy_.eligible(u, cfg_.feature)) {
        outReason = "Ineligible";
        return false;
    }

    return true;
}

bool NotificationEngine::checkDedupe(const User& u, const std::string& channelIfAny, std::string& outReason) const {
    const std::string channelKey = cfg_.perChannelDedupe ? channelIfAny : std::string{};

    if (deduper_.withinWindow(u.username, cfg_.feature, channelKey)) {
        outReason = "Deduplicated";
        return false;
    }

    return true;
}

void NotificationEngine::process(const std::vector<User>& users) {
    for (const auto& u : users) {
        std::string reason;

        // 1) Eligibility (sequence + selection)
        if (!checkEligibility(u, reason)) {
            logger_.skipped(u.username, cfg_.feature, reason);
            continue;
        }

        // 2) Deduplication (selection)
        if (!checkDedupe(u, "", reason)) {
            logger_.skipped(u.username, cfg_.feature, reason);
            continue;
        }

        // 3) Deliver with retries, channel order, etc
        SendResult r = delivery_.deliver(u, cfg_.feature);

        if (r.success) {
            // 4) Mark dedupe after success
            const std::string channelKey = cfg_.perChannelDedupe ? r.channelName : std::string{};
            deduper_.markSent(u.username, cfg_.feature, channelKey);
            logger_.sent(u.username, cfg_.feature, r.channelName.empty() ? "InApp" : r.channelName);
        } else {
            logger_.failed(u.username, cfg_.feature, r.reason.empty() ? "RetriesExceeded" : r.reason);
        }
    }
}
