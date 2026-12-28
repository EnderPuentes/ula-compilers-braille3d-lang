/** @file braille3d/source_error.hpp
    @brief Errors that point to a line and column of a braille3d source.
*/

#pragma once

#include <stdexcept>
#include <string>

#include <types.hpp>

namespace Braille3D
{
    /** A position in a source text. */
    struct SourceLocation
    {
        /** Line number, starting at 1. */
        Designar::nat_t line;
        /** Column number in characters, starting at 1. */
        Designar::nat_t column;
    };

    /** Returns the line and column of the byte at `offset` in `source`, which
        is read as UTF-8: a multibyte character counts as one column. An
        offset past the end gives the position after the last character. */
    SourceLocation locate(const std::string& source, Designar::nat_t offset);

    /** An error at a known position of the source. what() reads
        "line L, column C: <detail>". */
    class SourceError : public std::runtime_error
    {
        SourceLocation location_;

    public:
        /** Builds the message from the position and the reason. */
        SourceError(const SourceLocation& location, const std::string& detail);

        /** Returns where the error happened. */
        const SourceLocation& location() const noexcept;
    };

    /** The source holds a character or token that no lexical rule accepts. */
    class LexicalError : public SourceError
    {
    public:
        using SourceError::SourceError;
    };

    /** The tokens of the source do not follow the grammar. */
    class SyntaxError : public SourceError
    {
    public:
        using SourceError::SourceError;
    };
} // namespace Braille3D
