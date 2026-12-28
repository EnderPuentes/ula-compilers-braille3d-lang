/** @file lexer.cpp
    @brief Token rules and scanning modes of the braille3d lexer.
*/

#include <braille3d/lexer.hpp>

#include <stdexcept>

#include <braille3d/source_error.hpp>

namespace Braille3D
{
    LexerB3D::LexerB3D()
    {
        setup_rules();
    }

    void LexerB3D::setup_rules()
    {
        // Designar regular expressions have no character classes, so every
        // range is written out as an explicit alternation.
        const std::string DIGIT = "(0|1|2|3|4|5|6|7|8|9)";
        const std::string LOWER = "(a|b|c|d|e|f|g|h|i|j|k|l|m|n|o|p|q|r|s|t|u|"
                                  "v|w|x|y|z)";
        const std::string UPPER = "(A|B|C|D|E|F|G|H|I|J|K|L|M|N|O|P|Q|R|S|T|U|"
                                  "V|W|X|Y|Z)";
        const std::string MIX = "(" + LOWER + "|" + UPPER + "|_)";
        const std::string ALNUM = "(" + MIX + "|" + DIGIT + ")";

        // Keywords and the unit of measure. They are registered before ID
        // because ties between equally long matches go to the rule
        // registered first.
        lexer_.add_token("KW_PLATE", "PLATE");
        lexer_.add_token("KW_BRAILLE", "BRAILLE");
        lexer_.add_token("KW_TEXT", "TEXT");
        lexer_.add_token("KW_USE", "USE");
        lexer_.add_token("KW_TEMPLATE", "TEMPLATE");
        lexer_.add_token("KW_WIDTH", "WIDTH");
        lexer_.add_token("KW_HEIGHT", "HEIGHT");
        lexer_.add_token("KW_THICKNESS", "THICKNESS");
        lexer_.add_token("KW_MARGIN", "MARGIN");
        lexer_.add_token("KW_RELIEF", "RELIEF");
        lexer_.add_token("KW_MATERIAL", "MATERIAL");
        lexer_.add_token("KW_POSITION", "POSITION");
        lexer_.add_token("KW_ORIENTATION", "ORIENTATION");
        lexer_.add_token("KW_CONTENT", "CONTENT");
        lexer_.add_token("KW_PLA", "PLA");
        lexer_.add_token("KW_PETG", "PETG");
        lexer_.add_token("KW_CENTER", "CENTER");
        lexer_.add_token("KW_LEFT", "LEFT");
        lexer_.add_token("KW_RIGHT", "RIGHT");
        lexer_.add_token("KW_TOP", "TOP");
        lexer_.add_token("KW_BOTTOM", "BOTTOM");
        lexer_.add_token("KW_HORIZONTAL", "HORIZONTAL");
        lexer_.add_token("KW_VERTICAL", "VERTICAL");

        lexer_.add_token("UNIT_MM", "mm");

        // Identifiers and literals.
        lexer_.add_token("ID", MIX + ALNUM + "*");

        const std::string number_regex =
            DIGIT + DIGIT + "*(\\." + DIGIT + DIGIT + "*)?";
        lexer_.add_token("NUMBER", number_regex);

        // Designar has no negated classes such as [^"], so the characters
        // allowed inside a string are listed explicitly, including the
        // Spanish accented vowels, the tilde n and the diaeresis u.
        const std::string str_char =
            "(" + ALNUM +
            "| |\\t|\\-|_|\\.|,|:|;|!|\\?|\\(|\\)|/|\\+|\\*|=|#|"
            "\\||á|é|í|ó|ú|Á|É|Í|Ó|Ú|ñ|Ñ|ü|Ü)";
        lexer_.add_token("STRING", "\"" + str_char + "*\"");

        // Operator and delimiters.
        lexer_.add_token("ASSIGN", "=");
        lexer_.add_token("LBRACE", "\\{");
        lexer_.add_token("RBRACE", "\\}");
        lexer_.add_token("LPAREN", "\\(");
        lexer_.add_token("RPAREN", "\\)");
        lexer_.add_token("COMMA", ",");
        lexer_.add_token("SEMICOLON", ";");

        // Ignored tokens: comments and whitespace. tokenize() filters them
        // out; tokenize_raw() keeps them.
        // A comment accepts the characters of a string plus the symbols of
        // everyday text. Only the double quote, the braces and the line
        // breaks end it.
        const std::string comment_char =
            "(" + str_char + "|'|$|%|&|@|<|>|[|]|^|~|`|\\\\|¿|¡)";
        lexer_.add_token("COMMENT", "#" + comment_char + "*");
        lexer_.add_token("WS", "( |\t|\n|\r)( |\t|\n|\r)*");
    }

    Designar::DynArray<Designar::Token>
    LexerB3D::tokenize_raw(const std::string& source_code) const
    {
        try
        {
            return lexer_.tokenize(source_code);
        }
        catch (const std::runtime_error& error)
        {
            // The library gives the byte offset only inside its message. Its
            // text is not reused: it prints one byte of the character.
            const std::string message = error.what();
            const std::string marker = "at position ";
            const std::string::size_type start = message.find(marker);
            if (start == std::string::npos)
            {
                throw; // unknown format: keep the library error
            }
            const Designar::nat_t offset =
                std::stoul(message.substr(start + marker.size()));
            throw LexicalError(locate(source_code, offset),
                               "unrecognized character or malformed token");
        }
    }

    Designar::DynArray<Designar::Token>
    LexerB3D::tokenize(const std::string& source_code) const
    {
        const Designar::DynArray<Designar::Token> all_tokens =
            tokenize_raw(source_code);
        Designar::DynArray<Designar::Token> clean_tokens;

        for (Designar::nat_t i = 0; i < all_tokens.size(); ++i)
        {
            // Whitespace and comments carry no meaning for the parser.
            if (all_tokens[i].name != "WS" && all_tokens[i].name != "COMMENT")
            {
                clean_tokens.append(all_tokens[i]);
            }
        }

        return clean_tokens;
    }
} // namespace Braille3D
