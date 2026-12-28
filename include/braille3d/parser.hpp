/** @file braille3d/parser.hpp
    @brief Syntax analyzer for the braille3d language, built on
    Designar::Grammar and Designar::LLParser.

    ParserB3D turns the tokens of LexerB3D into a parse tree. The grammar is
    LL(1) and parsing stops at the first error. print_tree() writes the tree
    indented, one symbol per line.
*/

#pragma once

#include <memory>
#include <ostream>
#include <string>

#include <array.hpp>
#include <grammar.hpp>
#include <llparser.hpp>

namespace Braille3D
{
    /** Frees a whole parse tree. */
    struct ParseTreeDeleter
    {
        /** Destroys `root` and all its descendants. */
        void operator()(Designar::ParseTreeNode* root) const;
    };

    /** Owning handle of a parse tree. */
    using ParseTree =
        std::unique_ptr<Designar::ParseTreeNode, ParseTreeDeleter>;

    /** Parses braille3d tokens. The grammar and its LL(1) table are built
        once, in the constructor. */
    class ParserB3D
    {
        // Declared before parser_, which keeps a reference to it.
        Designar::Grammar grammar_;
        Designar::LLParser parser_;

    public:
        /** Builds the grammar and the LL(1) table. */
        ParserB3D();

        // parser_ refers to grammar_, so the object cannot be copied or moved.
        ParserB3D(const ParserB3D&) = delete;
        ParserB3D(ParserB3D&&) = delete;
        ParserB3D& operator=(const ParserB3D&) = delete;
        ParserB3D& operator=(ParserB3D&&) = delete;

        /** Returns the parse tree of `tokens`, which must come from
            LexerB3D::tokenize(source_code).
            Throws SyntaxError (see source_error.hpp) at the first token that
            does not follow the grammar. */
        ParseTree parse(const Designar::DynArray<Designar::Token>& tokens,
                        const std::string& source_code) const;
    };

    /** Writes the tree under `root` to `out`: two spaces per level, the
        symbol, and the lexeme in parentheses on the leaves that have one.
        `depth` is the level of `root`. */
    void print_tree(const Designar::ParseTreeNode& root, std::ostream& out,
                    Designar::nat_t depth = 0);
} // namespace Braille3D
