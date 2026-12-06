# Third-party components and assets

## MathMLsub

`MathMLsub` is an optional, dependency-free Soie extension. Build and install it with:

    make MATHMLSUB=1

It applies basic CSS styling to a MathML presentation subset using Soie's existing CSS and layout engine. Covered elements include `mi`, `mn`, `mo`, `mrow`, `msup`, `msub`, `msubsup`, `munder`, `mover`, `munderover`, `mfrac`, `msqrt`, `mroot`, `mspace`, `mtext`, `ms`, `mtable`, `mtr`, `mtd`, `mpadded`, `mstyle`, `mphantom`, `menclose`, `semantics`, and its annotation elements.

Unicode symbols (including the radical sign) use Soie's normal glyph fallback. If installed, these math-font families are preferred by default: STIX Two Math, Latin Modern Math, XITS Math, Cambria Math, and DejaVu Math TeX Gyre. Select a preference with `SOIE_MATH_FONT`:

- `stix`
- `dejavu`
- `latin-modern`
- `xits`
- `cambria`
- `none` (serif only)
- unset or `auto` (the default fallback stack)

The fonts are not bundled, downloaded, or installed by Soie. Install them through your operating system or distribution and follow each font's license. Soie uses font family matching and glyph fallback only; it does not use OpenType MATH tables. This extension is a lightweight approximation, not a complete MathML typesetter: stretchy operators, precise mathematical metrics, and MathML accessibility semantics are not implemented.
