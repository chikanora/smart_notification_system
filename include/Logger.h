//
// Created by chika on 2025/10/20.
//

#ifndef ASSIGNMENT_2___NOTIFICATION_SYSTEM_LOGGER_H
#define ASSIGNMENT_2___NOTIFICATION_SYSTEM_LOGGER_H
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct LogRow {
    std::string username;
    std::string feature;
    std::string outcome;
    std::string reason;
    std::string channel;
    std::chrono::system_clock::time_point t;
};


class Logger {
public:
    using TP = std::chrono::system_clock::time_point;

    // Add a log row (timestamp defaults to now)
    void add(std::string username, std::string feature, std::string outcome, std::string reaosn,
        std::string channel = "-", TP when = std::chrono::system_clock::now());

    // Convenience helpers
    void sent(const std::string& user, const std::string& feat, const std::string& channel = "InApp");
    void skipped(const std::string& user, const std::string& feat, const std::string& reason);
    void failed(const std::string& user, const std::string& feat, const std::string& reason);

    // Output
    void printTable(std::ostream& os = std::cout) const; // fixed-width table
    void printCSV(std::ostream& os) const; // comma-separated

    // Access
    const std::vector<LogRow>& rows() const {
        return rows_;
    }
    void clear() {
        rows_.clear();
    }

private:
    std::vector<LogRow> rows_;

    static std::string timeToString(TP tp); // YYYY-MM-DD HH:MM:SS format
};


#endif //ASSIGNMENT_2___NOTIFICATION_SYSTEM_LOGGER_H