/*
 * User DONE
 * Policy DONE
 * Deduper DONE
 * Delivery DONE
 * Logger DONE
 * NotificationEngine DONE
 */

#include <iostream>
#include <vector>
#include <memory>
#include <chrono>

#include "./include/User.h"
#include "./include/Policy.h"
#include "./include/Deduper.h"
#include "./include/Delivery.h"
#include "./include/Logger.h"
#include "./include/NotificationEngine.h"

// TIP コードを<b>Run</b>するには、<shortcut actionId="Run"/> を押すか、ガターにある <icon src="AllIcons.Actions.Execute"/> アイコンをクリックします。
int main() {
    // Sample users
    std::vector<User> users {
        { "alice", true, true, Role::Admin, Subscription::Premium,
            {"manage_users", "view_reports", "edit_content" } },
        { "ronald", true, false, Role::Editor, Subscription::Standard,
            {"edit_content", "upload_files"} },
        { "john", false, false, Role::Viewer, Subscription::Free, {"view_content"} }
    };

    // Core components
    RoleOrSubscribedPolicy policy;

    // Dedup window: 15 minutes
    Deduper deduper(std::chrono::seconds{15 * 60});

    // Delivery service with an in-app channel, 3 retries
    DeliveryService delivery{3}; // Max retries
    delivery.addChannel(std::make_unique<InAppChannel>(0.85));

    // Central logger
    Logger logger;

    // Engine config
    EngineConfig cfg;
    cfg.feature = "view_reports"; // Permission gate uses this feature name
    cfg.perChannelDedupe = false; // Enable dedupe per channel (set to false to disable, set to true to enable)

    // Engine orchestration
    NotificationEngine engine(policy, deduper, delivery, logger, cfg);

    // Output
    std::cout << "=== Pass #1 ===\n";
    engine.process(users);
    logger.printTable();

    std::cout << "=== Pass #2 (dedupe demonstration) ===\n";
    engine.process(users);
    logger.printTable();

    return 0;
}