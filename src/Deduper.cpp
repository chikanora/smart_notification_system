//
// Created by chika on 2025/10/20.
//

#include "../include/Deduper.h"

Deduper::Deduper(Seconds window) : window_(window) {}

std::string Deduper::makeFeatKey(const std::string& feature, const std::string& channel) {
    // Separator (doubt it will appear in names)
    return channel.empty() ? feature : (feature + "@" + channel);
}

bool Deduper::withinWindow(const std::string& user, const std::string& feature, const std::string& channel) const {
    auto itU = last_.find(user);
    if (itU == last_.end()) {
        return false;
    }

    const auto key = makeFeatKey(feature, channel);
    auto itF = itU -> second.find(key);
    if (itF == itU -> second.end()) {
        return false;
    }

    const auto now = Clock::now();
    return (now - itF -> second) < window_;
}

void Deduper::markSent(const std::string& user, const std::string& feature, const std::string& channel, TimePoint now) {
    const auto key = makeFeatKey(feature, channel);
    last_[user][key] = now;
}

void Deduper::setWindow(Seconds window) {
    window_ = window;
}

Deduper::Seconds Deduper::window() const {
    return window_;
}

void Deduper::clear() {
    last_.clear();
}

bool Deduper::lastSentAt(const std::string& user, const std::string& feature, TimePoint& out, const std::string& channel) const {
    auto itU = last_.find(user);
    if (itU == last_.end()) {
        return false;
    }
    const auto key = makeFeatKey(feature, channel);
    auto itF = itU -> second.find(key);
    if (itF == itU -> second.end()) return false;
    out = itF -> second;
    return true;
}