/** @file main.cpp
    @brief Command-line driver: scans and parses a braille3d source file and
    prints its tokens and its parse tree. Pass the file as the first argument.
    Errors go to stderr as one labelled line and the exit code is 1.
*/

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>

#include <braille3d/lexer.hpp>
#include <braille3d/parser.hpp>
#include <braille3d/source_error.hpp>

namespace
{
    /** Returns the whole content of the file at `filepath`.
        Throws std::runtime_error if it is not a regular file or cannot be
        opened. */
    std::string read_file(const std::string& filepath)
    {
        std::error_code error;
        std::ifstream file;
        if (std::filesystem::is_regular_file(filepath, error))
        {
            file.open(filepath);
        }

        if (!file.is_open())
        {
            throw std::runtime_error("Cannot open source file: " + filepath);
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
} // namespace

int main(int argc, char* argv[])
{
    // Without an argument, read the default example.
    const std::string filepath =
        (argc > 1) ? argv[1] : "examples/health-center.b3d";

    try
    {
        const std::string code = read_file(filepath);

        // The constructors register the token rules and build the grammar.
        const Braille3D::LexerB3D lexer;
        const Braille3D::ParserB3D parser;

        std::cout << "=== [Lexer] Scanning file: " << filepath << " ===\n\n";

        const Designar::DynArray<Designar::Token> tokens = lexer.tokenize(code);

        std::cout << "Significant tokens found: " << tokens.size() << "\n";
        std::cout << "--------------------------------------------------\n";

        for (Designar::nat_t i = 0; i < tokens.size(); ++i)
        {
            std::cout << "[" << i << "] TOKEN: " << tokens[i].name
                      << "\t | LEXEME: " << tokens[i].lexeme << "\n";
        }

        std::cout << "--------------------------------------------------\n";
        std::cout << "[OK] No lexical errors.\n\n";

        const Braille3D::ParseTree tree = parser.parse(tokens, code);

        std::cout << "=== [Parser] Parse tree ===\n\n";
        Braille3D::print_tree(*tree, std::cout);
        std::cout << "\n[OK] No syntax errors.\n";
    }
    catch (const Braille3D::LexicalError& e)
    {
        std::cerr << "[Lexical error] " << e.what() << "\n";
        return 1;
    }
    catch (const Braille3D::SyntaxError& e)
    {
        std::cerr << "[Syntax error] " << e.what() << "\n";
        return 1;
    }
    catch (const std::exception& e)
    {
        std::cerr << "[Error] " << e.what() << "\n";
        return 1;
    }

    return 0;
}
