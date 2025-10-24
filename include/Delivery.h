//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_DELIVERY_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_DELIVERY_H
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <chrono>
#include "User.h"

// Result of a delivery attempt across channels
struct SendResult {
    bool success = false;
    std::string channelName;
    int attempts = 0;
    std::string reason;
};

// Interface for a delivery channel
struct IDeliveryChannel {
    virtual ~IDeliveryChannel() = default;

    // Return true if send succeeded
    virtual bool send(const User& u, const std::string& feature) = 0;

    // Identifier for logs
    virtual const char* name() const = 0;
};

// A simple in-app channel
class InAppChannel : public IDeliveryChannel {
public:
    explicit InAppChannel(double successProb = 0.9);

    bool send(const User& u, const std::string& feature) override;
    const char* name() const override {
        return "InApp";
    }

private:
    double successProb_;
};

// DeliveryService tries channels in order with retires and optional backoff
class DeliveryService {
public:
    using Millis = std::chrono::milliseconds;

    explicit DeliveryService(int maxRetries = 3);

    // Add a channel in the order you want it attempted
    void addChannel(std::unique_ptr<IDeliveryChannel> ch);

    // Configure an exponential backoff schedule per attempt
    void setBackoff(const std::vector<int>& backoffMs);

    // Attempt to deliver
    // If channel succeeds, stops and returns a success with the channel name
    // If fail, returns false with reason
    SendResult deliver(const User& u, const std::string& feature);

private:
    std::vector<std::unique_ptr<IDeliveryChannel>> channels_;
    int maxRetries_;
    std::vector<Millis> backoff_;

    void maybeSleepAttempt(int attemptIndex);
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_DELIVERY_H