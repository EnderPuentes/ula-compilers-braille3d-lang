# Analizador sintáctico

Este documento describe `Braille3D::ParserB3D`, el analizador sintáctico del lenguaje: la gramática que reconoce, los conjuntos FIRST y FOLLOW, el árbol que produce y sus errores. El código está en `include/braille3d/parser.hpp` y `src/parser.cpp`.

## 1. La clase

`ParserB3D` usa `Designar::Grammar` y `Designar::LLParser`. El constructor registra las producciones y construye la tabla LL(1). Si la gramática dejara de ser LL(1), `LLParser` lanzaría `std::domain_error`; es un error de programación y el analizador no la captura.

`parse(tokens, source_code)` recibe los tokens de `LexerB3D::tokenize(source_code)` y devuelve un `ParseTree`, un `std::unique_ptr` que libera el árbol completo al destruirse. El texto fuente se usa para calcular la línea y la columna de un error.

```cpp
const Braille3D::LexerB3D lexer;
const Braille3D::ParserB3D parser;

const Braille3D::ParseTree tree =
    parser.parse(lexer.tokenize(source), source);
Braille3D::print_tree(*tree, std::cout);
```

El analizador guarda una referencia a su propia gramática, por eso no se puede copiar ni mover. Conviene construir una sola instancia y reutilizarla.

El programa `build/braille3d` lo llama después del analizador léxico e imprime el árbol; un `SyntaxError` sale en `stderr` con la etiqueta `[Syntax error]` (ver [`lexer.md`](lexer.md), sección 4).

## 2. Gramática

La gramática se deduce de [`syntax.md`](syntax.md) y de los programas de [`examples/`](../examples/README.md). Tiene 45 producciones y 22 no terminales; `Program` es el símbolo inicial y `ε` la producción vacía. Los terminales son los nombres de token del [analizador léxico](lexer.md).

```text
Program         -> Declarations
Declarations    -> Declaration Declarations | ε
Declaration     -> Template | Plate
Template        -> KW_TEMPLATE ID LBRACE PropertyList RBRACE
PropertyList    -> Property PropertyList | ε
Plate           -> KW_PLATE LBRACE PlateItemList RBRACE
PlateItemList   -> PlateItem PlateItemList | ε
PlateItem       -> Property | Use | TextBlock | BrailleBlock
Property        -> KW_WIDTH ASSIGN Dimension SEMICOLON
                 | KW_HEIGHT ASSIGN Dimension SEMICOLON
                 | KW_THICKNESS ASSIGN Dimension SEMICOLON
                 | KW_MARGIN ASSIGN Dimension SEMICOLON
                 | KW_MATERIAL ASSIGN Material SEMICOLON
Dimension       -> NUMBER UNIT_MM
Material        -> KW_PLA | KW_PETG
Use             -> KW_USE ID SEMICOLON
TextBlock       -> KW_TEXT LBRACE TextList RBRACE
TextList        -> TextProperty TextList | ε
TextProperty    -> Content | Position | KW_ORIENTATION ASSIGN Orientation SEMICOLON
BrailleBlock    -> KW_BRAILLE LBRACE BrailleList RBRACE
BrailleList     -> BrailleProperty BrailleList | ε
BrailleProperty -> Content | Position | KW_RELIEF ASSIGN Dimension SEMICOLON
Content         -> KW_CONTENT ASSIGN STRING SEMICOLON
Position        -> KW_POSITION ASSIGN PositionValue SEMICOLON
PositionValue   -> KW_CENTER | KW_LEFT | KW_RIGHT | KW_TOP | KW_BOTTOM
Orientation     -> KW_HORIZONTAL | KW_VERTICAL
```

Los tokens `LPAREN`, `RPAREN` y `COMMA` existen en el analizador léxico, pero ninguna producción los usa.

## 3. FIRST y FOLLOW

Calculados con `Grammar::compute_first()` y `Grammar::compute_follow()`. `$` marca el fin de la entrada.

| No terminal | FIRST | FOLLOW |
| --- | --- | --- |
| `Program` | `KW_PLATE`, `KW_TEMPLATE`, `ε` | `$` |
| `Declarations` | `KW_PLATE`, `KW_TEMPLATE`, `ε` | `$` |
| `Declaration` | `KW_PLATE`, `KW_TEMPLATE` | `$`, `KW_PLATE`, `KW_TEMPLATE` |
| `Template` | `KW_TEMPLATE` | `$`, `KW_PLATE`, `KW_TEMPLATE` |
| `PropertyList` | `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_THICKNESS`, `KW_WIDTH`, `ε` | `RBRACE` |
| `Plate` | `KW_PLATE` | `$`, `KW_PLATE`, `KW_TEMPLATE` |
| `PlateItemList` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `ε` | `RBRACE` |
| `PlateItem` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `RBRACE` |
| `Property` | `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_THICKNESS`, `KW_WIDTH` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `RBRACE` |
| `Dimension` | `NUMBER` | `SEMICOLON` |
| `Material` | `KW_PETG`, `KW_PLA` | `SEMICOLON` |
| `Use` | `KW_USE` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `RBRACE` |
| `TextBlock` | `KW_TEXT` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `RBRACE` |
| `TextList` | `KW_CONTENT`, `KW_ORIENTATION`, `KW_POSITION`, `ε` | `RBRACE` |
| `TextProperty` | `KW_CONTENT`, `KW_ORIENTATION`, `KW_POSITION` | `KW_CONTENT`, `KW_ORIENTATION`, `KW_POSITION`, `RBRACE` |
| `BrailleBlock` | `KW_BRAILLE` | `KW_BRAILLE`, `KW_HEIGHT`, `KW_MARGIN`, `KW_MATERIAL`, `KW_TEXT`, `KW_THICKNESS`, `KW_USE`, `KW_WIDTH`, `RBRACE` |
| `BrailleList` | `KW_CONTENT`, `KW_POSITION`, `KW_RELIEF`, `ε` | `RBRACE` |
| `BrailleProperty` | `KW_CONTENT`, `KW_POSITION`, `KW_RELIEF` | `KW_CONTENT`, `KW_POSITION`, `KW_RELIEF`, `RBRACE` |
| `Content` | `KW_CONTENT` | `KW_CONTENT`, `KW_ORIENTATION`, `KW_POSITION`, `KW_RELIEF`, `RBRACE` |
| `Position` | `KW_POSITION` | `KW_CONTENT`, `KW_ORIENTATION`, `KW_POSITION`, `KW_RELIEF`, `RBRACE` |
| `PositionValue` | `KW_BOTTOM`, `KW_CENTER`, `KW_LEFT`, `KW_RIGHT`, `KW_TOP` | `SEMICOLON` |
| `Orientation` | `KW_HORIZONTAL`, `KW_VERTICAL` | `SEMICOLON` |

## 4. Por qué es LL(1)

Con un solo token por delante se sabe qué producción aplicar:

- En cada no terminal con varias alternativas, los conjuntos FIRST de las alternativas no comparten ningún token. Casi todas empiezan por una palabra reservada distinta.
- En los no terminales que pueden ser vacíos y tienen dos alternativas (`Declarations`, `PropertyList`, `PlateItemList`, `TextList` y `BrailleList`), el FIRST de la alternativa no vacía tampoco comparte tokens con el FOLLOW del no terminal.
- No hay recursión por la izquierda: las listas se escriben con recursión por la derecha.

## 5. Lo que queda para la fase semántica

El analizador comprueba la forma del programa, no su significado. Acepta, por ejemplo:

- un atributo repetido (dos `WIDTH` en la misma placa);
- `USE` de una plantilla que no existe;
- un bloque `TEXT` sin `CONTENT`, o una placa sin dimensiones.

## 6. Árbol sintáctico

`print_tree()` escribe un símbolo por línea, con dos espacios por nivel. Los terminales muestran su lexema entre paréntesis y comillas; el lexema de un `STRING` conserva además sus propias comillas, así que se ve como `STRING (""BASE"")`. Una producción vacía aparece como un no terminal sin hijos. El árbol de `PLATE {}` es:

```text
Program
  Declarations
    Declaration
      Plate
        KW_PLATE ("PLATE")
        LBRACE ("{")
        PlateItemList
        RBRACE ("}")
    Declarations
```

Las listas de la gramática son recursivas por la derecha: el resto de una lista es un hijo del elemento anterior. Por eso cada elemento añade un nivel de sangría y el tamaño de la salida crece con el cuadrado del número de elementos. Con programas enormes, de cientos de miles de elementos, la impresión puede agotar la pila.

## 7. Errores

El analizador se detiene en el primer error y lanza `Braille3D::SyntaxError`. El mensaje tiene la línea, la columna (contada en caracteres, no en bytes), lo que encontró y lo que esperaba o estaba analizando:

```text
line 3, column 5: unexpected 'HEIGHT' (expected 'SEMICOLON')
line 1, column 10: unexpected '}' while parsing 'Declarations'
line 1, column 6: unexpected end of input (expected 'LBRACE')
```

El error se indica en el primer token que no encaja. Por eso un `;` olvidado se reporta en el token siguiente, que suele estar en otra línea. Cuando la entrada se acaba antes de tiempo, la posición es la que sigue al último token.

Los caracteres que ningún token admite los rechaza antes el analizador léxico, con `LexicalError`.
