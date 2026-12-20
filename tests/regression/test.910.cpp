#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <iostream>
#include <sstream>
#include <string>

namespace {

int g_ran = 0;
int g_checks = 0;
std::ostringstream g_capture;

void expect(bool cond, const char *what) {
    if (!cond) {
        std::cerr << "FAIL: " << what << "\n";
        ++g_checks;
    }
}

// Query flags must not execute registered tests. A normal run hits FAIL.
TEST_SUITE("query suite") {
    TEST_CASE("must not run") {
        ++g_ran;
        FAIL("query mode executed a test case");
    }
}

void prepare(doctest::Context &ctx) {
    g_capture.str("");
    g_capture.clear();
    ctx.setCout(&g_capture);
    ctx.setOption("no-colors", true);
}

} // namespace

int main(int argc, char **argv) {
    static_cast<void>(argc);
    static_cast<void>(argv);

    const int ran_before = g_ran;

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("list-test-cases", true);
        expect(ctx.shouldExit(), "setOption(list-test-cases, true) should exit");
        expect(ctx.run() == 0, "list-test-cases run failed");
        const std::string out = g_capture.str();
        expect(out.find("must not run") != std::string::npos, "list-test-cases missed the test name");
        expect(out.find("query mode executed") == std::string::npos, "list-test-cases executed the test");
    }

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("list-test-suites", true);
        expect(ctx.shouldExit(), "setOption(list-test-suites, true) should exit");
        expect(ctx.run() == 0, "list-test-suites run failed");
        expect(g_capture.str().find("query suite") != std::string::npos, "list-test-suites missed the suite");
    }

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("count", true);
        expect(ctx.shouldExit(), "setOption(count, true) should exit");
        expect(ctx.run() == 0, "count run failed");
    }

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("help", true);
        expect(ctx.shouldExit(), "setOption(help, true) should exit");
        expect(ctx.run() == 0, "help run failed");
        expect(g_capture.str().find("list-test-cases") != std::string::npos, "help text missing");
    }

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("version", true);
        expect(ctx.shouldExit(), "setOption(version, true) should exit");
        expect(ctx.run() == 0, "version run failed");
    }

    {
        doctest::Context ctx;
        prepare(ctx);
        ctx.setOption("list-reporters", true);
        expect(ctx.shouldExit(), "setOption(list-reporters, true) should exit");
        expect(ctx.run() == 0, "list-reporters run failed");
    }

    {
        doctest::Context ctx;
        ctx.setOption("ltc", true);
        expect(ctx.shouldExit(), "setOption(ltc, true) should exit");
    }

    {
        doctest::Context ctx;
        ctx.setOption("list-test-cases", false);
        expect(!ctx.shouldExit(), "setOption(list-test-cases, false) should not exit");
    }

    {
        doctest::Context ctx;
        ctx.setOption("list-test-cases", true);
        ctx.setOption("list-test-cases", false);
        expect(!ctx.shouldExit(), "turning list-test-cases back off should clear shouldExit");
    }

    {
        doctest::Context ctx;
        ctx.setOption("no-breaks", true);
        expect(!ctx.shouldExit(), "bool option no-breaks should not exit");
    }

    {
        doctest::Context ctx;
        ctx.setOption("exit", true);
        ctx.setOption("list-test-cases", false);
        expect(ctx.shouldExit(), "exit option should stay set when a query flag is false");
    }

    {
        const char *args[] = {"--list-test-cases=true"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(ctx.shouldExit(), "--list-test-cases=true should exit");
    }

    {
        const char *args[] = {"--list-test-cases=false"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(!ctx.shouldExit(), "--list-test-cases=false should not exit");
    }

    {
        const char *args[] = {"--list-test-cases"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(ctx.shouldExit(), "bare --list-test-cases should exit");
    }

    {
        const char *args[] = {"-h=yes"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(ctx.shouldExit(), "-h=yes should exit");
    }

    {
        const char *args[] = {"-?"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(ctx.shouldExit(), "-? should exit");
    }

    {
        const char *args[] = {"--exit=false", "--count=on"};
        doctest::Context ctx;
        ctx.applyCommandLine(2, args);
        expect(ctx.shouldExit(), "--count=on should exit even if --exit=false");
    }

    {
        const char *args[] = {"--help=false", "--exit=true"};
        doctest::Context ctx;
        ctx.applyCommandLine(2, args);
        expect(ctx.shouldExit(), "--exit=true should exit when help is false");
    }

    {
        const char *args[] = {"--dt-list-test-suites=1"};
        doctest::Context ctx;
        ctx.applyCommandLine(1, args);
        expect(ctx.shouldExit(), "--dt-list-test-suites=1 should exit");
    }

    expect(g_ran == ran_before, "a query run executed the test case");

    if (g_checks != 0) {
        std::cerr << g_checks << " check(s) failed\n";
        return 1;
    }
    return 0;
}
