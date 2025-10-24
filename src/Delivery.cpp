//
// Created by chika on 2025/10/20.
//

#include "../include/Delivery.h"
#include <random>
#include <thread>

InAppChannel::InAppChannel(double successProb) : successProb_(successProb) {}

bool InAppChannel::send(const User&, const std::string&) {
    // Mock delivery via RNG with success probability
    static thread_local std::mt19937 gen{std::random_device{}()};
    std::bernoulli_distribution ok(successProb_);
    return ok(gen);
}

DeliveryService::DeliveryService(int maxRetries) : maxRetries_(maxRetries) {

}

void DeliveryService::addChannel(std::unique_ptr<IDeliveryChannel> ch) {
    channels_.push_back(std::move(ch));
}

void DeliveryService::setBackoff(const std::vector<int>& backoffMs) {
    backoff_.clear();
    backoff_.reserve(backoffMs.size());

    for (int ms : backoffMs) {
        backoff_.emplace_back(std::chrono::milliseconds(ms));
    }
}

void DeliveryService::maybeSleepAttempt(int attemptIndex) {
    if (attemptIndex < 0 || attemptIndex >= static_cast<int>(backoff_.size())) {
        return;
    }

    std::this_thread::sleep_for(backoff_[attemptIndex]);
}

SendResult DeliveryService::deliver(const User& u, const std::string& feature) {
    SendResult result;

    if (channels_.empty()) {
        result.success = false;
        result.reason = "NoChannelsConfigured";
        return result;
    }

    for (const auto& ch : channels_) {
        for (int attempt = 0; attempt < maxRetries_; ++attempt) {
            ++result.attempts;
            const bool ok =  ch -> send(u, feature);

            if (ok) {
                result.success = true;
                result.channelName = ch -> name();
                result.reason = "OK";
                return result;
            }

            // Optional sleep between attempts for this channel
            maybeSleepAttempt(attempt);
        }
    }

    result.success = false;
    result.reason = "RetriesExceeded";
    return result;
}
