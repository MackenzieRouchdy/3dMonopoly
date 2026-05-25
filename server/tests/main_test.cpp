#include <UnitTest++/UnitTest++.h>
#include <TestReporterStdout.h>
#include <thread>
#include <chrono>
#include <unistd.h>

#include "DatabaseManager.hpp"
#include "ThreadSafeQueue.hpp"
#include "NetworkServer.hpp"
#include "LogicDispatcher.hpp"

extern "C" const char* __lsan_default_options() {
    return "detect_leaks=0";
}

// Custom reporter to stop on FIRST failure
class FailFastReporter : public UnitTest::TestReporterStdout {
public:
    virtual void ReportFailure(UnitTest::TestDetails const& details, char const* failure) override {
        printf("%s:%d: error: Failure in %s: %s\n",
               details.filename,
               details.lineNumber,
               details.testName,
               failure);

        printf("\n[FAIL-FAST] Arret immediat des tests.\n\n");
        std::_Exit(1);
    }
};

static void runSuiteOrExit(UnitTest::TestRunner& runner, const char* suiteName) {
    printf("\n>>> Execution de %s <<<\n", suiteName);

    int res = runner.RunTestsIf(
        UnitTest::Test::GetTestList(),
        suiteName,
        UnitTest::True(),
        0
    );

    if (res > 0) {
        printf("\n[FAIL] %s a echoue avec %d erreurs. Arret.\n", suiteName, res);
        std::_Exit(res);
    }
}

int main() {
    // 1. Database Check
    try {
        pqxx::connection& conn = DatabaseManager::getConnection();

        if (!conn.is_open()) {
            std::cerr << "Database not open\n";
            std::abort();
        }
    } catch (const std::exception& e) {
        std::cerr << "\n[ERREUR CRITIQUE] Impossible de joindre PostgreSQL:\n"
                  << e.what()
                  << "\n=> ALLUMEZ VOTRE BASE DE DONNÉES <= \n\n";

        std::abort();
    } catch (...) {
        std::cerr << "Unknown exception connecting to DB\n";
        std::abort();
    }

    FailFastReporter reporter;
    UnitTest::TestRunner runner(reporter);

    // ============================================================
    // 2. Tests unitaires
    // ============================================================
    //
    // Ces tests ne doivent pas dépendre du serveur WebSocket.
    // Ils sont lancés avant les tests d'intégration threadés.
    // ============================================================

    printf("\n============================================================\n");
    printf("     EXECUTION DES TESTS UNITAIRES\n");
    printf("============================================================\n");

    runSuiteOrExit(runner, "MatchUnitTests");
    runSuiteOrExit(runner, "GameStateUnitTests");
    runSuiteOrExit(runner, "PlayerUnitTests");
    runSuiteOrExit(runner, "PropertyUnitTests");
    runSuiteOrExit(runner, "RentUnitTests");
    runSuiteOrExit(runner, "JailUnitTests");
    runSuiteOrExit(runner, "HouseUnitTests");
    runSuiteOrExit(runner, "BankruptcyUnitTests");
    runSuiteOrExit(runner, "GameEndUnitTests");

    printf("\n[OK] Tous les tests unitaires sont passes.\n");

    // ============================================================
    // 3. Start server components in threads
    // ============================================================

    ThreadSafeQueue* messageQueue = new ThreadSafeQueue();
    NetworkServer* networkServer = new NetworkServer(*messageQueue, 10000);

    std::vector<IObserver*> obs = {networkServer};
    LogicDispatcher* logicDispatcher = new LogicDispatcher(*messageQueue, obs);

    std::thread networkThread([networkServer]() {
        networkServer->run();
    });

    std::thread logicThread([logicDispatcher]() {
        logicDispatcher->run();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // ============================================================
    // 4. Tests d'intégration
    // ============================================================

    printf("\n============================================================\n");
    printf("     EXECUTION DES TESTS D'INTEGRATION\n");
    printf("============================================================\n");

    runSuiteOrExit(runner, "MonopolyServerTests");
    runSuiteOrExit(runner, "ThreadedLobbySuite");
    runSuiteOrExit(runner, "ThreadedGameSuite");

    printf("\n[OK] Tous les tests sont passes.\n");

    // We don't join threads so process can exit cleanly
    networkThread.detach();
    logicThread.detach();

    std::_Exit(0);
}
