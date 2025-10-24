//
// Created by chika on 2025/10/20.
//

#include "../include/Logger.h"
#include <sstream>

void Logger::add(std::string username, std::string feature, std::string outcome, std::string reason, std::string channel, TP when) {
    rows_.push_back(LogRow{
        std::move(username),
        std::move(feature),
        std::move(outcome),
        std::move(reason),
        std::move(channel),
        when
    });
}

void Logger::sent(const std::string& user, const std::string& feat, const std::string& channel) {
    add(user, feat, "SENT", "OK", channel);
}

void Logger::skipped(const std::string& user, const std::string& feat, const std::string& reason) {
    add(user, feat, "SKIPPED", reason, "-");
}

void Logger::failed(const std::string& user, const std::string& feat, const std::string& reason) {
    add(user, feat, "FAILED", reason, "-");
}

std::string Logger::timeToString(TP tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &tt);
#else
    localtime_r(&tt, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Logger::printTable(std::ostream& os) const {
    // Widths tuned for readability; adjust as needed
    os << std::left
       << std::setw(10) << "Time" << " "
       << std::setw(10) << "User" << " "
       << std::setw(14) << "Feature" << " "
       << std::setw(8) << "Outcome" << " "
       << std::setw(16) << "Reason" << " "
       << std::setw(8) << "Channel" << "\n";

    os << std::string(10, '-') << " "
       << std::string(10, '-') << " "
       << std::string(14, '-') << " "
       << std::string(8, '-') << " "
       << std::string(16, '-') << " "
       << std::string(8, '-') << "\n";

    for (const auto& r : rows_) {
        os << std::setw(10) << timeToString(r.t).substr(11, 8) << " " // HH:MM:SS
           << std::setw(10) << r.username << " "
           << std::setw(14) << r.feature << " "
           << std::setw(8) << r.outcome << " "
           << std::setw(16) << r.reason << " "
           << std::setw(8) << (r.channel.empty() ? " " : r.channel)
           << "\n";
    }
}

void Logger::printCSV(std::ostream& os) const {
    os << "time,username,feature,outcome,reason,channel\n";

    for (const auto& r : rows_) {
        os << timeToString(r.t) << ","
           << r.username << ","
           << r.feature << ","
           << r.outcome << ","
           << r.reason << ","
           << (r.channel.empty()? "-" : r.channel)
           << "\n";
    }
}
