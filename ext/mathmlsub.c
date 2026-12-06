/*
 * MathMLsub styles common MathML Core presentation elements with Soie's
 * CSS and inline layout. Unicode glyphs use the engine's usual font
 * fallback. STIX Two Math and other math fonts can be preferred when
 * installed. Soie reads script-shift constants from OpenType MATH where
 * available, but does not yet use its variants or assemblies for stretchy
 * operators; this remains a lightweight MathML layout subset.
 * SOIE_MATH_FONT selects stix, dejavu, latin-modern, xits or cambria;
 * unset or auto uses the fallback list.

 * unset or auto uses the fallback list. SOIE_MATHML_LEVEL enables stages
 * through multiscripts (1), operator dictionary (2), labeled rows (3),
 * and mfenced (4); SOIE_MATHML_FEATURES can selectively enable their
 * names, e.g. "multiscripts,operator-dictionary".
 *
 * -------------------------------------------------------------------------------- 
 *
 * please try with the following references for MathML and math fonts:
 *
 * https://en.wikipedia.org/wiki/Glossary_of_mathematical_symbols
 * https://en.wikipedia.org/wiki/Riemann_curvature_tensor
 * https://en.wikipedia.org/wiki/Wigner%E2%80%93Eckart_theorem
 * https://en.wikipedia.org/wiki/Clebsch%E2%80%93Gordan_coefficients
 * https://en.wikipedia.org/wiki/Einstein_field_equations
 * https://en.wikipedia.org/wiki/9-j_symbol
 * https://en.wikipedia.org/wiki/Covariant_derivative
 * https://en.wikipedia.org/wiki/3-j_symbol
 *
 * brew install --cask font-stix-two-math font-latin-modern-math font-libertinus
 * 
 * --------------------------------------------------------------------------------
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

static const char base_css[] =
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

static const char multiscripts_css[] =
	"math mmultiscripts { display: inline; }\n"
	"math mmultiscripts > [data-soie-multiscript-prescripts], "
	"math mmultiscripts > [data-soie-multiscript-postscripts] { "
	"display: inline-flex; align-items: center; vertical-align: middle; }\n"
	"math mmultiscripts > [data-soie-multiscript-prescripts] { "
	"flex-direction: row-reverse; }\n"
	"math mmultiscripts > [data-soie-multiscript-postscripts] { "
	"flex-direction: row; }\n"
	"math [data-soie-multiscript-pair] { display: inline-flex; "
	"flex-direction: column; justify-content: center; font-size: 0.72em; "
	"line-height: 0.9; }\n"
	"math [data-soie-multiscript-pair] > * { display: block; }\n"
	"math [data-soie-multiscript-role=empty] { visibility: hidden; "
	"min-width: 0.35em; }\n"
	"math mprescripts, math none { display: none; }\n"
	"math mprescripts[data-soie-prescripts] { display: none; }\n";

static const char operator_css[] =
	"math mo[data-soie-op-left=thin] { margin-left: 0.167em; }\n"
	"math mo[data-soie-op-right=thin] { margin-right: 0.167em; }\n"
	"math mo[data-soie-op-left=medium] { margin-left: 0.222em; }\n"
	"math mo[data-soie-op-right=medium] { margin-right: 0.222em; }\n"
	"math mo[data-soie-op-left=thick] { margin-left: 0.278em; }\n"
	"math mo[data-soie-op-right=thick] { margin-right: 0.278em; }\n"
	"math mo[data-soie-op-left=0] { margin-left: 0; }\n"
	"math mo[data-soie-op-right=0] { margin-right: 0; }\n"
	"math mo[data-soie-op-large=true] { font-size: 1.2em; }\n"
	"math mo[data-soie-op-fence=true] { margin: 0; }\n"
	"math mo[data-soie-op-form=prefix] { margin-right: 0.167em; }\n"
	"math mo[data-soie-op-form=postfix] { margin-left: 0.167em; }\n";

static const char mfenced_css[] =
	"math mfenced { display: inline; }\n"
	"math mo[data-soie-mfenced-delimiter] { margin: 0; }\n";

static const char mlabeledtr_css[] =
	"math mlabeledtr { display: table-row; }\n"
	"math mlabeledtr > mtd { display: table-cell; }\n"
	"math mlabeledtr > mtd[data-soie-row-label] { text-align: right; "
	"vertical-align: top; padding-right: 0.5em; }\n";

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

static int mathml_level(void)
{
	const char *enabled = getenv("SOIE_MATHML_LEVEL");
	char *end;
	long parsed;

	if (!enabled || !*enabled)
		return 4;
	parsed = strtol(enabled, &end, 10);
	return !*end && parsed >= 0 && parsed <= 4 ? (int)parsed : 4;
}

static int level_enabled(int feature)
{
	const char *features[] = { "multiscripts", "operator-dictionary",
		"mlabeledtr", "mfenced" };
	const char *enabled = getenv("SOIE_MATHML_FEATURES");
	const char *p;

	if (!enabled || !*enabled || !strcmp(enabled, "all"))
		return 1;
	if (!strcmp(enabled, "none"))
		return 0;
	p = enabled;
	while (*p) {
		const char *end = strchr(p, ',');
		size_t len = end ? (size_t)(end - p) : strlen(p);

		if (strlen(features[feature]) == len &&
		    !strncmp(p, features[feature], len))
			return 1;
		if (!end)
			break;
		p = end + 1;
	}
	return 0;
}

static char *user_css(void *data, const char *url)
{
	const char *fonts = math_font_stack();
	const char *features[] = { multiscripts_css, operator_css,
		mlabeledtr_css, mfenced_css };
	int enabled[4], i;
	size_t len = 0, off = 0;
	char *sheet;
	int n, level = mathml_level();

	(void)data;
	(void)url;
	n = snprintf(NULL, 0, base_css, fonts, fonts);
	if (n < 0)
		return NULL;
	len = (size_t)n;
	for (i = 0; i < 4; i++) {
		enabled[i] = i < level && level_enabled(i);
		if (enabled[i])
			len += strlen(features[i]);
	}
	sheet = malloc(len + 1);
	if (!sheet)
		return NULL;
	off += (size_t)snprintf(sheet + off, len + 1 - off, base_css,
		fonts, fonts);
	for (i = 0; i < 4; i++)
		if (enabled[i]) {
			size_t part = strlen(features[i]);

			memcpy(sheet + off, features[i], part);
			off += part;
		}
	sheet[off] = 0;
	return sheet;
}

static int is_math(const soie_node *node, const char *name)
{
	const char *actual;

	if (soie_node_get_type(node) != SOIE_ELEMENT ||
	    soie_element_ns(node) != SOIE_NS_MATHML)
		return 0;
	actual = soie_element_name(node);
	return !strcmp(actual, name);
}

static void mark(soie_node *node, const char *name, const char *value)
{
	soie_element_set_attr(node, name, value);
}

static soie_node *new_marked(soie_node *doc, const char *name,
	const char *attr_name, const char *value)
{
	soie_node *node = soie_element_new(doc, SOIE_NS_MATHML, name);

	mark(node, attr_name, value);
	return node;
}

static soie_node *next_element(soie_node *node)
{
	for (node = soie_node_next_sibling(node); node;
	     node = soie_node_next_sibling(node))
		if (soie_node_get_type(node) == SOIE_ELEMENT)
			return node;
	return NULL;
}

static void append_script_slot(soie_node *pair, soie_node *slot,
	const char *role)
{
	soie_node *empty;

	if (slot && !is_math(slot, "none")) {
		mark(slot, "data-soie-multiscript-role", role);
		soie_node_append(pair, slot);
		return;
	}
	if (slot)
		soie_node_remove(slot);
	empty = new_marked(soie_node_document(pair), "mrow",
		"data-soie-multiscript-role", "empty");
	soie_node_append(pair, empty);
}

static void append_script_pair(soie_node *group, soie_node *sub,
	soie_node *sup)
{
	soie_node *pair = new_marked(soie_node_document(group), "mrow",
		"data-soie-multiscript-pair", "1");

	soie_node_append(group, pair);
	append_script_slot(pair, sub, "sub");
	append_script_slot(pair, sup, "sup");
}

static void normalize_multiscripts(soie_node *node)
{
	soie_node *base = soie_node_first_child(node), *child, *next;
	soie_node *pre, *post, *group;

	if (!base || soie_element_get_attr(node,
		"data-soie-multiscripts-normalized"))
		return;
	child = soie_node_next_sibling(base);
	soie_node_remove(base);
	pre = new_marked(soie_node_document(node), "mrow",
		"data-soie-multiscript-prescripts", "1");
	post = new_marked(soie_node_document(node), "mrow",
		"data-soie-multiscript-postscripts", "1");
	group = post;
	while (child) {
		soie_node *sub, *sup;

		if (is_math(child, "mprescripts")) {
			group = pre;
			next = soie_node_next_sibling(child);
			soie_node_remove(child);
			child = next;
			continue;
		}
		sub = child;
		sup = soie_node_next_sibling(sub);
		next = sup ? soie_node_next_sibling(sup) : NULL;
		if (sup && is_math(sup, "mprescripts")) {
			next = soie_node_next_sibling(sup);
			soie_node_remove(sup);
			sup = NULL;
		}
		append_script_pair(group, sub, sup);
		if (next && is_math(next, "mprescripts"))
			group = pre;
		child = next;
	}
	soie_node_append(node, pre);
	soie_node_append(node, base);
	soie_node_append(node, post);
	mark(node, "data-soie-multiscripts-normalized", "1");
}

static size_t utf8_char_len(unsigned char c)
{
	if (c < 0x80)
		return 1;
	if ((c & 0xe0) == 0xc0)
		return 2;
	if ((c & 0xf0) == 0xe0)
		return 3;
	if ((c & 0xf8) == 0xf0)
		return 4;
	return 1;
}

static const char *utf8_next(const char *p)
{
	size_t len = utf8_char_len((unsigned char)*p);

	p += len;
	while (*p && ((unsigned char)*p & 0xc0) == 0x80)
		p++;
	return p;
}

static int is_separator_space(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static size_t separator_count(const char *s)
{
	const char *p;
	size_t count = 0;

	for (p = s; *p; p = utf8_next(p))
		if (!is_separator_space(*p))
			count++;
	return count;
}

static const char *separator_at(const char *s, size_t index, size_t *len)
{
	const char *p;

	for (p = s; *p; p = utf8_next(p))
		if (!is_separator_space(*p)) {
			if (!index--) {
				*len = utf8_char_len((unsigned char)*p);
				return p;
			}
		}
	*len = 0;
	return p;
}

static void append_delimiter(soie_node *node, const char *value,
	size_t len, const char *form)
{
	soie_node *op;

	if (!len)
		return;
	op = new_marked(soie_node_document(node), "mo",
		"data-soie-mfenced-delimiter", "1");
	mark(op, "form", form);
	mark(op, "fence", "true");
	soie_node_append(op, soie_text_new(soie_node_document(node), value, len));
	soie_node_append(node, op);
}

static void normalize_fenced(soie_node *node)
{
	const char *open = soie_element_get_attr(node, "open");
	const char *close = soie_element_get_attr(node, "close");
	const char *separators = soie_element_get_attr(node, "separators");
	soie_node *child, *next, *first_element = NULL;
	soie_node *prev_element = NULL;
	size_t sep_index = 0, sep_count;
	int seen = 0;

	if (soie_element_get_attr(node, "data-soie-mfenced-normalized"))
		return;
	mark(node, "data-soie-mfenced-normalized", "1");
	if (!open)
		open = "(";
	if (!close)
		close = ")";
	if (!separators)
		separators = ",";
	if (soie_element_get_attr(node, "open") && !*open)
		open = NULL;
	if (soie_element_get_attr(node, "close") && !*close)
		close = NULL;
	sep_count = separator_count(separators);
	for (child = soie_node_first_child(node); child;
	     child = soie_node_next_sibling(child))
		if (soie_node_get_type(child) == SOIE_ELEMENT) {
			first_element = child;
			break;
		}
	if (first_element && open) {
		soie_node *op = new_marked(soie_node_document(node), "mo",
			"data-soie-mfenced-delimiter", "1");

		mark(op, "form", "prefix");
		mark(op, "fence", "true");
		soie_node_append(op, soie_text_new(soie_node_document(node),
			open, strlen(open)));
		soie_node_insert_before(node, op, first_element);
	}
	for (child = soie_node_first_child(node); child; child = next) {
		size_t n;
		const char *sep;

		next = soie_node_next_sibling(child);
		if (soie_node_get_type(child) != SOIE_ELEMENT)
			continue;
		if (seen && sep_count) {
			sep = separator_at(separators,
				sep_index < sep_count ? sep_index : sep_count - 1,
				&n);
			sep_index++;
			if (n) {
				soie_node *op = new_marked(soie_node_document(node),
					"mo", "data-soie-mfenced-delimiter", "1");

				mark(op, "form", "infix");
				mark(op, "fence", "true");
				soie_node_append(op, soie_text_new(
					soie_node_document(node), sep, n));
				soie_node_insert_before(node, op, child);
			}
		}
		prev_element = child;
		seen++;
	}
	if (prev_element && close && *close)
		append_delimiter(node, close, strlen(close), "postfix");
}

static int one_of(const char *value, const char *const values[])
{
	int i;

	for (i = 0; values[i]; i++)
		if (!strcmp(value, values[i]))
			return 1;
	return 0;
}

static int operator_form(soie_node *node, const char *text, int position,
	int last)
{
	static const char *const prefix[] = {
		"¬", "√", "∑", "∏", "∫", "⋃", "⋂", NULL
	};
	static const char *const postfix[] = {
		"!", "‼", "°", "′", "″", "‴", NULL
	};
	const char *form = soie_element_get_attr(node, "form");

	if (form) {
		if (!strcmp(form, "prefix"))
			return 1;
		if (!strcmp(form, "postfix"))
			return 2;
		return 0;
	}
	if (one_of(text, prefix))
		return 1;
	if (one_of(text, postfix))
		return 2;
	if (!position)
		return 1;
	if (last)
		return 2;
	return 0;
}

static void normalize_operator(soie_node *node, int position)
{
	static const char *const relation[] = {
		"=", "<", ">", "≤", "≥", "≠", "≈", "∼", "≃", "≅",
		"∝", "⊂", "⊃", "⊆", "⊇", "∈", "∉", "→", "←", "↔",
		"⇒", "⇐", "⇔", "↦", NULL
	};
	static const char *const binary[] = {
		"+", "−", "-", "±", "∓", "×", "÷", "∪", "∩", "⊕",
		"⊗", "∨", "∧", NULL
	};
	static const char *const large[] = {
		"∑", "∏", "∐", "∫", "∮", "⋃", "⋂", "⋁", "⋀", NULL
	};
	static const char *const punctuation[] = { ",", ";", ":", NULL };
	static const char *const opening[] = {
		"(", "[", "{", "⟨", "⌈", "⌊", "|", "‖", NULL
	};
	static const char *const closing[] = {
		")", "]", "}", "⟩", "⌉", "⌋", "|", "‖", NULL
	};
	const char *text = NULL, *form;
	soie_node *first = soie_node_first_child(node);
	size_t len;
	char symbol[32];
	int left = 0, right = 0, form_kind;

	if (first && soie_node_get_type(first) == SOIE_TEXT) {
		text = soie_node_data(first, &len);
		if (!text || len >= sizeof(symbol))
			return;
		memcpy(symbol, text, len);
		symbol[len] = 0;
	} else {
		return;
	}
	text = symbol;
	if (soie_element_get_attr(node, "data-soie-mfenced-delimiter"))
		return;
	form_kind = operator_form(node, text, position,
		next_element(node) == NULL);
	if (form_kind == 1 || form_kind == 2)
		left = right = 1;
	else if (one_of(text, relation))
		left = right = 3;
	else if (one_of(text, binary))
		left = right = 2;
	else if (one_of(text, punctuation))
		right = 1;
	else if (one_of(text, opening) || one_of(text, closing))
		left = right = 0;
	if (form_kind == 1)
		left = 0;
	else if (form_kind == 2)
		right = 0;
	else {
		if (position == 0)
			left = 0;
		if (next_element(node) == NULL)
			right = 0;
	}
	if (left == 1)
		mark(node, "data-soie-op-left", "thin");
	else if (left == 2)
		mark(node, "data-soie-op-left", "medium");
	else if (left == 3)
		mark(node, "data-soie-op-left", "thick");
	else
		mark(node, "data-soie-op-left", "0");
	if (right == 1)
		mark(node, "data-soie-op-right", "thin");
	else if (right == 2)
		mark(node, "data-soie-op-right", "medium");
	else if (right == 3)
		mark(node, "data-soie-op-right", "thick");
	else
		mark(node, "data-soie-op-right", "0");
	if (one_of(text, large))
		mark(node, "data-soie-op-large", "true");
	if (one_of(text, opening) || one_of(text, closing))
		mark(node, "data-soie-op-fence", "true");
	form = soie_element_get_attr(node, "fence");
	if (form && !strcmp(form, "true"))
		mark(node, "data-soie-op-fence", "true");
	form = soie_element_get_attr(node, "form");
	if (form)
		mark(node, "data-soie-op-form", form);
	else if (form_kind == 1)
		mark(node, "data-soie-op-form", "prefix");
	else if (form_kind == 2)
		mark(node, "data-soie-op-form", "postfix");
	else
		mark(node, "data-soie-op-form", "infix");
}

static void normalize_operators(soie_node *root)
{
	soie_node *node, *child, *parent;
	int position;

	for (node = root; node; ) {
		if (is_math(node, "mo")) {
			parent = soie_node_parent(node);
			position = 0;
			if (parent)
				for (child = soie_node_first_child(parent); child &&
				     child != node; child = soie_node_next_sibling(child))
					if (soie_node_get_type(child) == SOIE_ELEMENT)
						position++;
			normalize_operator(node, position);
		}
		child = soie_node_first_child(node);
		if (child) {
			node = child;
			continue;
		}
		while (node != root && !soie_node_next_sibling(node))
			node = soie_node_parent(node);
		node = node == root ? NULL : soie_node_next_sibling(node);
	}
}

static void normalize_labeled_row(soie_node *node)
{
	soie_node *label = soie_node_first_child(node), *next;

	if (soie_element_get_attr(node, "data-soie-mlabeledtr-normalized"))
		return;
	mark(node, "data-soie-mlabeledtr-normalized", "1");
	for (; label; label = next) {
		next = soie_node_next_sibling(label);
		if (soie_node_get_type(label) != SOIE_ELEMENT)
			continue;
		if (is_math(label, "mtd")) {
			mark(label, "data-soie-row-label", "1");
			return;
		}
	}
}

static void document(void *data, soie_node *doc, const char *url)
{
	soie_node *node, *child;
	int level = mathml_level();

	(void)data;
	(void)url;
	for (node = doc; node; ) {
		if (level >= 1 && level_enabled(0) &&
		    is_math(node, "mmultiscripts"))
			normalize_multiscripts(node);
		else if (level >= 4 && level_enabled(3) &&
			 is_math(node, "mfenced"))
			normalize_fenced(node);
		else if (level >= 3 && level_enabled(2) &&
			 is_math(node, "mlabeledtr"))
			normalize_labeled_row(node);
		child = soie_node_first_child(node);
		if (child) {
			node = child;
			continue;
		}
		while (node != doc && !soie_node_next_sibling(node))
			node = soie_node_parent(node);
		node = node == doc ? NULL : soie_node_next_sibling(node);
	}
	if (level >= 2 && level_enabled(1))
		normalize_operators(doc);
}

static struct soie_ext_content hooks = {
	{ SOIE_EXT_ABI, sizeof(hooks), SOIE_EXT_CONTENT, "MathMLsub", NULL },
	user_css, document
};

int soie_ext_init(void)
{
	return soie_ext_register(&hooks.base);
}
