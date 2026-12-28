/** @file driver.test.cpp
    @brief Automated tests of the command-line driver (build/braille3d).

    Every test runs the built program on one file and looks at its exit code
    and at what it writes to stdout and stderr together. The program must be
    built first and the test must run from the project root: `make test` does
    both.

    The harness is the one of lexer.test.cpp: begin_group() opens a group,
    check() prints one result and print_summary() prints the totals.
*/

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include <sys/wait.h>

namespace
{
    /** Checks passed and total checks of one group of tests. */
    struct GroupResult
    {
        std::string title;
        int passed;
        int total;
    };

    /** The groups run so far, in order, for the final summary. */
    std::vector<GroupResult> groups;

    /** The failed checks, written as "<group>: <description>". */
    std::vector<std::string> failed_checks;

    /** Starts a group of tests: prints its heading and opens its counters. */
    void begin_group(const std::string& title)
    {
        std::cout << "\n== " << title << "\n";
        groups.push_back(GroupResult{title, 0, 0});
    }

    /** Records one check of the current group and prints its result. */
    void check(bool condition, const std::string& what)
    {
        GroupResult& group = groups.back();

        ++group.total;
        if (condition)
        {
            ++group.passed;
            std::cout << "  [ OK ] " << what << "\n";
        }
        else
        {
            std::cout << "  [FAIL] " << what << "\n";
            failed_checks.push_back(group.title + ": " + what);
        }
    }

    /** Prints the totals of every group and returns how many checks failed. */
    int print_summary()
    {
        int passed = 0;
        int total = 0;

        std::cout << "\n== summary\n";
        for (const GroupResult& group : groups)
        {
            std::cout << "  " << std::left << std::setw(24) << group.title
                      << group.passed << "/" << group.total << "\n";
            passed += group.passed;
            total += group.total;
        }
        std::cout << "  " << std::left << std::setw(24) << "total" << passed
                  << "/" << total << "\n";

        if (!failed_checks.empty())
        {
            std::cout << "\nfailed checks:\n";
            for (const std::string& failed : failed_checks)
            {
                std::cout << "  - " << failed << "\n";
            }
        }

        return total - passed;
    }

    /** What one run of the program produced. */
    struct Run
    {
        /** Exit code, or -1 if the program did not exit normally. */
        int status;
        /** stdout and stderr together. */
        std::string output;
    };

    /** Runs the program on `path`. */
    Run run(const std::string& path)
    {
        const std::string command = "./build/braille3d " + path + " 2>&1";
        Run result{-1, ""};

        FILE* pipe = popen(command.c_str(), "r");
        if (pipe == nullptr)
        {
            return result;
        }

        char buffer[256];
        while (std::fgets(buffer, sizeof buffer, pipe) != nullptr)
        {
            result.output += buffer;
        }

        const int wait_status = pclose(pipe);
        if (WIFEXITED(wait_status))
        {
            result.status = WEXITSTATUS(wait_status);
        }

        return result;
    }

    /** Runs the program on a temporary file under build/ that holds
        `source`. */
    Run run_source(const std::string& source)
    {
        const std::string path = "build/driver-input.b3d";

        std::ofstream(path) << source;
        const Run result = run(path);
        std::remove(path.c_str());

        return result;
    }

    /** True if `text` contains `part`. */
    bool contains(const std::string& text, const std::string& part)
    {
        return text.find(part) != std::string::npos;
    }

    void test_examples()
    {
        begin_group("example programs");

        for (const char* path :
             {"examples/health-center.b3d", "examples/room-template.b3d",
              "examples/accessible-sign.b3d"})
        {
            const Run result = run(path);
            const std::string name = path;

            check(result.status == 0, name + " exits with 0");
            check(contains(result.output, "TOKEN: KW_PLATE"),
                  name + " lists its tokens");
            check(contains(result.output, "\nProgram\n"),
                  name + " prints its parse tree");
        }
    }

    void test_source_errors()
    {
        begin_group("source errors");

        const Run lexical = run_source("PLATE @");

        check(lexical.status == 1, "a lexical error exits with 1");
        check(contains(lexical.output, "[Lexical error] line 1, column 7: "),
              "a lexical error is labelled with its position");
        check(!contains(lexical.output, "[Syntax error]") &&
                  !contains(lexical.output, "[Error]"),
              "a lexical error has no other label");

        const Run syntax = run_source("PLATE { WIDTH = 5; }");

        check(syntax.status == 1, "a syntax error exits with 1");
        check(contains(syntax.output, "[Syntax error] line 1, column 18: "),
              "a syntax error is labelled with its position");
        check(!contains(syntax.output, "[Lexical error]") &&
                  !contains(syntax.output, "[Error]"),
              "a syntax error has no other label");
    }

    void test_unreadable_files()
    {
        begin_group("unreadable files");

        for (const char* path : {"build/no-such-file.b3d", "examples/"})
        {
            const Run result = run(path);
            const std::string name = path;

            check(result.status == 1, name + " exits with 1");
            // The whole output, so no other label and no token list.
            check(result.output ==
                      "[Error] Cannot open source file: " + name + "\n",
                  name + " is reported as a file that cannot be opened");
        }
    }
} // namespace

/** Runs every group of tests, prints the summary and returns 0 when all checks
    passed, or 1 otherwise. */
int main()
{
    test_examples();
    test_source_errors();
    test_unreadable_files();

    return print_summary() > 0 ? 1 : 0;
}
