/*
 * MathMLsub styles common MathML Core presentation elements with Soie's
 * CSS and inline layout. Unicode glyphs use the engine's usual font
 * fallback. STIX Two Math and other math fonts can be preferred when
 * installed, but their OpenType MATH tables are not used: this remains
 * a lightweight approximation, not a complete MathML typesetter.
 * SOIE_MATH_FONT selects stix, dejavu, latin-modern, xits or cambria;
 * unset or auto uses the fallback list.
 *
 * Copyright (C) 2026 Ronan Cimadure <ronan.cimadure@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <soie/ext.h>

static const char default_math_fonts[] =
	"\"STIX Two Math\", \"Latin Modern Math\", \"XITS Math\", "
	"\"Cambria Math\", \"DejaVu Math TeX Gyre\", serif";
static const struct {
	const char *option;
	const char *stack;
} math_font_options[] = {
	{ "stix", "\"STIX Two Math\", \"DejaVu Math TeX Gyre\", serif" },
	{ "dejavu", "\"DejaVu Math TeX Gyre\", \"STIX Two Math\", serif" },
	{ "latin-modern", "\"Latin Modern Math\", \"STIX Two Math\", serif" },
	{ "xits", "\"XITS Math\", \"STIX Two Math\", serif" },
	{ "cambria", "\"Cambria Math\", \"STIX Two Math\", serif" },
	{ NULL, NULL }
};

static const char css[] =
	"math { display: inline; font-family: %s; }\n"
	"math mo { font-family: %s; font-style: normal; }\n"
	"math mi { font-style: italic; }\n"
	"math mn, math mrow { font-style: normal; }\n"
	"math mtext, math ms { font-family: serif; font-style: normal; }\n"
	"math msup, math msub, math msubsup, math munder, math mover, "
	"math munderover { display: inline; }\n"
	"math msup > :last-child, math msub > :last-child, "
	"math msubsup > :nth-child(n+2), math munder > :last-child, "
	"math mover > :last-child, math munderover > :nth-child(n+2) { "
	"font-size: 0.72em; }\n"
	"math msup > :last-child, math mover > :last-child { "
	"vertical-align: super; }\n"
	"math msub > :last-child, math munder > :last-child { "
	"vertical-align: sub; }\n"
	"math msubsup > :nth-child(2), "
	"math munderover > :nth-child(2) { vertical-align: sub; }\n"
	"math msubsup > :nth-child(3), "
	"math munderover > :nth-child(3) { vertical-align: super; }\n"
	"math mfrac { display: inline-block; text-align: center; "
	"vertical-align: middle; }\n"
	"math mfrac > :first-child, math mfrac > :last-child { "
	"display: block; padding: 0 0.15em; }\n"
	"math mfrac > :first-child { border-bottom: 1px solid; }\n"
	"math msqrt, math mroot { display: inline-block; "
	"border-top: 1px solid; margin-top: 0.2em; }\n"
	"math msqrt::before, math mroot::before { content: '\\221A'; }\n"
	"math mroot { position: relative; padding-left: 0.5em; }\n"
	"math mroot > :last-child { position: absolute; left: 0; top: -0.7em; "
	"font-size: 0.7em; }\n"
	"math mspace { display: inline-block; width: 0.167em; }\n"
	"math mtable { display: table; border-spacing: 0.25em 0.15em; "
	"text-align: center; }\n"
	"math mtr { display: table-row; }\n"
	"math mtd { display: table-cell; padding: 0 0.2em; }\n"
	"math mpadded { display: inline-block; vertical-align: middle; }\n"
	"math mstyle, math semantics { display: contents; }\n"
	"math mphantom { visibility: hidden; }\n"
	"math menclose { display: inline-block; border: 1px solid; }\n"
	"math semantics > annotation, math semantics > annotation-xml { "
	"display: none; }\n";

static const char *math_font_stack(void)
{
	const char *name = getenv("SOIE_MATH_FONT");
	int i;

	if (!name || !*name || !strcmp(name, "auto"))
		return default_math_fonts;
	for (i = 0; math_font_options[i].option; i++)
		if (!strcmp(name, math_font_options[i].option))
			return math_font_options[i].stack;
	if (!strcmp(name, "none"))
		return "serif";
	return default_math_fonts;
}

static char *user_css(void *data, const char *url)
{
	const char *fonts = math_font_stack();
	char *sheet;
	int n;

	(void)data;
	(void)url;
	n = snprintf(NULL, 0, css, fonts, fonts);
	if (n < 0)
		return NULL;
	sheet = malloc((size_t)n + 1);
	if (sheet)
		snprintf(sheet, (size_t)n + 1, css, fonts, fonts);
	return sheet;
}

static struct soie_ext_content hooks = {
	{ SOIE_EXT_ABI, sizeof(hooks), SOIE_EXT_CONTENT, "MathMLsub", NULL },
	user_css, NULL
};

int soie_ext_init(void)
{
	return soie_ext_register(&hooks.base);
}
