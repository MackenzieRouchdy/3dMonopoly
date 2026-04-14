#include <UnitTest++/UnitTest++.h>
#include <TestReporterStdout.h>

int main() {
    UnitTest::TestReporterStdout reporter;
    UnitTest::TestRunner runner(reporter);
    int res = 0;
    
    res += runner.RunTestsIf(UnitTest::Test::GetTestList(), "MonopolyServerTests", UnitTest::True(), 0);
    res += runner.RunTestsIf(UnitTest::Test::GetTestList(), "MonopolyLobbyTests", UnitTest::True(), 0);
    res += runner.RunTestsIf(UnitTest::Test::GetTestList(), "PreciseGameLoopSuite", UnitTest::True(), 0);
    
    return res;
}
