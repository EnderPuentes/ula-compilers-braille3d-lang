/** @file source_error.cpp
    @brief Offset to line and column conversion, and the source errors.
*/

#include <braille3d/source_error.hpp>

namespace Braille3D
{
    SourceLocation locate(const std::string& source, Designar::nat_t offset)
    {
        SourceLocation location{1, 1};

        for (Designar::nat_t i = 0; i < offset && i < source.size(); ++i)
        {
            const unsigned char byte = static_cast<unsigned char>(source[i]);

            if (byte == '\n')
            {
                ++location.line;
                location.column = 1;
            }
            // UTF-8 continuation bytes belong to the previous character.
            else if ((byte & 0xC0) != 0x80)
            {
                ++location.column;
            }
        }

        return location;
    }

    SourceError::SourceError(const SourceLocation& location,
                             const std::string& detail)
        : std::runtime_error("line " + std::to_string(location.line) +
                             ", column " + std::to_string(location.column) +
                             ": " + detail),
          location_(location)
    {
    }

    const SourceLocation& SourceError::location() const noexcept
    {
        return location_;
    }
} // namespace Braille3D
