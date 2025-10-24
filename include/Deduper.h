//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_DEDUPER_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_DEDUPER_H
#include <chrono>
#include <string>
#include <unordered_map>


class Deduper {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Seconds = std::chrono::seconds;

    // Construct with a dedup window (15 minutes)
    explicit Deduper(Seconds window);

    // Return true if user, feature, and channel was sent within the dedup window
    bool withinWindow(const std::string& user, const std::string& feature, const std::string& channel = "") const;

    // Mark user, feature, and channel as sent at 'now' (defaults to current time)
    void markSent(const std::string& user, const std::string& feature, const std::string& channel = "", TimePoint now = Clock::now());

    // Adjust/read the window
    void setWindow(Seconds window);
    Seconds window() const;

    // Reset all records
    void clear();

    // Retrieve the last sent time
    bool lastSentAt(const std::string& user, const std::string& feature, TimePoint& out, const std::string& channel = "") const;

private:
    // Key: user -> (feature + channel) -> last time sent
    std::unordered_map<std::string, std::unordered_map<std::string, TimePoint>> last_;

    Seconds window_;

    // Build a composite key for feature + channel so the same feature can be sent via different channels independently
    static std::string makeFeatKey(const std::string& feature, const std::string& channel);
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_DEDUPER_H