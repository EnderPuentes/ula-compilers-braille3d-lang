/** @file parser.cpp
    @brief Grammar, error messages and tree printing of the braille3d parser.
*/

#include <braille3d/parser.hpp>

#include <stdexcept>

#include <braille3d/source_error.hpp>

namespace Braille3D
{
    namespace
    {
        /** The grammar of the language, one call per production. An empty
            right-hand side is an epsilon production. */
        Designar::Grammar build_grammar()
        {
            Designar::Grammar g;
            g.set_start_symbol("Program");

            g.add_production("Program", {"Declarations"});
            g.add_production("Declarations", {"Declaration", "Declarations"});
            g.add_production("Declarations", {});
            g.add_production("Declaration", {"Template"});
            g.add_production("Declaration", {"Plate"});

            g.add_production("Template", {"KW_TEMPLATE", "ID", "LBRACE",
                                          "PropertyList", "RBRACE"});
            g.add_production("PropertyList", {"Property", "PropertyList"});
            g.add_production("PropertyList", {});

            g.add_production("Plate",
                             {"KW_PLATE", "LBRACE", "PlateItemList", "RBRACE"});
            g.add_production("PlateItemList", {"PlateItem", "PlateItemList"});
            g.add_production("PlateItemList", {});
            g.add_production("PlateItem", {"Property"});
            g.add_production("PlateItem", {"Use"});
            g.add_production("PlateItem", {"TextBlock"});
            g.add_production("PlateItem", {"BrailleBlock"});

            g.add_production("Property",
                             {"KW_WIDTH", "ASSIGN", "Dimension", "SEMICOLON"});
            g.add_production("Property",
                             {"KW_HEIGHT", "ASSIGN", "Dimension", "SEMICOLON"});
            g.add_production("Property", {"KW_THICKNESS", "ASSIGN", "Dimension",
                                          "SEMICOLON"});
            g.add_production("Property",
                             {"KW_MARGIN", "ASSIGN", "Dimension", "SEMICOLON"});
            g.add_production(
                "Property", {"KW_MATERIAL", "ASSIGN", "Material", "SEMICOLON"});
            g.add_production("Dimension", {"NUMBER", "UNIT_MM"});
            g.add_production("Material", {"KW_PLA"});
            g.add_production("Material", {"KW_PETG"});
            g.add_production("Use", {"KW_USE", "ID", "SEMICOLON"});

            g.add_production("TextBlock",
                             {"KW_TEXT", "LBRACE", "TextList", "RBRACE"});
            g.add_production("TextList", {"TextProperty", "TextList"});
            g.add_production("TextList", {});
            g.add_production("TextProperty", {"Content"});
            g.add_production("TextProperty", {"Position"});
            g.add_production("TextProperty", {"KW_ORIENTATION", "ASSIGN",
                                              "Orientation", "SEMICOLON"});

            g.add_production("BrailleBlock",
                             {"KW_BRAILLE", "LBRACE", "BrailleList", "RBRACE"});
            g.add_production("BrailleList", {"BrailleProperty", "BrailleList"});
            g.add_production("BrailleList", {});
            g.add_production("BrailleProperty", {"Content"});
            g.add_production("BrailleProperty", {"Position"});
            g.add_production("BrailleProperty",
                             {"KW_RELIEF", "ASSIGN", "Dimension", "SEMICOLON"});

            g.add_production("Content",
                             {"KW_CONTENT", "ASSIGN", "STRING", "SEMICOLON"});
            g.add_production("Position", {"KW_POSITION", "ASSIGN",
                                          "PositionValue", "SEMICOLON"});
            g.add_production("PositionValue", {"KW_CENTER"});
            g.add_production("PositionValue", {"KW_LEFT"});
            g.add_production("PositionValue", {"KW_RIGHT"});
            g.add_production("PositionValue", {"KW_TOP"});
            g.add_production("PositionValue", {"KW_BOTTOM"});
            g.add_production("Orientation", {"KW_HORIZONTAL"});
            g.add_production("Orientation", {"KW_VERTICAL"});

            return g;
        }

        /** Returns the part of an LLParser message that says what was
            expected: " (expected 'X')" or " while parsing 'X'". Empty when the
            message has another format. */
        std::string error_context(const std::string& message)
        {
            const std::string marker = "at position ";
            std::string::size_type start = message.find(marker);
            if (start == std::string::npos)
            {
                return "";
            }

            start =
                message.find_first_not_of("0123456789", start + marker.size());
            if (start == std::string::npos)
            {
                return "";
            }

            const std::string rest = message.substr(start);
            if (rest.rfind(" (expected ", 0) != 0 &&
                rest.rfind(" while parsing ", 0) != 0)
            {
                return "";
            }
            return rest;
        }
    } // namespace

    void ParseTreeDeleter::operator()(Designar::ParseTreeNode* root) const
    {
        Designar::ParseTreeNode::destroy_tree(root);
    }

    ParserB3D::ParserB3D() : grammar_(build_grammar()), parser_(grammar_) {}

    ParseTree
    ParserB3D::parse(const Designar::DynArray<Designar::Token>& tokens,
                     const std::string& source_code) const
    {
        // LLParser never calls the token callback at the end of the input. A
        // sentinel token makes it do so, so the last token it saw is always
        // the one that failed.
        Designar::nat_t end = 0;
        if (!tokens.is_empty())
        {
            const Designar::Token& last = tokens[tokens.size() - 1];
            end = last.position + last.lexeme.size();
        }
        Designar::DynArray<Designar::Token> input = tokens;
        input.append(Designar::Token{Designar::Grammar::END_OF_INPUT, "", end});

        const Designar::Token* current = nullptr;
        const auto symbol_of = [&current](const Designar::Token& token)
        {
            current = &token;
            return token.name;
        };

        try
        {
            return ParseTree(parser_.parse(input, symbol_of));
        }
        catch (const std::runtime_error& error)
        {
            if (current == nullptr)
            {
                throw;
            }
            const std::string found =
                current->name == Designar::Grammar::END_OF_INPUT
                    ? "end of input"
                    : "'" + current->lexeme + "'";
            throw SyntaxError(locate(source_code, current->position),
                              "unexpected " + found +
                                  error_context(error.what()));
        }
    }

    void print_tree(const Designar::ParseTreeNode& root, std::ostream& out,
                    Designar::nat_t depth)
    {
        const Designar::ParseNodeInfo& info = root.get_key();

        out << std::string(2 * depth, ' ') << info.symbol;
        if (!info.lexeme.empty())
        {
            out << " (\"" << info.lexeme << "\")";
        }
        out << '\n';

        for (const Designar::ParseTreeNode* child = root.get_first_child();
             child != nullptr; child = child->get_right_sibling())
        {
            print_tree(*child, out, depth + 1);
        }
    }
} // namespace Braille3D
