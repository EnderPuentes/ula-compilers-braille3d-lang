/** @file parser.test.cpp
    @brief Automated tests of the braille3d parser (Braille3D::ParserB3D).

    Every test scans a source with the real lexer, parses the tokens and
    looks at one of two results: the printed parse tree of an accepted
    program, or the message of the Braille3D::SyntaxError of a rejected one.

    The groups cover the exact shape of the tree, every production of the
    grammar, the programs whose problems belong to the semantic phase, the
    example programs, the error messages with their line and column, the
    attributes that a block does not admit and the symbols that the grammar
    does not use.

    The harness is the one of lexer.test.cpp: begin_group() opens a group,
    check() prints one result and print_summary() prints the totals.
*/

#include <fstream>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <braille3d/lexer.hpp>
#include <braille3d/parser.hpp>
#include <braille3d/source_error.hpp>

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

    /** Prints the summary and returns the number of failed checks. */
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
        return static_cast<int>(failed_checks.size());
    }

    /** Parses `source` and returns the printed tree, or "ERROR: <reason>" so
        that a rejected program fails its check and the run goes on. */
    std::string tree_of(const Braille3D::LexerB3D& lexer,
                        const Braille3D::ParserB3D& parser,
                        const std::string& source)
    {
        try
        {
            const Braille3D::ParseTree tree =
                parser.parse(lexer.tokenize(source), source);
            std::ostringstream out;
            Braille3D::print_tree(*tree, out);
            return out.str();
        }
        catch (const std::exception& error)
        {
            return std::string("ERROR: ") + error.what();
        }
    }

    /** Returns the message of the SyntaxError of `source`, or an empty string
        if it parsed. Any other exception stops the run. */
    std::string error_of(const Braille3D::LexerB3D& lexer,
                         const Braille3D::ParserB3D& parser,
                         const std::string& source)
    {
        try
        {
            parser.parse(lexer.tokenize(source), source);
        }
        catch (const Braille3D::SyntaxError& error)
        {
            return error.what();
        }
        return "";
    }

    /** True when `tree` is not an error and holds every one of `parts`. */
    bool has(const std::string& tree, std::initializer_list<std::string> parts)
    {
        if (tree.compare(0, 6, "ERROR:") == 0)
        {
            return false;
        }
        for (const std::string& part : parts)
        {
            if (tree.find(part) == std::string::npos)
            {
                return false;
            }
        }
        return true;
    }

    /** The printed tree is compared as a whole: symbols, lexemes, order,
        indentation and the childless nodes of the epsilon productions. */
    void test_tree_shape(const Braille3D::LexerB3D& lexer,
                         const Braille3D::ParserB3D& parser)
    {
        begin_group("tree shape");

        const std::string empty = "Program\n  Declarations\n";
        check(tree_of(lexer, parser, "") == empty, "an empty source parses");
        check(tree_of(lexer, parser, "# only\n# comments\n") == empty,
              "a source with only comments parses");

        check(tree_of(lexer, parser, "PLATE {}") ==
                  "Program\n"
                  "  Declarations\n"
                  "    Declaration\n"
                  "      Plate\n"
                  "        KW_PLATE (\"PLATE\")\n"
                  "        LBRACE (\"{\")\n"
                  "        PlateItemList\n"
                  "        RBRACE (\"}\")\n"
                  "    Declarations\n",
              "an empty plate has the expected tree");

        check(tree_of(lexer, parser, "TEMPLATE a { WIDTH = 2.5mm; }") ==
                  "Program\n"
                  "  Declarations\n"
                  "    Declaration\n"
                  "      Template\n"
                  "        KW_TEMPLATE (\"TEMPLATE\")\n"
                  "        ID (\"a\")\n"
                  "        LBRACE (\"{\")\n"
                  "        PropertyList\n"
                  "          Property\n"
                  "            KW_WIDTH (\"WIDTH\")\n"
                  "            ASSIGN (\"=\")\n"
                  "            Dimension\n"
                  "              NUMBER (\"2.5\")\n"
                  "              UNIT_MM (\"mm\")\n"
                  "            SEMICOLON (\";\")\n"
                  "          PropertyList\n"
                  "        RBRACE (\"}\")\n"
                  "    Declarations\n",
              "a template with one property has the expected tree");
    }

    /** Every production of the grammar is used at least once, so a symbol
        written wrong in any of them makes a check fail. */
    void test_productions(const Braille3D::LexerB3D& lexer,
                          const Braille3D::ParserB3D& parser)
    {
        begin_group("productions");

        check(has(tree_of(lexer, parser, "TEMPLATE a {}"),
                  {"Template\n", "PropertyList\n"}),
              "an empty template parses");
        check(has(tree_of(lexer, parser, "PLATE { TEXT {} BRAILLE {} }"),
                  {"TextBlock\n", "TextList\n", "BrailleBlock\n",
                   "BrailleList\n"}),
              "empty TEXT and BRAILLE blocks parse");
        check(has(tree_of(lexer, parser, "PLATE { USE a; }"),
                  {"Use\n", "KW_USE (\"USE\")", "ID (\"a\")"}),
              "USE parses");

        const char* properties[][3] = {
            {"WIDTH", "5mm", "NUMBER (\"5\")"},
            {"HEIGHT", "6mm", "NUMBER (\"6\")"},
            {"THICKNESS", "7mm", "NUMBER (\"7\")"},
            {"MARGIN", "8mm", "NUMBER (\"8\")"},
            {"MATERIAL", "PLA", "KW_PLA (\"PLA\")"},
            {"MATERIAL", "PETG", "KW_PETG (\"PETG\")"}};
        for (const auto& property : properties)
        {
            const std::string name = property[0];
            const std::string line = name + " = " + property[1] + ";";
            const std::string leaf = "KW_" + name + " (\"" + name + "\")";

            check(has(tree_of(lexer, parser, "PLATE { " + line + " }"),
                      {"Property\n", leaf, property[2]}),
                  "PLATE admits " + line);
            check(has(tree_of(lexer, parser, "TEMPLATE a { " + line + " }"),
                      {"Property\n", leaf, property[2]}),
                  "TEMPLATE admits " + line);
        }

        const char* blocks[] = {"TEXT", "BRAILLE"};
        const char* positions[] = {"CENTER", "LEFT", "RIGHT", "TOP", "BOTTOM"};
        for (const std::string block : blocks)
        {
            check(has(tree_of(lexer, parser,
                              "PLATE { " + block + " { CONTENT = \"a\"; } }"),
                      {"Content\n", "STRING (\"\"a\"\")"}),
                  block + " admits CONTENT");
            for (const std::string position : positions)
            {
                check(has(tree_of(lexer, parser,
                                  "PLATE { " + block +
                                      " { POSITION = " + position + "; } }"),
                          {"Position\n", "PositionValue\n",
                           "KW_" + position + " (\"" + position + "\")"}),
                      block + " admits the position " + position);
            }
        }

        const char* orientations[] = {"HORIZONTAL", "VERTICAL"};
        for (const std::string orientation : orientations)
        {
            check(has(tree_of(lexer, parser,
                              "PLATE { TEXT { ORIENTATION = " + orientation +
                                  "; } }"),
                      {"Orientation\n", "KW_" + orientation}),
                  "TEXT admits the orientation " + orientation);
        }

        check(
            has(tree_of(lexer, parser, "PLATE { BRAILLE { RELIEF = 0.6mm; } }"),
                {"KW_RELIEF (\"RELIEF\")", "NUMBER (\"0.6\")"}),
            "BRAILLE admits RELIEF");

        check(has(tree_of(lexer, parser,
                          "PLATE { MATERIAL = PLA; BRAILLE { POSITION = TOP; "
                          "RELIEF = 1mm; CONTENT = \"a\"; } WIDTH = 1mm; }"),
                  {"BrailleBlock\n", "KW_WIDTH"}),
              "attributes are accepted in any order");
        check(has(tree_of(lexer, parser,
                          "TEMPLATE a {} PLATE {} TEMPLATE b {} PLATE {}"),
                  {"ID (\"a\")", "ID (\"b\")", "Plate\n"}),
              "templates and plates may be interleaved");
    }

    /** These programs are wrong for the meaning of the language, not for its
        grammar, so the parser accepts them. */
    void test_left_to_semantics(const Braille3D::LexerB3D& lexer,
                                const Braille3D::ParserB3D& parser)
    {
        begin_group("left to semantics");

        check(error_of(lexer, parser, "PLATE { WIDTH = 1mm; WIDTH = 2mm; }")
                  .empty(),
              "a repeated WIDTH parses");
        check(error_of(lexer, parser, "PLATE { USE missing; }").empty(),
              "USE of an undefined template parses");
        check(error_of(lexer, parser, "PLATE { TEXT { POSITION = TOP; } }")
                  .empty(),
              "TEXT without CONTENT parses");
    }

    /** The programs of examples/, read relative to the project root. */
    void test_examples(const Braille3D::LexerB3D& lexer,
                       const Braille3D::ParserB3D& parser)
    {
        begin_group("example programs");

        const char* files[] = {"examples/health-center.b3d",
                               "examples/room-template.b3d",
                               "examples/accessible-sign.b3d"};

        for (const std::string path : files)
        {
            std::ifstream file(path);
            std::stringstream buffer;
            buffer << file.rdbuf();

            check(!buffer.str().empty(),
                  "the example " + path + " can be read");
            check(has(tree_of(lexer, parser, buffer.str()),
                      {"Plate\n", "TextBlock\n", "BrailleBlock\n"}),
                  "the example " + path + " parses");
        }
    }

    /** The whole message: line, column, what was found and what the parser
        was doing. */
    void test_error_messages(const Braille3D::LexerB3D& lexer,
                             const Braille3D::ParserB3D& parser)
    {
        begin_group("error messages");

        struct Case
        {
            const char* source;
            const char* expected;
            const char* what;
        };
        const Case cases[] = {
            {"PLATE {\n    WIDTH = 5mm\n    HEIGHT = 5mm;\n}",
             "line 3, column 5: unexpected 'HEIGHT' (expected 'SEMICOLON')",
             "a missing ; is reported at the next token"},
            {"PLATE { TEXT { CONTENT = \"Ni\xc3\xb1os\" } }",
             "line 1, column 34: unexpected '}' (expected 'SEMICOLON')",
             "columns count characters, not bytes"},
            {"PLATE {\n    WIDTH = 5mm;\n",
             "line 2, column 17: unexpected end of input while parsing "
             "'PlateItemList'",
             "a truncated source is reported after its last token"},
            {"PLATE",
             "line 1, column 6: unexpected end of input (expected 'LBRACE')",
             "a keyword alone"},
            {"PLATE { WIDTH = 5; }",
             "line 1, column 18: unexpected ';' (expected 'UNIT_MM')",
             "a missing mm"},
            {"PLATE { WIDTH 5mm; }",
             "line 1, column 15: unexpected '5' (expected 'ASSIGN')",
             "a missing ="},
            {"TEMPLATE {}", "line 1, column 10: unexpected '{' (expected 'ID')",
             "a template without a name"},
            {"PLATE {} }",
             "line 1, column 10: unexpected '}' while parsing 'Declarations'",
             "an extra closing brace"},
            {"WIDTH = 5mm;",
             "line 1, column 1: unexpected 'WIDTH' while parsing 'Program'",
             "an attribute outside every block"}};

        for (const Case& item : cases)
        {
            check(error_of(lexer, parser, item.source) == item.expected,
                  item.what);
        }
    }

    /** Sources that must throw a SyntaxError that names the lexeme where the
        parser stopped. */
    void test_rejected(const Braille3D::LexerB3D& lexer,
                       const Braille3D::ParserB3D& parser)
    {
        begin_group("rejected programs");

        const char* cases[][2] = {
            {"PLATE { WIDTH = ; }", ";"},
            {"PLATE { TEXT { RELIEF = 1mm; } }", "RELIEF"},
            {"PLATE { BRAILLE { ORIENTATION = VERTICAL; } }", "ORIENTATION"},
            {"PLATE { CONTENT = \"a\"; }", "CONTENT"},
            {"TEMPLATE a { TEXT {} }", "TEXT"},
            {"TEMPLATE a { USE b; }", "USE"},
            {"PLATE { ( }", "("},
            {"PLATE { ) }", ")"},
            {"PLATE { , }", ","}};

        for (const auto& item : cases)
        {
            const std::string found =
                std::string("unexpected '") + item[1] + "'";
            check(error_of(lexer, parser, item[0]).find(found) !=
                      std::string::npos,
                  std::string(item[0]) + " is rejected");
        }
    }
} // namespace

/** Runs every group of tests with one lexer and one parser, prints the summary
    and returns 0 when all checks passed, or 1 otherwise. */
int main()
{
    const Braille3D::LexerB3D lexer;
    const Braille3D::ParserB3D parser;

    test_tree_shape(lexer, parser);
    test_productions(lexer, parser);
    test_left_to_semantics(lexer, parser);
    test_examples(lexer, parser);
    test_error_messages(lexer, parser);
    test_rejected(lexer, parser);

    return print_summary() > 0 ? 1 : 0;
}
