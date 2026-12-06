# Third-party components and assets

## MathMLsub

`MathMLsub` extension applies basic CSS styling to a MathML presentation subset using Soie's existing CSS and layout engine. Covered elements include `mi`, `mn`, `mo`, `mrow`, `msup`, `msub`, `msubsup`, `munder`, `mover`, `munderover`, `mfrac`, `msqrt`, `mroot`, `mspace`, `mtext`, `ms`, `mtable`, `mtr`, `mtd`, `mpadded`, `mstyle`, `mphantom`, `menclose`, `semantics`, and its annotation elements.

 Build and install it with:

    make MATHMLSUB=1

Unicode symbols (including the radical sign) use Soie's normal glyph fallback. If installed, these math-font families are preferred by default: STIX Two Math, Latin Modern Math, XITS Math, Cambria Math, and DejaVu Math TeX Gyre. Select a preference with `SOIE_MATH_FONT`:

- `stix`
- `dejavu`
- `latin-modern`
- `xits`
- `cambria`
- `none` (serif only)
- unset or `auto` (the default fallback stack)

The fonts are not bundled, downloaded, or installed by Soie. Install them through your operating system or distribution and follow each font's license. The inline layout uses superscript/subscript shift constants from an installed font's OpenType MATH table when available. Glyph variants and assemblies for stretchy operators are not implemented; this remains a lightweight MathML layout subset, not a complete MathML typesetter. Precise math metrics and MathML accessibility semantics are not implemented.

Set `SOIE_MATHML_LEVEL` for additional staged support : 1 enables multiscripts, 2 adds the built-in operator mapping, 3 adds labeled rows, and 4 adds `mfenced` (default). `SOIE_MATHML_FEATURES` may select comma-separated feature names (`multiscripts`, `operator-dictionary`, `mlabeledtr`, `mfenced`), or `all`/`none`.
