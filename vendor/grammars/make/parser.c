#include "tree_sitter/parser.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif

#define LANGUAGE_VERSION 13
#define STATE_COUNT 1286
#define LARGE_STATE_COUNT 8
#define SYMBOL_COUNT 176
#define ALIAS_COUNT 5
#define TOKEN_COUNT 111
#define EXTERNAL_TOKEN_COUNT 0
#define FIELD_COUNT 24
#define MAX_ALIAS_SEQUENCE_LENGTH 9
#define PRODUCTION_ID_COUNT 80

enum {
  sym_word = 1,
  aux_sym__thing_token1 = 2,
  anon_sym_COLON = 3,
  anon_sym_AMP_COLON = 4,
  anon_sym_COLON_COLON = 5,
  aux_sym__ordinary_rule_token1 = 6,
  anon_sym_PIPE = 7,
  anon_sym_SEMI = 8,
  anon_sym_AT = 9,
  anon_sym_DASH = 10,
  anon_sym_PLUS = 11,
  anon_sym_VPATH = 12,
  anon_sym_EQ = 13,
  anon_sym_COLON_EQ = 14,
  anon_sym_COLON_COLON_EQ = 15,
  anon_sym_QMARK_EQ = 16,
  anon_sym_PLUS_EQ = 17,
  anon_sym_DOTRECIPEPREFIX = 18,
  anon_sym_BANG_EQ = 19,
  anon_sym_define = 20,
  anon_sym_endef = 21,
  anon_sym_include = 22,
  anon_sym_sinclude = 23,
  anon_sym_DASHinclude = 24,
  anon_sym_vpath = 25,
  anon_sym_export = 26,
  anon_sym_unexport = 27,
  anon_sym_override = 28,
  anon_sym_undefine = 29,
  anon_sym_private = 30,
  anon_sym_endif = 31,
  anon_sym_else = 32,
  anon_sym_ifeq = 33,
  anon_sym_ifneq = 34,
  anon_sym_ifdef = 35,
  anon_sym_ifndef = 36,
  anon_sym_LPAREN = 37,
  anon_sym_COMMA = 38,
  anon_sym_RPAREN = 39,
  anon_sym_DOLLAR = 40,
  anon_sym_DOLLAR_DOLLAR = 41,
  anon_sym_LPAREN2 = 42,
  anon_sym_LBRACE = 43,
  anon_sym_RBRACE = 44,
  aux_sym_variable_reference_token1 = 45,
  anon_sym_AT2 = 46,
  anon_sym_PERCENT = 47,
  anon_sym_LT = 48,
  anon_sym_QMARK = 49,
  anon_sym_CARET = 50,
  anon_sym_PLUS2 = 51,
  anon_sym_SLASH = 52,
  anon_sym_STAR = 53,
  anon_sym_PERCENT2 = 54,
  anon_sym_LT2 = 55,
  anon_sym_QMARK2 = 56,
  anon_sym_CARET2 = 57,
  anon_sym_SLASH2 = 58,
  anon_sym_STAR2 = 59,
  anon_sym_D = 60,
  anon_sym_F = 61,
  anon_sym_subst = 62,
  anon_sym_patsubst = 63,
  anon_sym_strip = 64,
  anon_sym_findstring = 65,
  anon_sym_filter = 66,
  anon_sym_filter_DASHout = 67,
  anon_sym_sort = 68,
  anon_sym_word = 69,
  anon_sym_words = 70,
  anon_sym_wordlist = 71,
  anon_sym_firstword = 72,
  anon_sym_lastword = 73,
  anon_sym_dir = 74,
  anon_sym_notdir = 75,
  anon_sym_suffix = 76,
  anon_sym_basename = 77,
  anon_sym_addsuffix = 78,
  anon_sym_addprefix = 79,
  anon_sym_join = 80,
  anon_sym_wildcard = 81,
  anon_sym_realpath = 82,
  anon_sym_abspath = 83,
  anon_sym_error = 84,
  anon_sym_warning = 85,
  anon_sym_info = 86,
  anon_sym_origin = 87,
  anon_sym_flavor = 88,
  anon_sym_foreach = 89,
  anon_sym_if = 90,
  anon_sym_or = 91,
  anon_sym_and = 92,
  anon_sym_call = 93,
  anon_sym_eval = 94,
  anon_sym_file = 95,
  anon_sym_value = 96,
  anon_sym_shell = 97,
  aux_sym_list_token1 = 98,
  anon_sym_COLON2 = 99,
  anon_sym_SEMI2 = 100,
  anon_sym_DQUOTE = 101,
  anon_sym_SQUOTE = 102,
  aux_sym__string_token1 = 103,
  anon_sym_RPAREN2 = 104,
  sym__recipeprefix = 105,
  sym__rawline = 106,
  aux_sym__shell_text_without_split_token1 = 107,
  anon_sym_SLASH_SLASH = 108,
  aux_sym_text_token1 = 109,
  sym_comment = 110,
  sym_makefile = 111,
  sym__thing = 112,
  sym_rule = 113,
  sym__ordinary_rule = 114,
  sym__static_pattern_rule = 115,
  sym__normal_prerequisites = 116,
  sym_recipe = 117,
  sym__attached_recipe_line = 118,
  sym__prefixed_recipe_line = 119,
  sym_recipe_line = 120,
  sym__variable_definition = 121,
  sym_VPATH_assignment = 122,
  sym_RECIPEPREFIX_assignment = 123,
  sym_variable_assignment = 124,
  sym_shell_assignment = 125,
  sym_define_directive = 126,
  sym__directive = 127,
  sym_include_directive = 128,
  sym_vpath_directive = 129,
  sym_export_directive = 130,
  sym_unexport_directive = 131,
  sym_override_directive = 132,
  sym_undefine_directive = 133,
  sym_private_directive = 134,
  sym_conditional = 135,
  sym_elsif_directive = 136,
  sym_else_directive = 137,
  sym__conditional_directives = 138,
  aux_sym__conditional_consequence = 139,
  sym_ifeq_directive = 140,
  sym_ifneq_directive = 141,
  sym_ifdef_directive = 142,
  sym_ifndef_directive = 143,
  sym__conditional_args_cmp = 144,
  sym__variable = 145,
  sym_variable_reference = 146,
  sym_substitution_reference = 147,
  sym_automatic_variable = 148,
  sym__function = 149,
  sym_function_call = 150,
  sym_arguments = 151,
  sym_shell_function = 152,
  sym_list = 153,
  sym_paths = 154,
  sym_concatenation = 155,
  sym_string = 156,
  aux_sym__string = 157,
  sym_archive = 158,
  sym__shell_text_without_split = 159,
  sym_shell_text_with_split = 160,
  sym__shell_command = 161,
  sym_text = 162,
  aux_sym_makefile_repeat1 = 163,
  aux_sym_recipe_repeat1 = 164,
  aux_sym_recipe_line_repeat1 = 165,
  aux_sym_define_directive_repeat1 = 166,
  aux_sym_conditional_repeat1 = 167,
  aux_sym_arguments_repeat1 = 168,
  aux_sym_list_repeat1 = 169,
  aux_sym_paths_repeat1 = 170,
  aux_sym_concatenation_repeat1 = 171,
  aux_sym__shell_text_without_split_repeat1 = 172,
  aux_sym__shell_text_without_split_repeat2 = 173,
  aux_sym_text_repeat1 = 174,
  aux_sym_text_repeat2 = 175,
  alias_sym_pattern_list = 176,
  alias_sym_prerequisites = 177,
  alias_sym_raw_text = 178,
  alias_sym_shell_command = 179,
  alias_sym_targets = 180,
};

static const char * const ts_symbol_names[] = {
  [ts_builtin_sym_end] = "end",
  [sym_word] = "word",
  [aux_sym__thing_token1] = "_thing_token1",
  [anon_sym_COLON] = ":",
  [anon_sym_AMP_COLON] = "&:",
  [anon_sym_COLON_COLON] = "::",
  [aux_sym__ordinary_rule_token1] = "_ordinary_rule_token1",
  [anon_sym_PIPE] = "|",
  [anon_sym_SEMI] = ";",
  [anon_sym_AT] = "@",
  [anon_sym_DASH] = "-",
  [anon_sym_PLUS] = "+",
  [anon_sym_VPATH] = "VPATH",
  [anon_sym_EQ] = "=",
  [anon_sym_COLON_EQ] = ":=",
  [anon_sym_COLON_COLON_EQ] = "::=",
  [anon_sym_QMARK_EQ] = "\?=",
  [anon_sym_PLUS_EQ] = "+=",
  [anon_sym_DOTRECIPEPREFIX] = ".RECIPEPREFIX",
  [anon_sym_BANG_EQ] = "!=",
  [anon_sym_define] = "define",
  [anon_sym_endef] = "endef",
  [anon_sym_include] = "include",
  [anon_sym_sinclude] = "sinclude",
  [anon_sym_DASHinclude] = "-include",
  [anon_sym_vpath] = "vpath",
  [anon_sym_export] = "export",
  [anon_sym_unexport] = "unexport",
  [anon_sym_override] = "override",
  [anon_sym_undefine] = "undefine",
  [anon_sym_private] = "private",
  [anon_sym_endif] = "endif",
  [anon_sym_else] = "else",
  [anon_sym_ifeq] = "ifeq",
  [anon_sym_ifneq] = "ifneq",
  [anon_sym_ifdef] = "ifdef",
  [anon_sym_ifndef] = "ifndef",
  [anon_sym_LPAREN] = "(",
  [anon_sym_COMMA] = ",",
  [anon_sym_RPAREN] = ")",
  [anon_sym_DOLLAR] = "$",
  [anon_sym_DOLLAR_DOLLAR] = "$$",
  [anon_sym_LPAREN2] = "(",
  [anon_sym_LBRACE] = "{",
  [anon_sym_RBRACE] = "}",
  [aux_sym_variable_reference_token1] = "word",
  [anon_sym_AT2] = "@",
  [anon_sym_PERCENT] = "%",
  [anon_sym_LT] = "<",
  [anon_sym_QMARK] = "\?",
  [anon_sym_CARET] = "^",
  [anon_sym_PLUS2] = "+",
  [anon_sym_SLASH] = "/",
  [anon_sym_STAR] = "*",
  [anon_sym_PERCENT2] = "%",
  [anon_sym_LT2] = "<",
  [anon_sym_QMARK2] = "\?",
  [anon_sym_CARET2] = "^",
  [anon_sym_SLASH2] = "/",
  [anon_sym_STAR2] = "*",
  [anon_sym_D] = "D",
  [anon_sym_F] = "F",
  [anon_sym_subst] = "subst",
  [anon_sym_patsubst] = "patsubst",
  [anon_sym_strip] = "strip",
  [anon_sym_findstring] = "findstring",
  [anon_sym_filter] = "filter",
  [anon_sym_filter_DASHout] = "filter-out",
  [anon_sym_sort] = "sort",
  [anon_sym_word] = "word",
  [anon_sym_words] = "words",
  [anon_sym_wordlist] = "wordlist",
  [anon_sym_firstword] = "firstword",
  [anon_sym_lastword] = "lastword",
  [anon_sym_dir] = "dir",
  [anon_sym_notdir] = "notdir",
  [anon_sym_suffix] = "suffix",
  [anon_sym_basename] = "basename",
  [anon_sym_addsuffix] = "addsuffix",
  [anon_sym_addprefix] = "addprefix",
  [anon_sym_join] = "join",
  [anon_sym_wildcard] = "wildcard",
  [anon_sym_realpath] = "realpath",
  [anon_sym_abspath] = "abspath",
  [anon_sym_error] = "error",
  [anon_sym_warning] = "warning",
  [anon_sym_info] = "info",
  [anon_sym_origin] = "origin",
  [anon_sym_flavor] = "flavor",
  [anon_sym_foreach] = "foreach",
  [anon_sym_if] = "if",
  [anon_sym_or] = "or",
  [anon_sym_and] = "and",
  [anon_sym_call] = "call",
  [anon_sym_eval] = "eval",
  [anon_sym_file] = "file",
  [anon_sym_value] = "value",
  [anon_sym_shell] = "shell",
  [aux_sym_list_token1] = "\\",
  [anon_sym_COLON2] = ":",
  [anon_sym_SEMI2] = ";",
  [anon_sym_DQUOTE] = "\"",
  [anon_sym_SQUOTE] = "'",
  [aux_sym__string_token1] = "_string_token1",
  [anon_sym_RPAREN2] = ")",
  [sym__recipeprefix] = "_recipeprefix",
  [sym__rawline] = "_rawline",
  [aux_sym__shell_text_without_split_token1] = "_shell_text_without_split_token1",
  [anon_sym_SLASH_SLASH] = "escape",
  [aux_sym_text_token1] = "text_token1",
  [sym_comment] = "comment",
  [sym_makefile] = "makefile",
  [sym__thing] = "_thing",
  [sym_rule] = "rule",
  [sym__ordinary_rule] = "_ordinary_rule",
  [sym__static_pattern_rule] = "_static_pattern_rule",
  [sym__normal_prerequisites] = "_normal_prerequisites",
  [sym_recipe] = "recipe",
  [sym__attached_recipe_line] = "_attached_recipe_line",
  [sym__prefixed_recipe_line] = "_prefixed_recipe_line",
  [sym_recipe_line] = "recipe_line",
  [sym__variable_definition] = "_variable_definition",
  [sym_VPATH_assignment] = "VPATH_assignment",
  [sym_RECIPEPREFIX_assignment] = "RECIPEPREFIX_assignment",
  [sym_variable_assignment] = "variable_assignment",
  [sym_shell_assignment] = "shell_assignment",
  [sym_define_directive] = "define_directive",
  [sym__directive] = "_directive",
  [sym_include_directive] = "include_directive",
  [sym_vpath_directive] = "vpath_directive",
  [sym_export_directive] = "export_directive",
  [sym_unexport_directive] = "unexport_directive",
  [sym_override_directive] = "override_directive",
  [sym_undefine_directive] = "undefine_directive",
  [sym_private_directive] = "private_directive",
  [sym_conditional] = "conditional",
  [sym_elsif_directive] = "elsif_directive",
  [sym_else_directive] = "else_directive",
  [sym__conditional_directives] = "_conditional_directives",
  [aux_sym__conditional_consequence] = "_conditional_consequence",
  [sym_ifeq_directive] = "ifeq_directive",
  [sym_ifneq_directive] = "ifneq_directive",
  [sym_ifdef_directive] = "ifdef_directive",
  [sym_ifndef_directive] = "ifndef_directive",
  [sym__conditional_args_cmp] = "_conditional_args_cmp",
  [sym__variable] = "_variable",
  [sym_variable_reference] = "variable_reference",
  [sym_substitution_reference] = "substitution_reference",
  [sym_automatic_variable] = "automatic_variable",
  [sym__function] = "_function",
  [sym_function_call] = "function_call",
  [sym_arguments] = "arguments",
  [sym_shell_function] = "shell_function",
  [sym_list] = "list",
  [sym_paths] = "paths",
  [sym_concatenation] = "concatenation",
  [sym_string] = "string",
  [aux_sym__string] = "_string",
  [sym_archive] = "archive",
  [sym__shell_text_without_split] = "_shell_text_without_split",
  [sym_shell_text_with_split] = "shell_text",
  [sym__shell_command] = "_shell_command",
  [sym_text] = "text",
  [aux_sym_makefile_repeat1] = "makefile_repeat1",
  [aux_sym_recipe_repeat1] = "recipe_repeat1",
  [aux_sym_recipe_line_repeat1] = "recipe_line_repeat1",
  [aux_sym_define_directive_repeat1] = "define_directive_repeat1",
  [aux_sym_conditional_repeat1] = "conditional_repeat1",
  [aux_sym_arguments_repeat1] = "arguments_repeat1",
  [aux_sym_list_repeat1] = "list_repeat1",
  [aux_sym_paths_repeat1] = "paths_repeat1",
  [aux_sym_concatenation_repeat1] = "concatenation_repeat1",
  [aux_sym__shell_text_without_split_repeat1] = "_shell_text_without_split_repeat1",
  [aux_sym__shell_text_without_split_repeat2] = "_shell_text_without_split_repeat2",
  [aux_sym_text_repeat1] = "text_repeat1",
  [aux_sym_text_repeat2] = "text_repeat2",
  [alias_sym_pattern_list] = "pattern_list",
  [alias_sym_prerequisites] = "prerequisites",
  [alias_sym_raw_text] = "raw_text",
  [alias_sym_shell_command] = "shell_command",
  [alias_sym_targets] = "targets",
};

static const TSSymbol ts_symbol_map[] = {
  [ts_builtin_sym_end] = ts_builtin_sym_end,
  [sym_word] = sym_word,
  [aux_sym__thing_token1] = aux_sym__thing_token1,
  [anon_sym_COLON] = anon_sym_COLON,
  [anon_sym_AMP_COLON] = anon_sym_AMP_COLON,
  [anon_sym_COLON_COLON] = anon_sym_COLON_COLON,
  [aux_sym__ordinary_rule_token1] = aux_sym__ordinary_rule_token1,
  [anon_sym_PIPE] = anon_sym_PIPE,
  [anon_sym_SEMI] = anon_sym_SEMI,
  [anon_sym_AT] = anon_sym_AT,
  [anon_sym_DASH] = anon_sym_DASH,
  [anon_sym_PLUS] = anon_sym_PLUS,
  [anon_sym_VPATH] = anon_sym_VPATH,
  [anon_sym_EQ] = anon_sym_EQ,
  [anon_sym_COLON_EQ] = anon_sym_COLON_EQ,
  [anon_sym_COLON_COLON_EQ] = anon_sym_COLON_COLON_EQ,
  [anon_sym_QMARK_EQ] = anon_sym_QMARK_EQ,
  [anon_sym_PLUS_EQ] = anon_sym_PLUS_EQ,
  [anon_sym_DOTRECIPEPREFIX] = anon_sym_DOTRECIPEPREFIX,
  [anon_sym_BANG_EQ] = anon_sym_BANG_EQ,
  [anon_sym_define] = anon_sym_define,
  [anon_sym_endef] = anon_sym_endef,
  [anon_sym_include] = anon_sym_include,
  [anon_sym_sinclude] = anon_sym_sinclude,
  [anon_sym_DASHinclude] = anon_sym_DASHinclude,
  [anon_sym_vpath] = anon_sym_vpath,
  [anon_sym_export] = anon_sym_export,
  [anon_sym_unexport] = anon_sym_unexport,
  [anon_sym_override] = anon_sym_override,
  [anon_sym_undefine] = anon_sym_undefine,
  [anon_sym_private] = anon_sym_private,
  [anon_sym_endif] = anon_sym_endif,
  [anon_sym_else] = anon_sym_else,
  [anon_sym_ifeq] = anon_sym_ifeq,
  [anon_sym_ifneq] = anon_sym_ifneq,
  [anon_sym_ifdef] = anon_sym_ifdef,
  [anon_sym_ifndef] = anon_sym_ifndef,
  [anon_sym_LPAREN] = anon_sym_LPAREN,
  [anon_sym_COMMA] = anon_sym_COMMA,
  [anon_sym_RPAREN] = anon_sym_RPAREN,
  [anon_sym_DOLLAR] = anon_sym_DOLLAR,
  [anon_sym_DOLLAR_DOLLAR] = anon_sym_DOLLAR_DOLLAR,
  [anon_sym_LPAREN2] = anon_sym_LPAREN,
  [anon_sym_LBRACE] = anon_sym_LBRACE,
  [anon_sym_RBRACE] = anon_sym_RBRACE,
  [aux_sym_variable_reference_token1] = sym_word,
  [anon_sym_AT2] = anon_sym_AT,
  [anon_sym_PERCENT] = anon_sym_PERCENT,
  [anon_sym_LT] = anon_sym_LT,
  [anon_sym_QMARK] = anon_sym_QMARK,
  [anon_sym_CARET] = anon_sym_CARET,
  [anon_sym_PLUS2] = anon_sym_PLUS,
  [anon_sym_SLASH] = anon_sym_SLASH,
  [anon_sym_STAR] = anon_sym_STAR,
  [anon_sym_PERCENT2] = anon_sym_PERCENT,
  [anon_sym_LT2] = anon_sym_LT,
  [anon_sym_QMARK2] = anon_sym_QMARK,
  [anon_sym_CARET2] = anon_sym_CARET,
  [anon_sym_SLASH2] = anon_sym_SLASH,
  [anon_sym_STAR2] = anon_sym_STAR,
  [anon_sym_D] = anon_sym_D,
  [anon_sym_F] = anon_sym_F,
  [anon_sym_subst] = anon_sym_subst,
  [anon_sym_patsubst] = anon_sym_patsubst,
  [anon_sym_strip] = anon_sym_strip,
  [anon_sym_findstring] = anon_sym_findstring,
  [anon_sym_filter] = anon_sym_filter,
  [anon_sym_filter_DASHout] = anon_sym_filter_DASHout,
  [anon_sym_sort] = anon_sym_sort,
  [anon_sym_word] = anon_sym_word,
  [anon_sym_words] = anon_sym_words,
  [anon_sym_wordlist] = anon_sym_wordlist,
  [anon_sym_firstword] = anon_sym_firstword,
  [anon_sym_lastword] = anon_sym_lastword,
  [anon_sym_dir] = anon_sym_dir,
  [anon_sym_notdir] = anon_sym_notdir,
  [anon_sym_suffix] = anon_sym_suffix,
  [anon_sym_basename] = anon_sym_basename,
  [anon_sym_addsuffix] = anon_sym_addsuffix,
  [anon_sym_addprefix] = anon_sym_addprefix,
  [anon_sym_join] = anon_sym_join,
  [anon_sym_wildcard] = anon_sym_wildcard,
  [anon_sym_realpath] = anon_sym_realpath,
  [anon_sym_abspath] = anon_sym_abspath,
  [anon_sym_error] = anon_sym_error,
  [anon_sym_warning] = anon_sym_warning,
  [anon_sym_info] = anon_sym_info,
  [anon_sym_origin] = anon_sym_origin,
  [anon_sym_flavor] = anon_sym_flavor,
  [anon_sym_foreach] = anon_sym_foreach,
  [anon_sym_if] = anon_sym_if,
  [anon_sym_or] = anon_sym_or,
  [anon_sym_and] = anon_sym_and,
  [anon_sym_call] = anon_sym_call,
  [anon_sym_eval] = anon_sym_eval,
  [anon_sym_file] = anon_sym_file,
  [anon_sym_value] = anon_sym_value,
  [anon_sym_shell] = anon_sym_shell,
  [aux_sym_list_token1] = aux_sym_list_token1,
  [anon_sym_COLON2] = anon_sym_COLON,
  [anon_sym_SEMI2] = anon_sym_SEMI,
  [anon_sym_DQUOTE] = anon_sym_DQUOTE,
  [anon_sym_SQUOTE] = anon_sym_SQUOTE,
  [aux_sym__string_token1] = aux_sym__string_token1,
  [anon_sym_RPAREN2] = anon_sym_RPAREN,
  [sym__recipeprefix] = sym__recipeprefix,
  [sym__rawline] = sym__rawline,
  [aux_sym__shell_text_without_split_token1] = aux_sym__shell_text_without_split_token1,
  [anon_sym_SLASH_SLASH] = anon_sym_SLASH_SLASH,
  [aux_sym_text_token1] = aux_sym_text_token1,
  [sym_comment] = sym_comment,
  [sym_makefile] = sym_makefile,
  [sym__thing] = sym__thing,
  [sym_rule] = sym_rule,
  [sym__ordinary_rule] = sym__ordinary_rule,
  [sym__static_pattern_rule] = sym__static_pattern_rule,
  [sym__normal_prerequisites] = sym__normal_prerequisites,
  [sym_recipe] = sym_recipe,
  [sym__attached_recipe_line] = sym__attached_recipe_line,
  [sym__prefixed_recipe_line] = sym__prefixed_recipe_line,
  [sym_recipe_line] = sym_recipe_line,
  [sym__variable_definition] = sym__variable_definition,
  [sym_VPATH_assignment] = sym_VPATH_assignment,
  [sym_RECIPEPREFIX_assignment] = sym_RECIPEPREFIX_assignment,
  [sym_variable_assignment] = sym_variable_assignment,
  [sym_shell_assignment] = sym_shell_assignment,
  [sym_define_directive] = sym_define_directive,
  [sym__directive] = sym__directive,
  [sym_include_directive] = sym_include_directive,
  [sym_vpath_directive] = sym_vpath_directive,
  [sym_export_directive] = sym_export_directive,
  [sym_unexport_directive] = sym_unexport_directive,
  [sym_override_directive] = sym_override_directive,
  [sym_undefine_directive] = sym_undefine_directive,
  [sym_private_directive] = sym_private_directive,
  [sym_conditional] = sym_conditional,
  [sym_elsif_directive] = sym_elsif_directive,
  [sym_else_directive] = sym_else_directive,
  [sym__conditional_directives] = sym__conditional_directives,
  [aux_sym__conditional_consequence] = aux_sym__conditional_consequence,
  [sym_ifeq_directive] = sym_ifeq_directive,
  [sym_ifneq_directive] = sym_ifneq_directive,
  [sym_ifdef_directive] = sym_ifdef_directive,
  [sym_ifndef_directive] = sym_ifndef_directive,
  [sym__conditional_args_cmp] = sym__conditional_args_cmp,
  [sym__variable] = sym__variable,
  [sym_variable_reference] = sym_variable_reference,
  [sym_substitution_reference] = sym_substitution_reference,
  [sym_automatic_variable] = sym_automatic_variable,
  [sym__function] = sym__function,
  [sym_function_call] = sym_function_call,
  [sym_arguments] = sym_arguments,
  [sym_shell_function] = sym_shell_function,
  [sym_list] = sym_list,
  [sym_paths] = sym_paths,
  [sym_concatenation] = sym_concatenation,
  [sym_string] = sym_string,
  [aux_sym__string] = aux_sym__string,
  [sym_archive] = sym_archive,
  [sym__shell_text_without_split] = sym__shell_text_without_split,
  [sym_shell_text_with_split] = sym_shell_text_with_split,
  [sym__shell_command] = sym__shell_command,
  [sym_text] = sym_text,
  [aux_sym_makefile_repeat1] = aux_sym_makefile_repeat1,
  [aux_sym_recipe_repeat1] = aux_sym_recipe_repeat1,
  [aux_sym_recipe_line_repeat1] = aux_sym_recipe_line_repeat1,
  [aux_sym_define_directive_repeat1] = aux_sym_define_directive_repeat1,
  [aux_sym_conditional_repeat1] = aux_sym_conditional_repeat1,
  [aux_sym_arguments_repeat1] = aux_sym_arguments_repeat1,
  [aux_sym_list_repeat1] = aux_sym_list_repeat1,
  [aux_sym_paths_repeat1] = aux_sym_paths_repeat1,
  [aux_sym_concatenation_repeat1] = aux_sym_concatenation_repeat1,
  [aux_sym__shell_text_without_split_repeat1] = aux_sym__shell_text_without_split_repeat1,
  [aux_sym__shell_text_without_split_repeat2] = aux_sym__shell_text_without_split_repeat2,
  [aux_sym_text_repeat1] = aux_sym_text_repeat1,
  [aux_sym_text_repeat2] = aux_sym_text_repeat2,
  [alias_sym_pattern_list] = alias_sym_pattern_list,
  [alias_sym_prerequisites] = alias_sym_prerequisites,
  [alias_sym_raw_text] = alias_sym_raw_text,
  [alias_sym_shell_command] = alias_sym_shell_command,
  [alias_sym_targets] = alias_sym_targets,
};

static const TSSymbolMetadata ts_symbol_metadata[] = {
  [ts_builtin_sym_end] = {
    .visible = false,
    .named = true,
  },
  [sym_word] = {
    .visible = true,
    .named = true,
  },
  [aux_sym__thing_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_COLON] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_AMP_COLON] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_COLON_COLON] = {
    .visible = true,
    .named = false,
  },
  [aux_sym__ordinary_rule_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_PIPE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_SEMI] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_AT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DASH] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_PLUS] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_VPATH] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_COLON_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_COLON_COLON_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_QMARK_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_PLUS_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DOTRECIPEPREFIX] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_BANG_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_define] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_endef] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_include] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_sinclude] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DASHinclude] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_vpath] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_export] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_unexport] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_override] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_undefine] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_private] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_endif] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_else] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_ifeq] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_ifneq] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_ifdef] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_ifndef] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LPAREN] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_COMMA] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RPAREN] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DOLLAR] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DOLLAR_DOLLAR] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LPAREN2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LBRACE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RBRACE] = {
    .visible = true,
    .named = false,
  },
  [aux_sym_variable_reference_token1] = {
    .visible = true,
    .named = true,
  },
  [anon_sym_AT2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_PERCENT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_QMARK] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_CARET] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_PLUS2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_SLASH] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_STAR] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_PERCENT2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LT2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_QMARK2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_CARET2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_SLASH2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_STAR2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_D] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_F] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_subst] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_patsubst] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_strip] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_findstring] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_filter] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_filter_DASHout] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_sort] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_word] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_words] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_wordlist] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_firstword] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_lastword] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_dir] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_notdir] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_suffix] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_basename] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_addsuffix] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_addprefix] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_join] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_wildcard] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_realpath] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_abspath] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_error] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_warning] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_info] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_origin] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_flavor] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_foreach] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_if] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_or] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_and] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_call] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_eval] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_file] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_value] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_shell] = {
    .visible = true,
    .named = false,
  },
  [aux_sym_list_token1] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_COLON2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_SEMI2] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DQUOTE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_SQUOTE] = {
    .visible = true,
    .named = false,
  },
  [aux_sym__string_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_RPAREN2] = {
    .visible = true,
    .named = false,
  },
  [sym__recipeprefix] = {
    .visible = false,
    .named = true,
  },
  [sym__rawline] = {
    .visible = false,
    .named = true,
  },
  [aux_sym__shell_text_without_split_token1] = {
    .visible = false,
    .named = false,
  },
  [anon_sym_SLASH_SLASH] = {
    .visible = true,
    .named = true,
  },
  [aux_sym_text_token1] = {
    .visible = false,
    .named = false,
  },
  [sym_comment] = {
    .visible = true,
    .named = true,
  },
  [sym_makefile] = {
    .visible = true,
    .named = true,
  },
  [sym__thing] = {
    .visible = false,
    .named = true,
  },
  [sym_rule] = {
    .visible = true,
    .named = true,
  },
  [sym__ordinary_rule] = {
    .visible = false,
    .named = true,
  },
  [sym__static_pattern_rule] = {
    .visible = false,
    .named = true,
  },
  [sym__normal_prerequisites] = {
    .visible = false,
    .named = true,
  },
  [sym_recipe] = {
    .visible = true,
    .named = true,
  },
  [sym__attached_recipe_line] = {
    .visible = false,
    .named = true,
  },
  [sym__prefixed_recipe_line] = {
    .visible = false,
    .named = true,
  },
  [sym_recipe_line] = {
    .visible = true,
    .named = true,
  },
  [sym__variable_definition] = {
    .visible = false,
    .named = true,
  },
  [sym_VPATH_assignment] = {
    .visible = true,
    .named = true,
  },
  [sym_RECIPEPREFIX_assignment] = {
    .visible = true,
    .named = true,
  },
  [sym_variable_assignment] = {
    .visible = true,
    .named = true,
  },
  [sym_shell_assignment] = {
    .visible = true,
    .named = true,
  },
  [sym_define_directive] = {
    .visible = true,
    .named = true,
  },
  [sym__directive] = {
    .visible = false,
    .named = true,
  },
  [sym_include_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_vpath_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_export_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_unexport_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_override_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_undefine_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_private_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_conditional] = {
    .visible = true,
    .named = true,
  },
  [sym_elsif_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_else_directive] = {
    .visible = true,
    .named = true,
  },
  [sym__conditional_directives] = {
    .visible = false,
    .named = true,
  },
  [aux_sym__conditional_consequence] = {
    .visible = false,
    .named = false,
  },
  [sym_ifeq_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_ifneq_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_ifdef_directive] = {
    .visible = true,
    .named = true,
  },
  [sym_ifndef_directive] = {
    .visible = true,
    .named = true,
  },
  [sym__conditional_args_cmp] = {
    .visible = false,
    .named = true,
  },
  [sym__variable] = {
    .visible = false,
    .named = true,
  },
  [sym_variable_reference] = {
    .visible = true,
    .named = true,
  },
  [sym_substitution_reference] = {
    .visible = true,
    .named = true,
  },
  [sym_automatic_variable] = {
    .visible = true,
    .named = true,
  },
  [sym__function] = {
    .visible = false,
    .named = true,
  },
  [sym_function_call] = {
    .visible = true,
    .named = true,
  },
  [sym_arguments] = {
    .visible = true,
    .named = true,
  },
  [sym_shell_function] = {
    .visible = true,
    .named = true,
  },
  [sym_list] = {
    .visible = true,
    .named = true,
  },
  [sym_paths] = {
    .visible = true,
    .named = true,
  },
  [sym_concatenation] = {
    .visible = true,
    .named = true,
  },
  [sym_string] = {
    .visible = true,
    .named = true,
  },
  [aux_sym__string] = {
    .visible = false,
    .named = false,
  },
  [sym_archive] = {
    .visible = true,
    .named = true,
  },
  [sym__shell_text_without_split] = {
    .visible = false,
    .named = true,
  },
  [sym_shell_text_with_split] = {
    .visible = true,
    .named = true,
  },
  [sym__shell_command] = {
    .visible = false,
    .named = true,
  },
  [sym_text] = {
    .visible = true,
    .named = true,
  },
  [aux_sym_makefile_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_recipe_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_recipe_line_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_define_directive_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_conditional_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_arguments_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_list_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_paths_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_concatenation_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym__shell_text_without_split_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym__shell_text_without_split_repeat2] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_text_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_text_repeat2] = {
    .visible = false,
    .named = false,
  },
  [alias_sym_pattern_list] = {
    .visible = true,
    .named = true,
  },
  [alias_sym_prerequisites] = {
    .visible = true,
    .named = true,
  },
  [alias_sym_raw_text] = {
    .visible = true,
    .named = true,
  },
  [alias_sym_shell_command] = {
    .visible = true,
    .named = true,
  },
  [alias_sym_targets] = {
    .visible = true,
    .named = true,
  },
};

enum {
  field_archive = 1,
  field_arg0 = 2,
  field_arg1 = 3,
  field_argument = 4,
  field_condition = 5,
  field_consequence = 6,
  field_directories = 7,
  field_filenames = 8,
  field_function = 9,
  field_members = 10,
  field_name = 11,
  field_normal = 12,
  field_operator = 13,
  field_order_only = 14,
  field_pattern = 15,
  field_prerequisite = 16,
  field_replacement = 17,
  field_string = 18,
  field_target = 19,
  field_target_or_pattern = 20,
  field_text = 21,
  field_value = 22,
  field_variable = 23,
  field_variables = 24,
};

static const char * const ts_field_names[] = {
  [0] = NULL,
  [field_archive] = "archive",
  [field_arg0] = "arg0",
  [field_arg1] = "arg1",
  [field_argument] = "argument",
  [field_condition] = "condition",
  [field_consequence] = "consequence",
  [field_directories] = "directories",
  [field_filenames] = "filenames",
  [field_function] = "function",
  [field_members] = "members",
  [field_name] = "name",
  [field_normal] = "normal",
  [field_operator] = "operator",
  [field_order_only] = "order_only",
  [field_pattern] = "pattern",
  [field_prerequisite] = "prerequisite",
  [field_replacement] = "replacement",
  [field_string] = "string",
  [field_target] = "target",
  [field_target_or_pattern] = "target_or_pattern",
  [field_text] = "text",
  [field_value] = "value",
  [field_variable] = "variable",
  [field_variables] = "variables",
};

static const TSFieldMapSlice ts_field_map_slices[PRODUCTION_ID_COUNT] = {
  [1] = {.index = 0, .length = 2},
  [2] = {.index = 2, .length = 2},
  [3] = {.index = 4, .length = 2},
  [5] = {.index = 6, .length = 1},
  [6] = {.index = 7, .length = 1},
  [7] = {.index = 8, .length = 1},
  [8] = {.index = 9, .length = 1},
  [9] = {.index = 10, .length = 2},
  [10] = {.index = 12, .length = 2},
  [11] = {.index = 14, .length = 3},
  [12] = {.index = 17, .length = 2},
  [14] = {.index = 19, .length = 1},
  [15] = {.index = 20, .length = 1},
  [18] = {.index = 21, .length = 1},
  [19] = {.index = 22, .length = 3},
  [20] = {.index = 25, .length = 2},
  [21] = {.index = 27, .length = 1},
  [22] = {.index = 28, .length = 2},
  [23] = {.index = 30, .length = 2},
  [24] = {.index = 32, .length = 1},
  [25] = {.index = 33, .length = 2},
  [28] = {.index = 35, .length = 2},
  [29] = {.index = 37, .length = 1},
  [30] = {.index = 38, .length = 3},
  [32] = {.index = 41, .length = 1},
  [33] = {.index = 42, .length = 1},
  [34] = {.index = 43, .length = 1},
  [35] = {.index = 44, .length = 1},
  [36] = {.index = 45, .length = 2},
  [37] = {.index = 47, .length = 3},
  [40] = {.index = 50, .length = 1},
  [41] = {.index = 51, .length = 1},
  [42] = {.index = 52, .length = 3},
  [43] = {.index = 55, .length = 1},
  [44] = {.index = 56, .length = 2},
  [45] = {.index = 58, .length = 2},
  [46] = {.index = 60, .length = 2},
  [47] = {.index = 62, .length = 1},
  [48] = {.index = 63, .length = 2},
  [49] = {.index = 65, .length = 3},
  [52] = {.index = 68, .length = 1},
  [53] = {.index = 69, .length = 3},
  [54] = {.index = 72, .length = 1},
  [55] = {.index = 73, .length = 3},
  [56] = {.index = 76, .length = 4},
  [57] = {.index = 80, .length = 2},
  [58] = {.index = 82, .length = 2},
  [59] = {.index = 84, .length = 2},
  [60] = {.index = 86, .length = 2},
  [61] = {.index = 88, .length = 3},
  [63] = {.index = 91, .length = 3},
  [64] = {.index = 94, .length = 4},
  [65] = {.index = 98, .length = 2},
  [66] = {.index = 100, .length = 2},
  [67] = {.index = 102, .length = 4},
  [68] = {.index = 106, .length = 4},
  [69] = {.index = 110, .length = 2},
  [70] = {.index = 112, .length = 2},
  [71] = {.index = 114, .length = 3},
  [72] = {.index = 117, .length = 3},
  [73] = {.index = 120, .length = 3},
  [74] = {.index = 123, .length = 4},
  [75] = {.index = 127, .length = 4},
  [76] = {.index = 131, .length = 2},
  [77] = {.index = 133, .length = 4},
  [78] = {.index = 137, .length = 3},
  [79] = {.index = 140, .length = 4},
};

static const TSFieldMapEntry ts_field_map_entries[] = {
  [0] =
    {field_normal, 0, .inherited = true},
    {field_order_only, 0, .inherited = true},
  [2] =
    {field_prerequisite, 0, .inherited = true},
    {field_target, 0, .inherited = true},
  [4] =
    {field_string, 0},
    {field_string, 1},
  [6] =
    {field_filenames, 1},
  [7] =
    {field_pattern, 1},
  [8] =
    {field_variables, 1},
  [9] =
    {field_variable, 1},
  [10] =
    {field_arg0, 0},
    {field_arg1, 1},
  [12] =
    {field_arg0, 1, .inherited = true},
    {field_arg1, 1, .inherited = true},
  [14] =
    {field_string, 0},
    {field_string, 1},
    {field_string, 2},
  [17] =
    {field_name, 0},
    {field_operator, 1},
  [19] =
    {field_condition, 0},
  [20] =
    {field_condition, 1},
  [21] =
    {field_normal, 0},
  [22] =
    {field_name, 0},
    {field_operator, 1},
    {field_value, 2},
  [25] =
    {field_directories, 2},
    {field_pattern, 1},
  [27] =
    {field_argument, 0},
  [28] =
    {field_name, 0},
    {field_operator, 2},
  [30] =
    {field_archive, 0},
    {field_members, 2},
  [32] =
    {field_consequence, 2},
  [33] =
    {field_condition, 1},
    {field_consequence, 2},
  [35] =
    {field_condition, 0},
    {field_consequence, 1},
  [37] =
    {field_normal, 2, .inherited = true},
  [38] =
    {field_name, 0},
    {field_operator, 2},
    {field_value, 3},
  [41] =
    {field_name, 1},
  [42] =
    {field_arg1, 2},
  [43] =
    {field_arg0, 1},
  [44] =
    {field_function, 2},
  [45] =
    {field_argument, 0},
    {field_argument, 1, .inherited = true},
  [47] =
    {field_name, 0},
    {field_operator, 1},
    {field_value, 3},
  [50] =
    {field_normal, 3, .inherited = true},
  [51] =
    {field_order_only, 3},
  [52] =
    {field_name, 2},
    {field_operator, 3},
    {field_target_or_pattern, 0},
  [55] =
    {field_target, 2},
  [56] =
    {field_name, 1},
    {field_value, 3},
  [58] =
    {field_name, 1},
    {field_operator, 2},
  [60] =
    {field_arg0, 1},
    {field_arg1, 3},
  [62] =
    {field_argument, 1},
  [63] =
    {field_argument, 0, .inherited = true},
    {field_argument, 1, .inherited = true},
  [65] =
    {field_name, 0},
    {field_operator, 2},
    {field_value, 4},
  [68] =
    {field_order_only, 4},
  [69] =
    {field_name, 3},
    {field_operator, 4},
    {field_target_or_pattern, 0},
  [72] =
    {field_target, 3},
  [73] =
    {field_name, 2},
    {field_operator, 4},
    {field_target_or_pattern, 0},
  [76] =
    {field_name, 2},
    {field_operator, 3},
    {field_target_or_pattern, 0},
    {field_value, 4},
  [80] =
    {field_normal, 2, .inherited = true},
    {field_order_only, 4},
  [82] =
    {field_prerequisite, 4},
    {field_target, 2},
  [84] =
    {field_name, 1},
    {field_value, 4},
  [86] =
    {field_name, 1},
    {field_operator, 3},
  [88] =
    {field_name, 1},
    {field_operator, 2},
    {field_value, 4},
  [91] =
    {field_name, 3},
    {field_operator, 5},
    {field_target_or_pattern, 0},
  [94] =
    {field_name, 3},
    {field_operator, 4},
    {field_target_or_pattern, 0},
    {field_value, 5},
  [98] =
    {field_normal, 3, .inherited = true},
    {field_order_only, 5},
  [100] =
    {field_prerequisite, 5},
    {field_target, 3},
  [102] =
    {field_name, 2},
    {field_operator, 4},
    {field_target_or_pattern, 0},
    {field_value, 5},
  [106] =
    {field_name, 2},
    {field_operator, 3},
    {field_target_or_pattern, 0},
    {field_value, 5},
  [110] =
    {field_prerequisite, 5},
    {field_target, 2},
  [112] =
    {field_name, 1},
    {field_value, 5},
  [114] =
    {field_name, 1},
    {field_operator, 3},
    {field_value, 5},
  [117] =
    {field_name, 1},
    {field_operator, 2},
    {field_value, 5},
  [120] =
    {field_pattern, 4},
    {field_replacement, 6},
    {field_text, 2},
  [123] =
    {field_name, 3},
    {field_operator, 5},
    {field_target_or_pattern, 0},
    {field_value, 6},
  [127] =
    {field_name, 3},
    {field_operator, 4},
    {field_target_or_pattern, 0},
    {field_value, 6},
  [131] =
    {field_prerequisite, 6},
    {field_target, 3},
  [133] =
    {field_name, 2},
    {field_operator, 4},
    {field_target_or_pattern, 0},
    {field_value, 6},
  [137] =
    {field_name, 1},
    {field_operator, 3},
    {field_value, 6},
  [140] =
    {field_name, 3},
    {field_operator, 5},
    {field_target_or_pattern, 0},
    {field_value, 7},
};

static const TSSymbol ts_alias_sequences[PRODUCTION_ID_COUNT][MAX_ALIAS_SEQUENCE_LENGTH] = {
  [0] = {0},
  [4] = {
    [0] = anon_sym_SLASH_SLASH,
  },
  [13] = {
    [0] = alias_sym_shell_command,
  },
  [16] = {
    [0] = sym_shell_text_with_split,
  },
  [17] = {
    [0] = alias_sym_targets,
  },
  [18] = {
    [0] = alias_sym_prerequisites,
  },
  [26] = {
    [1] = sym_shell_text_with_split,
  },
  [27] = {
    [0] = sym_shell_text_with_split,
    [1] = sym_shell_text_with_split,
  },
  [29] = {
    [0] = alias_sym_targets,
  },
  [31] = {
    [1] = anon_sym_SLASH_SLASH,
  },
  [38] = {
    [1] = sym_shell_text_with_split,
    [2] = sym_shell_text_with_split,
  },
  [39] = {
    [0] = sym_shell_text_with_split,
    [2] = sym_shell_text_with_split,
  },
  [40] = {
    [0] = alias_sym_targets,
  },
  [41] = {
    [0] = alias_sym_targets,
    [3] = alias_sym_prerequisites,
  },
  [43] = {
    [0] = alias_sym_targets,
    [2] = alias_sym_pattern_list,
  },
  [44] = {
    [3] = alias_sym_raw_text,
  },
  [50] = {
    [1] = sym_shell_text_with_split,
    [3] = sym_shell_text_with_split,
  },
  [51] = {
    [0] = sym_shell_text_with_split,
    [3] = sym_shell_text_with_split,
  },
  [52] = {
    [0] = alias_sym_targets,
    [4] = alias_sym_prerequisites,
  },
  [54] = {
    [0] = alias_sym_targets,
    [3] = alias_sym_pattern_list,
  },
  [57] = {
    [0] = alias_sym_targets,
    [4] = alias_sym_prerequisites,
  },
  [58] = {
    [0] = alias_sym_targets,
    [2] = alias_sym_pattern_list,
    [4] = alias_sym_pattern_list,
  },
  [59] = {
    [4] = alias_sym_raw_text,
  },
  [61] = {
    [4] = alias_sym_raw_text,
  },
  [62] = {
    [1] = sym_shell_text_with_split,
    [4] = sym_shell_text_with_split,
  },
  [65] = {
    [0] = alias_sym_targets,
    [5] = alias_sym_prerequisites,
  },
  [66] = {
    [0] = alias_sym_targets,
    [3] = alias_sym_pattern_list,
    [5] = alias_sym_pattern_list,
  },
  [69] = {
    [0] = alias_sym_targets,
    [2] = alias_sym_pattern_list,
    [5] = alias_sym_pattern_list,
  },
  [70] = {
    [5] = alias_sym_raw_text,
  },
  [71] = {
    [5] = alias_sym_raw_text,
  },
  [72] = {
    [5] = alias_sym_raw_text,
  },
  [76] = {
    [0] = alias_sym_targets,
    [3] = alias_sym_pattern_list,
    [6] = alias_sym_pattern_list,
  },
  [78] = {
    [6] = alias_sym_raw_text,
  },
};

static const uint16_t ts_non_terminal_alias_map[] = {
  sym_list, 4,
    sym_list,
    alias_sym_pattern_list,
    alias_sym_prerequisites,
    alias_sym_targets,
  sym__shell_text_without_split, 2,
    sym__shell_text_without_split,
    sym_shell_text_with_split,
  sym_text, 2,
    sym_text,
    alias_sym_shell_command,
  aux_sym_define_directive_repeat1, 2,
    aux_sym_define_directive_repeat1,
    alias_sym_raw_text,
  0,
};

static inline bool sym_word_character_set_1(int32_t c) {
  return (c < '`'
    ? (c < ';'
      ? (c < '&'
        ? (c >= '!' && c <= '$')
        : (c <= '*' || c == ','))
      : (c <= '<' || (c < 'E'
        ? (c >= '>' && c <= '?')
        : (c <= 'E' || (c >= '[' && c <= '^')))))
    : (c <= 'b' || (c < 't'
      ? (c < 'n'
        ? c == 'f'
        : (c <= 'n' || c == 'r'))
      : (c <= 't' || (c < '{'
        ? c == 'v'
        : c <= '~')))));
}

static bool ts_lex(TSLexer *lexer, TSStateId state) {
  START_LEXER();
  eof = lexer->eof(lexer);
  switch (state) {
    case 0:
      if (eof) ADVANCE(127);
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(220);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == ':') ADVANCE(186);
      if (lookahead == ';') ADVANCE(187);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(5);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == 'e') ADVANCE(216);
      if (lookahead == '{') ADVANCE(160);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(125)
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 1:
      if (lookahead == '\t') ADVANCE(221);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '\\') ADVANCE(7);
      if (lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(1)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('/' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 2:
      if (lookahead == '\t') ADVANCE(221);
      if (lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(1)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '\\') ADVANCE(7);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('/' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 3:
      if (lookahead == '\t') ADVANCE(222);
      if (lookahead == ' ') ADVANCE(227);
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(29);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(3)
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 4:
      if (lookahead == '\t') ADVANCE(222);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(3)
      if (lookahead == ' ') ADVANCE(227);
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(29);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 5:
      if (lookahead == '\n') SKIP(45)
      if (lookahead == '\r') SKIP(102)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 6:
      if (lookahead == '\n') SKIP(54)
      if (lookahead == '\r') SKIP(103)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 7:
      if (lookahead == '\n') SKIP(1)
      if (lookahead == '\r') SKIP(2)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 8:
      if (lookahead == '\n') SKIP(49)
      if (lookahead == '\r') SKIP(104)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 9:
      if (lookahead == '\n') SKIP(47)
      if (lookahead == '\r') SKIP(105)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 10:
      if (lookahead == '\n') ADVANCE(183);
      if (lookahead == '\r') ADVANCE(184);
      END_STATE();
    case 11:
      if (lookahead == '\n') ADVANCE(183);
      if (lookahead == '\r') ADVANCE(184);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 12:
      if (lookahead == '\n') ADVANCE(183);
      if (lookahead == '\r') ADVANCE(184);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(233);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 13:
      if (lookahead == '\n') ADVANCE(129);
      if (lookahead == '\r') ADVANCE(129);
      if (lookahead == '#') ADVANCE(165);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(159);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(161);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(166);
      END_STATE();
    case 14:
      if (lookahead == '\n') ADVANCE(129);
      if (lookahead == '\r') ADVANCE(129);
      if (lookahead == '#') ADVANCE(167);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(164);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(162);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(168);
      END_STATE();
    case 15:
      if (lookahead == '\n') SKIP(84)
      if (lookahead == '\r') ADVANCE(164);
      if (lookahead == '#') ADVANCE(167);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == ',') ADVANCE(154);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(162);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(168);
      END_STATE();
    case 16:
      if (lookahead == '\n') ADVANCE(239);
      if (lookahead == '\r') ADVANCE(246);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(244);
      if (lookahead != 0) ADVANCE(245);
      END_STATE();
    case 17:
      if (lookahead == '\n') SKIP(62)
      if (lookahead == '\r') SKIP(106)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 18:
      if (lookahead == '\n') SKIP(81)
      if (lookahead == '\r') ADVANCE(164);
      if (lookahead == '#') ADVANCE(165);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(159);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(161);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(166);
      END_STATE();
    case 19:
      if (lookahead == '\n') SKIP(81)
      if (lookahead == '\r') SKIP(98)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(233);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 20:
      if (lookahead == '\n') SKIP(85)
      if (lookahead == '\r') ADVANCE(164);
      if (lookahead == '#') ADVANCE(167);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(162);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(168);
      END_STATE();
    case 21:
      if (lookahead == '\n') ADVANCE(240);
      if (lookahead == '\r') ADVANCE(247);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(244);
      if (lookahead != 0) ADVANCE(245);
      END_STATE();
    case 22:
      if (lookahead == '\n') SKIP(55)
      if (lookahead == '\r') SKIP(107)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 23:
      if (lookahead == '\n') SKIP(65)
      if (lookahead == '\r') SKIP(108)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 24:
      if (lookahead == '\n') SKIP(63)
      if (lookahead == '\r') SKIP(109)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 25:
      if (lookahead == '\n') SKIP(60)
      if (lookahead == '\r') SKIP(110)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 26:
      if (lookahead == '\n') SKIP(66)
      if (lookahead == '\r') SKIP(111)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 27:
      if (lookahead == '\n') SKIP(53)
      if (lookahead == '\r') SKIP(112)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 28:
      if (lookahead == '\n') SKIP(80)
      if (lookahead == '\r') SKIP(99)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(233);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 29:
      if (lookahead == '\n') SKIP(3)
      if (lookahead == '\r') SKIP(4)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(233);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 30:
      if (lookahead == '\n') SKIP(68)
      if (lookahead == '\r') SKIP(113)
      END_STATE();
    case 31:
      if (lookahead == '\n') SKIP(72)
      if (lookahead == '\r') SKIP(114)
      END_STATE();
    case 32:
      if (lookahead == '\n') SKIP(67)
      if (lookahead == '\r') SKIP(100)
      if (lookahead != 0) ADVANCE(193);
      END_STATE();
    case 33:
      if (lookahead == '\n') SKIP(90)
      if (lookahead == '\r') SKIP(101)
      if (lookahead != 0) ADVANCE(193);
      END_STATE();
    case 34:
      if (lookahead == '\n') SKIP(76)
      if (lookahead == '\r') SKIP(115)
      END_STATE();
    case 35:
      if (lookahead == '\n') SKIP(76)
      if (lookahead == '#') ADVANCE(164);
      if (lookahead == '%') ADVANCE(170);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == '*') ADVANCE(176);
      if (lookahead == '+') ADVANCE(174);
      if (lookahead == '/') ADVANCE(175);
      if (lookahead == '<') ADVANCE(171);
      if (lookahead == '?') ADVANCE(172);
      if (lookahead == '@') ADVANCE(169);
      if (lookahead == '\\') ADVANCE(164);
      if (lookahead == '^') ADVANCE(173);
      if (lookahead == '{') ADVANCE(160);
      if (lookahead == '\t' ||
          lookahead == '\r' ||
          lookahead == ' ') ADVANCE(164);
      if (lookahead != 0) ADVANCE(164);
      END_STATE();
    case 36:
      if (lookahead == '\n') SKIP(75)
      if (lookahead == '\r') SKIP(116)
      END_STATE();
    case 37:
      if (lookahead == '\n') ADVANCE(223);
      if (lookahead == '\r') ADVANCE(223);
      if (lookahead == '#') ADVANCE(249);
      if (lookahead == '\\') ADVANCE(38);
      if (lookahead == 'e') ADVANCE(42);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(37);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 38:
      if (lookahead == '\n') ADVANCE(223);
      if (lookahead == '\r') ADVANCE(223);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 39:
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead == 'd') ADVANCE(40);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 40:
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead == 'e') ADVANCE(41);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 41:
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead == 'f') ADVANCE(150);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 42:
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead == 'n') ADVANCE(39);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 43:
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 44:
      if (lookahead == '\n') SKIP(78)
      if (lookahead == '\r') SKIP(117)
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 45:
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(5);
      if (lookahead == '^') ADVANCE(180);
      if (lookahead == 'e') ADVANCE(216);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(45)
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 46:
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(220);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(11);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(47)
      if (('%' <= lookahead && lookahead <= '*') ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 47:
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(9);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(47)
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 48:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(220);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(8);
      if (lookahead == '^') ADVANCE(180);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(49)
      if (('-' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 49:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(8);
      if (lookahead == '^') ADVANCE(180);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(49)
      if (('-' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 50:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(220);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(11);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(55)
      if (('%' <= lookahead && lookahead <= '+') ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 51:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(11);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 52:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ')') ADVANCE(220);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(27);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(53)
      if (('%' <= lookahead && lookahead <= '+') ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 53:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(27);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(53)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 54:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(6);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(54)
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 55:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(22);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(55)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 56:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '\\') ADVANCE(25);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(60)
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 57:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(133);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(11);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 58:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(24);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(63)
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 59:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(158);
      if (lookahead == ':') ADVANCE(185);
      if (lookahead == ';') ADVANCE(187);
      if (lookahead == '\\') ADVANCE(26);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(66)
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 60:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '\\') ADVANCE(25);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(60)
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 61:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(133);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(17);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(62)
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 62:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(133);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(17);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(62)
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 63:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(24);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(63)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 64:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(23);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 65:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(23);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(65)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 66:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '\\') ADVANCE(26);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(66)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 67:
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\\') ADVANCE(32);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(190);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(67)
      if (lookahead != 0 &&
          lookahead != '\'') ADVANCE(193);
      END_STATE();
    case 68:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') SKIP(30)
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(68)
      END_STATE();
    case 69:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') ADVANCE(10);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(72)
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      END_STATE();
    case 70:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') ADVANCE(10);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(72)
      END_STATE();
    case 71:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') SKIP(31)
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(72)
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      END_STATE();
    case 72:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') SKIP(31)
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(72)
      END_STATE();
    case 73:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '+') ADVANCE(96);
      if (lookahead == ':') ADVANCE(93);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(97);
      if (lookahead == '\\') SKIP(36)
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      END_STATE();
    case 74:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '+') ADVANCE(96);
      if (lookahead == ':') ADVANCE(93);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(97);
      if (lookahead == '\\') SKIP(36)
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(75)
      END_STATE();
    case 75:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '+') ADVANCE(96);
      if (lookahead == ':') ADVANCE(93);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(97);
      if (lookahead == '\\') SKIP(36)
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(75)
      END_STATE();
    case 76:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '\\') SKIP(34)
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(76)
      END_STATE();
    case 77:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '\\') ADVANCE(44);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(78)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 78:
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '\\') ADVANCE(44);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(78)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 79:
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(28);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(228);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(128);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 80:
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(28);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(228);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(80)
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 81:
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(19);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(229);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(81)
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 82:
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(12);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(229);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 83:
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(12);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(229);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(81)
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 84:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(154);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(16);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(239);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(84)
      if (lookahead != 0 &&
          lookahead != '(') ADVANCE(245);
      END_STATE();
    case 85:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(240);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(85)
      if (lookahead != 0 &&
          lookahead != '(') ADVANCE(245);
      END_STATE();
    case 86:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead != 0 &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 87:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(89)
      if (lookahead != 0 &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 88:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(240);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      if (lookahead != 0 &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 89:
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(240);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(89)
      if (lookahead != 0 &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 90:
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '\\') ADVANCE(33);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(191);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(90)
      if (lookahead != 0 &&
          lookahead != '"') ADVANCE(193);
      END_STATE();
    case 91:
      if (lookahead == '/') ADVANCE(235);
      END_STATE();
    case 92:
      if (lookahead == ':') ADVANCE(134);
      END_STATE();
    case 93:
      if (lookahead == ':') ADVANCE(95);
      if (lookahead == '=') ADVANCE(144);
      END_STATE();
    case 94:
      if (lookahead == '=') ADVANCE(149);
      END_STATE();
    case 95:
      if (lookahead == '=') ADVANCE(145);
      END_STATE();
    case 96:
      if (lookahead == '=') ADVANCE(147);
      END_STATE();
    case 97:
      if (lookahead == '=') ADVANCE(146);
      END_STATE();
    case 98:
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(81)
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(19);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(229);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 99:
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(80)
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(28);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(228);
      if (lookahead != 0) ADVANCE(234);
      END_STATE();
    case 100:
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(67)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\\') ADVANCE(32);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(190);
      if (lookahead != 0 &&
          lookahead != '\'') ADVANCE(193);
      END_STATE();
    case 101:
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(90)
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '\\') ADVANCE(33);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(191);
      if (lookahead != 0 &&
          lookahead != '"') ADVANCE(193);
      END_STATE();
    case 102:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(45)
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(5);
      if (lookahead == '^') ADVANCE(180);
      if (lookahead == 'e') ADVANCE(216);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '}') ADVANCE(163);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 103:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(54)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(6);
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 104:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(49)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(8);
      if (lookahead == '^') ADVANCE(180);
      if (('-' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 105:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(47)
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(9);
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 106:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(62)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '+') ADVANCE(194);
      if (lookahead == ':') ADVANCE(133);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(195);
      if (lookahead == '\\') ADVANCE(17);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '%' ||
          lookahead == '*' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('@' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 107:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(55)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(22);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 108:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(65)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(23);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 109:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(63)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '\\') ADVANCE(24);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 110:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(60)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == ':') ADVANCE(130);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '\\') ADVANCE(25);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 111:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(66)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '\\') ADVANCE(26);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 112:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(53)
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(27);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 113:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(68)
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') SKIP(30)
      END_STATE();
    case 114:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(72)
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '/') ADVANCE(91);
      if (lookahead == '\\') SKIP(31)
      END_STATE();
    case 115:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(76)
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '\\') SKIP(34)
      END_STATE();
    case 116:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(75)
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '+') ADVANCE(96);
      if (lookahead == ':') ADVANCE(93);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(97);
      if (lookahead == '\\') SKIP(36)
      END_STATE();
    case 117:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(78)
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '\\') ADVANCE(44);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 118:
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(219);
      END_STATE();
    case 119:
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(120);
      if (sym_word_character_set_1(lookahead)) ADVANCE(219);
      END_STATE();
    case 120:
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(118);
      END_STATE();
    case 121:
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(233);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r') ADVANCE(234);
      END_STATE();
    case 122:
      if (lookahead != 0 &&
          lookahead != '\r' &&
          (lookahead < '0' || '9' < lookahead)) ADVANCE(245);
      if (lookahead == '\r') ADVANCE(248);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(244);
      END_STATE();
    case 123:
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r') ADVANCE(193);
      END_STATE();
    case 124:
      if (eof) ADVANCE(127);
      if (lookahead == '\t') ADVANCE(221);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '\\') ADVANCE(7);
      if (lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(124)
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('/' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 125:
      if (eof) ADVANCE(127);
      if (lookahead == '!') ADVANCE(94);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '%') ADVANCE(177);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '(') ADVANCE(152);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == '*') ADVANCE(182);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == '/') ADVANCE(181);
      if (lookahead == ':') ADVANCE(131);
      if (lookahead == ';') ADVANCE(139);
      if (lookahead == '<') ADVANCE(178);
      if (lookahead == '=') ADVANCE(143);
      if (lookahead == '?') ADVANCE(179);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(5);
      if (lookahead == '^') ADVANCE(180);
      if (lookahead == 'e') ADVANCE(216);
      if (lookahead == '|') ADVANCE(138);
      if (lookahead == '}') ADVANCE(163);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(125)
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 126:
      if (eof) ADVANCE(127);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(253);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '&') ADVANCE(92);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == ')') ADVANCE(155);
      if (lookahead == ',') ADVANCE(153);
      if (lookahead == '-') ADVANCE(214);
      if (lookahead == '.') ADVANCE(205);
      if (lookahead == ':') ADVANCE(132);
      if (lookahead == '\\') ADVANCE(6);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(126)
      if (lookahead == '%' ||
          ('*' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 127:
      ACCEPT_TOKEN(ts_builtin_sym_end);
      END_STATE();
    case 128:
      ACCEPT_TOKEN(aux_sym__thing_token1);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(128);
      END_STATE();
    case 129:
      ACCEPT_TOKEN(aux_sym__thing_token1);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(129);
      END_STATE();
    case 130:
      ACCEPT_TOKEN(anon_sym_COLON);
      END_STATE();
    case 131:
      ACCEPT_TOKEN(anon_sym_COLON);
      if (lookahead == ':') ADVANCE(136);
      if (lookahead == '=') ADVANCE(144);
      END_STATE();
    case 132:
      ACCEPT_TOKEN(anon_sym_COLON);
      if (lookahead == ':') ADVANCE(135);
      END_STATE();
    case 133:
      ACCEPT_TOKEN(anon_sym_COLON);
      if (lookahead == ':') ADVANCE(95);
      if (lookahead == '=') ADVANCE(144);
      END_STATE();
    case 134:
      ACCEPT_TOKEN(anon_sym_AMP_COLON);
      END_STATE();
    case 135:
      ACCEPT_TOKEN(anon_sym_COLON_COLON);
      END_STATE();
    case 136:
      ACCEPT_TOKEN(anon_sym_COLON_COLON);
      if (lookahead == '=') ADVANCE(145);
      END_STATE();
    case 137:
      ACCEPT_TOKEN(aux_sym__ordinary_rule_token1);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(137);
      END_STATE();
    case 138:
      ACCEPT_TOKEN(anon_sym_PIPE);
      END_STATE();
    case 139:
      ACCEPT_TOKEN(anon_sym_SEMI);
      END_STATE();
    case 140:
      ACCEPT_TOKEN(anon_sym_AT);
      END_STATE();
    case 141:
      ACCEPT_TOKEN(anon_sym_DASH);
      END_STATE();
    case 142:
      ACCEPT_TOKEN(anon_sym_PLUS);
      END_STATE();
    case 143:
      ACCEPT_TOKEN(anon_sym_EQ);
      END_STATE();
    case 144:
      ACCEPT_TOKEN(anon_sym_COLON_EQ);
      END_STATE();
    case 145:
      ACCEPT_TOKEN(anon_sym_COLON_COLON_EQ);
      END_STATE();
    case 146:
      ACCEPT_TOKEN(anon_sym_QMARK_EQ);
      END_STATE();
    case 147:
      ACCEPT_TOKEN(anon_sym_PLUS_EQ);
      END_STATE();
    case 148:
      ACCEPT_TOKEN(anon_sym_DOTRECIPEPREFIX);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 149:
      ACCEPT_TOKEN(anon_sym_BANG_EQ);
      END_STATE();
    case 150:
      ACCEPT_TOKEN(anon_sym_endef);
      END_STATE();
    case 151:
      ACCEPT_TOKEN(anon_sym_DASHinclude);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 152:
      ACCEPT_TOKEN(anon_sym_LPAREN);
      END_STATE();
    case 153:
      ACCEPT_TOKEN(anon_sym_COMMA);
      END_STATE();
    case 154:
      ACCEPT_TOKEN(anon_sym_COMMA);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 155:
      ACCEPT_TOKEN(anon_sym_RPAREN);
      END_STATE();
    case 156:
      ACCEPT_TOKEN(anon_sym_DOLLAR);
      if (lookahead == '$') ADVANCE(157);
      END_STATE();
    case 157:
      ACCEPT_TOKEN(anon_sym_DOLLAR_DOLLAR);
      END_STATE();
    case 158:
      ACCEPT_TOKEN(anon_sym_LPAREN2);
      END_STATE();
    case 159:
      ACCEPT_TOKEN(anon_sym_LPAREN2);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 160:
      ACCEPT_TOKEN(anon_sym_LBRACE);
      END_STATE();
    case 161:
      ACCEPT_TOKEN(anon_sym_LBRACE);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 162:
      ACCEPT_TOKEN(anon_sym_LBRACE);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 163:
      ACCEPT_TOKEN(anon_sym_RBRACE);
      END_STATE();
    case 164:
      ACCEPT_TOKEN(aux_sym_variable_reference_token1);
      END_STATE();
    case 165:
      ACCEPT_TOKEN(aux_sym_variable_reference_token1);
      if (lookahead == '\\') ADVANCE(251);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(232);
      END_STATE();
    case 166:
      ACCEPT_TOKEN(aux_sym_variable_reference_token1);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 167:
      ACCEPT_TOKEN(aux_sym_variable_reference_token1);
      if (lookahead == '\\') ADVANCE(250);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(243);
      END_STATE();
    case 168:
      ACCEPT_TOKEN(aux_sym_variable_reference_token1);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 169:
      ACCEPT_TOKEN(anon_sym_AT2);
      END_STATE();
    case 170:
      ACCEPT_TOKEN(anon_sym_PERCENT);
      END_STATE();
    case 171:
      ACCEPT_TOKEN(anon_sym_LT);
      END_STATE();
    case 172:
      ACCEPT_TOKEN(anon_sym_QMARK);
      END_STATE();
    case 173:
      ACCEPT_TOKEN(anon_sym_CARET);
      END_STATE();
    case 174:
      ACCEPT_TOKEN(anon_sym_PLUS2);
      END_STATE();
    case 175:
      ACCEPT_TOKEN(anon_sym_SLASH);
      END_STATE();
    case 176:
      ACCEPT_TOKEN(anon_sym_STAR);
      END_STATE();
    case 177:
      ACCEPT_TOKEN(anon_sym_PERCENT2);
      END_STATE();
    case 178:
      ACCEPT_TOKEN(anon_sym_LT2);
      END_STATE();
    case 179:
      ACCEPT_TOKEN(anon_sym_QMARK2);
      END_STATE();
    case 180:
      ACCEPT_TOKEN(anon_sym_CARET2);
      END_STATE();
    case 181:
      ACCEPT_TOKEN(anon_sym_SLASH2);
      END_STATE();
    case 182:
      ACCEPT_TOKEN(anon_sym_STAR2);
      END_STATE();
    case 183:
      ACCEPT_TOKEN(aux_sym_list_token1);
      END_STATE();
    case 184:
      ACCEPT_TOKEN(aux_sym_list_token1);
      if (lookahead == '\n') ADVANCE(183);
      END_STATE();
    case 185:
      ACCEPT_TOKEN(anon_sym_COLON2);
      END_STATE();
    case 186:
      ACCEPT_TOKEN(anon_sym_COLON2);
      if (lookahead == ':') ADVANCE(136);
      if (lookahead == '=') ADVANCE(144);
      END_STATE();
    case 187:
      ACCEPT_TOKEN(anon_sym_SEMI2);
      END_STATE();
    case 188:
      ACCEPT_TOKEN(anon_sym_DQUOTE);
      END_STATE();
    case 189:
      ACCEPT_TOKEN(anon_sym_SQUOTE);
      END_STATE();
    case 190:
      ACCEPT_TOKEN(aux_sym__string_token1);
      if (lookahead == '"') ADVANCE(188);
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\\') ADVANCE(32);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(190);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(67)
      if (lookahead != 0 &&
          lookahead != '\'') ADVANCE(193);
      END_STATE();
    case 191:
      ACCEPT_TOKEN(aux_sym__string_token1);
      if (lookahead == '#') ADVANCE(192);
      if (lookahead == '$') ADVANCE(156);
      if (lookahead == '\'') ADVANCE(189);
      if (lookahead == '\\') ADVANCE(33);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(191);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(90)
      if (lookahead != 0 &&
          lookahead != '"') ADVANCE(193);
      END_STATE();
    case 192:
      ACCEPT_TOKEN(aux_sym__string_token1);
      if (lookahead == '\\') ADVANCE(252);
      if (lookahead == '\r' ||
          lookahead == '"' ||
          lookahead == '$' ||
          lookahead == '\'') ADVANCE(253);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(192);
      END_STATE();
    case 193:
      ACCEPT_TOKEN(aux_sym__string_token1);
      if (lookahead == '\\') ADVANCE(123);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '"' &&
          lookahead != '$' &&
          lookahead != '\'') ADVANCE(193);
      END_STATE();
    case 194:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '=') ADVANCE(147);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 195:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '=') ADVANCE(146);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 196:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'C') ADVANCE(201);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 197:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'E') ADVANCE(196);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 198:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'E') ADVANCE(200);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 199:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'E') ADVANCE(204);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 200:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'F') ADVANCE(202);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 201:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'I') ADVANCE(203);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 202:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'I') ADVANCE(207);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 203:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'P') ADVANCE(199);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 204:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'P') ADVANCE(206);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 205:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'R') ADVANCE(197);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 206:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'R') ADVANCE(198);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 207:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == 'X') ADVANCE(148);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 208:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'c') ADVANCE(215);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 209:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'd') ADVANCE(211);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 210:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'd') ADVANCE(212);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 211:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'e') ADVANCE(213);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 212:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'e') ADVANCE(151);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 213:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'f') ADVANCE(150);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 214:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'i') ADVANCE(217);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 215:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'l') ADVANCE(218);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 216:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'n') ADVANCE(209);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 217:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'n') ADVANCE(208);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 218:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == 'u') ADVANCE(210);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 219:
      ACCEPT_TOKEN(sym_word);
      if (lookahead == '\\') ADVANCE(119);
      if (lookahead == '%' ||
          lookahead == '*' ||
          lookahead == '+' ||
          ('-' <= lookahead && lookahead <= '9') ||
          ('?' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(219);
      END_STATE();
    case 220:
      ACCEPT_TOKEN(anon_sym_RPAREN2);
      END_STATE();
    case 221:
      ACCEPT_TOKEN(sym__recipeprefix);
      if (lookahead == '\t') ADVANCE(221);
      if (lookahead == '\\') ADVANCE(7);
      END_STATE();
    case 222:
      ACCEPT_TOKEN(sym__recipeprefix);
      if (lookahead == '\t') ADVANCE(222);
      if (lookahead == ' ') ADVANCE(227);
      if (lookahead == '\\') ADVANCE(29);
      END_STATE();
    case 223:
      ACCEPT_TOKEN(sym__rawline);
      if (lookahead == '\n') ADVANCE(223);
      if (lookahead == '\r') ADVANCE(223);
      if (lookahead == '#') ADVANCE(249);
      if (lookahead == '\\') ADVANCE(38);
      if (lookahead == 'e') ADVANCE(42);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(37);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 224:
      ACCEPT_TOKEN(sym__rawline);
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(224);
      if (lookahead != 0) ADVANCE(249);
      END_STATE();
    case 225:
      ACCEPT_TOKEN(sym__rawline);
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(225);
      if (lookahead != 0) ADVANCE(43);
      END_STATE();
    case 226:
      ACCEPT_TOKEN(sym__rawline);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(226);
      END_STATE();
    case 227:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '\t') ADVANCE(222);
      if (lookahead == ' ') ADVANCE(227);
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(29);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 228:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '+') ADVANCE(142);
      if (lookahead == '-') ADVANCE(141);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '@') ADVANCE(140);
      if (lookahead == '\\') ADVANCE(28);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(228);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 229:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '#') ADVANCE(232);
      if (lookahead == '/') ADVANCE(230);
      if (lookahead == '\\') ADVANCE(19);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(229);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 230:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '/') ADVANCE(236);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 231:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '\\') ADVANCE(251);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(232);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(232);
      END_STATE();
    case 232:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '\\') ADVANCE(251);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(232);
      END_STATE();
    case 233:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '\\') ADVANCE(121);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(234);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 234:
      ACCEPT_TOKEN(aux_sym__shell_text_without_split_token1);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 235:
      ACCEPT_TOKEN(anon_sym_SLASH_SLASH);
      END_STATE();
    case 236:
      ACCEPT_TOKEN(anon_sym_SLASH_SLASH);
      if (lookahead == '\\') ADVANCE(121);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$') ADVANCE(234);
      END_STATE();
    case 237:
      ACCEPT_TOKEN(anon_sym_SLASH_SLASH);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 238:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\n') ADVANCE(245);
      if (lookahead == '\\') ADVANCE(250);
      if (lookahead != 0 &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(243);
      END_STATE();
    case 239:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == ',') ADVANCE(154);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(16);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(239);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 240:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(240);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 241:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '/') ADVANCE(237);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 242:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\\') ADVANCE(250);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(243);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(243);
      END_STATE();
    case 243:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\\') ADVANCE(250);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(243);
      END_STATE();
    case 244:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\\') ADVANCE(122);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(245);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 245:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\\') ADVANCE(122);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 246:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == ' ') ADVANCE(239);
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == ',') ADVANCE(154);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(16);
      if (lookahead != 0 &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 247:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == ' ') ADVANCE(240);
      if (lookahead == '#') ADVANCE(243);
      if (lookahead == '/') ADVANCE(241);
      if (lookahead == '\\') ADVANCE(21);
      if (lookahead != 0 &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')') ADVANCE(245);
      END_STATE();
    case 248:
      ACCEPT_TOKEN(aux_sym_text_token1);
      if (lookahead != 0 &&
          lookahead != '\r' &&
          lookahead != '$' &&
          lookahead != '(' &&
          lookahead != ')' &&
          lookahead != '\\') ADVANCE(245);
      if (lookahead == '\\') ADVANCE(122);
      END_STATE();
    case 249:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead == '\n') ADVANCE(226);
      if (lookahead == '\r') ADVANCE(224);
      if (lookahead != 0) ADVANCE(249);
      END_STATE();
    case 250:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead == '\n') ADVANCE(245);
      if (lookahead == '\r') ADVANCE(238);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(242);
      if (lookahead != 0) ADVANCE(243);
      END_STATE();
    case 251:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead == '\r') ADVANCE(253);
      if (('0' <= lookahead && lookahead <= '9')) ADVANCE(231);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(232);
      END_STATE();
    case 252:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead == '\r') ADVANCE(253);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(192);
      END_STATE();
    case 253:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(253);
      END_STATE();
    default:
      return false;
  }
}

static bool ts_lex_keywords(TSLexer *lexer, TSStateId state) {
  START_LEXER();
  eof = lexer->eof(lexer);
  switch (state) {
    case 0:
      if (lookahead == 'D') ADVANCE(1);
      if (lookahead == 'F') ADVANCE(2);
      if (lookahead == 'V') ADVANCE(3);
      if (lookahead == '\\') SKIP(4)
      if (lookahead == 'a') ADVANCE(5);
      if (lookahead == 'b') ADVANCE(6);
      if (lookahead == 'c') ADVANCE(7);
      if (lookahead == 'd') ADVANCE(8);
      if (lookahead == 'e') ADVANCE(9);
      if (lookahead == 'f') ADVANCE(10);
      if (lookahead == 'i') ADVANCE(11);
      if (lookahead == 'j') ADVANCE(12);
      if (lookahead == 'l') ADVANCE(13);
      if (lookahead == 'n') ADVANCE(14);
      if (lookahead == 'o') ADVANCE(15);
      if (lookahead == 'p') ADVANCE(16);
      if (lookahead == 'r') ADVANCE(17);
      if (lookahead == 's') ADVANCE(18);
      if (lookahead == 'u') ADVANCE(19);
      if (lookahead == 'v') ADVANCE(20);
      if (lookahead == 'w') ADVANCE(21);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(22)
      END_STATE();
    case 1:
      ACCEPT_TOKEN(anon_sym_D);
      END_STATE();
    case 2:
      ACCEPT_TOKEN(anon_sym_F);
      END_STATE();
    case 3:
      if (lookahead == 'P') ADVANCE(23);
      END_STATE();
    case 4:
      if (lookahead == '\n') SKIP(22)
      if (lookahead == '\r') SKIP(24)
      END_STATE();
    case 5:
      if (lookahead == 'b') ADVANCE(25);
      if (lookahead == 'd') ADVANCE(26);
      if (lookahead == 'n') ADVANCE(27);
      END_STATE();
    case 6:
      if (lookahead == 'a') ADVANCE(28);
      END_STATE();
    case 7:
      if (lookahead == 'a') ADVANCE(29);
      END_STATE();
    case 8:
      if (lookahead == 'e') ADVANCE(30);
      if (lookahead == 'i') ADVANCE(31);
      END_STATE();
    case 9:
      if (lookahead == 'l') ADVANCE(32);
      if (lookahead == 'n') ADVANCE(33);
      if (lookahead == 'r') ADVANCE(34);
      if (lookahead == 'v') ADVANCE(35);
      if (lookahead == 'x') ADVANCE(36);
      END_STATE();
    case 10:
      if (lookahead == 'i') ADVANCE(37);
      if (lookahead == 'l') ADVANCE(38);
      if (lookahead == 'o') ADVANCE(39);
      END_STATE();
    case 11:
      if (lookahead == 'f') ADVANCE(40);
      if (lookahead == 'n') ADVANCE(41);
      END_STATE();
    case 12:
      if (lookahead == 'o') ADVANCE(42);
      END_STATE();
    case 13:
      if (lookahead == 'a') ADVANCE(43);
      END_STATE();
    case 14:
      if (lookahead == 'o') ADVANCE(44);
      END_STATE();
    case 15:
      if (lookahead == 'r') ADVANCE(45);
      if (lookahead == 'v') ADVANCE(46);
      END_STATE();
    case 16:
      if (lookahead == 'a') ADVANCE(47);
      if (lookahead == 'r') ADVANCE(48);
      END_STATE();
    case 17:
      if (lookahead == 'e') ADVANCE(49);
      END_STATE();
    case 18:
      if (lookahead == 'h') ADVANCE(50);
      if (lookahead == 'i') ADVANCE(51);
      if (lookahead == 'o') ADVANCE(52);
      if (lookahead == 't') ADVANCE(53);
      if (lookahead == 'u') ADVANCE(54);
      END_STATE();
    case 19:
      if (lookahead == 'n') ADVANCE(55);
      END_STATE();
    case 20:
      if (lookahead == 'a') ADVANCE(56);
      if (lookahead == 'p') ADVANCE(57);
      END_STATE();
    case 21:
      if (lookahead == 'a') ADVANCE(58);
      if (lookahead == 'i') ADVANCE(59);
      if (lookahead == 'o') ADVANCE(60);
      END_STATE();
    case 22:
      if (lookahead == 'V') ADVANCE(3);
      if (lookahead == '\\') SKIP(4)
      if (lookahead == 'd') ADVANCE(61);
      if (lookahead == 'e') ADVANCE(62);
      if (lookahead == 'i') ADVANCE(63);
      if (lookahead == 'o') ADVANCE(64);
      if (lookahead == 'p') ADVANCE(65);
      if (lookahead == 's') ADVANCE(66);
      if (lookahead == 'u') ADVANCE(19);
      if (lookahead == 'v') ADVANCE(67);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(22)
      END_STATE();
    case 23:
      if (lookahead == 'A') ADVANCE(68);
      END_STATE();
    case 24:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(22)
      if (lookahead == 'V') ADVANCE(3);
      if (lookahead == '\\') SKIP(4)
      if (lookahead == 'd') ADVANCE(61);
      if (lookahead == 'e') ADVANCE(62);
      if (lookahead == 'i') ADVANCE(63);
      if (lookahead == 'o') ADVANCE(64);
      if (lookahead == 'p') ADVANCE(65);
      if (lookahead == 's') ADVANCE(66);
      if (lookahead == 'u') ADVANCE(19);
      if (lookahead == 'v') ADVANCE(67);
      END_STATE();
    case 25:
      if (lookahead == 's') ADVANCE(69);
      END_STATE();
    case 26:
      if (lookahead == 'd') ADVANCE(70);
      END_STATE();
    case 27:
      if (lookahead == 'd') ADVANCE(71);
      END_STATE();
    case 28:
      if (lookahead == 's') ADVANCE(72);
      END_STATE();
    case 29:
      if (lookahead == 'l') ADVANCE(73);
      END_STATE();
    case 30:
      if (lookahead == 'f') ADVANCE(74);
      END_STATE();
    case 31:
      if (lookahead == 'r') ADVANCE(75);
      END_STATE();
    case 32:
      if (lookahead == 's') ADVANCE(76);
      END_STATE();
    case 33:
      if (lookahead == 'd') ADVANCE(77);
      END_STATE();
    case 34:
      if (lookahead == 'r') ADVANCE(78);
      END_STATE();
    case 35:
      if (lookahead == 'a') ADVANCE(79);
      END_STATE();
    case 36:
      if (lookahead == 'p') ADVANCE(80);
      END_STATE();
    case 37:
      if (lookahead == 'l') ADVANCE(81);
      if (lookahead == 'n') ADVANCE(82);
      if (lookahead == 'r') ADVANCE(83);
      END_STATE();
    case 38:
      if (lookahead == 'a') ADVANCE(84);
      END_STATE();
    case 39:
      if (lookahead == 'r') ADVANCE(85);
      END_STATE();
    case 40:
      ACCEPT_TOKEN(anon_sym_if);
      if (lookahead == 'd') ADVANCE(86);
      if (lookahead == 'e') ADVANCE(87);
      if (lookahead == 'n') ADVANCE(88);
      END_STATE();
    case 41:
      if (lookahead == 'c') ADVANCE(89);
      if (lookahead == 'f') ADVANCE(90);
      END_STATE();
    case 42:
      if (lookahead == 'i') ADVANCE(91);
      END_STATE();
    case 43:
      if (lookahead == 's') ADVANCE(92);
      END_STATE();
    case 44:
      if (lookahead == 't') ADVANCE(93);
      END_STATE();
    case 45:
      ACCEPT_TOKEN(anon_sym_or);
      if (lookahead == 'i') ADVANCE(94);
      END_STATE();
    case 46:
      if (lookahead == 'e') ADVANCE(95);
      END_STATE();
    case 47:
      if (lookahead == 't') ADVANCE(96);
      END_STATE();
    case 48:
      if (lookahead == 'i') ADVANCE(97);
      END_STATE();
    case 49:
      if (lookahead == 'a') ADVANCE(98);
      END_STATE();
    case 50:
      if (lookahead == 'e') ADVANCE(99);
      END_STATE();
    case 51:
      if (lookahead == 'n') ADVANCE(100);
      END_STATE();
    case 52:
      if (lookahead == 'r') ADVANCE(101);
      END_STATE();
    case 53:
      if (lookahead == 'r') ADVANCE(102);
      END_STATE();
    case 54:
      if (lookahead == 'b') ADVANCE(103);
      if (lookahead == 'f') ADVANCE(104);
      END_STATE();
    case 55:
      if (lookahead == 'd') ADVANCE(105);
      if (lookahead == 'e') ADVANCE(106);
      END_STATE();
    case 56:
      if (lookahead == 'l') ADVANCE(107);
      END_STATE();
    case 57:
      if (lookahead == 'a') ADVANCE(108);
      END_STATE();
    case 58:
      if (lookahead == 'r') ADVANCE(109);
      END_STATE();
    case 59:
      if (lookahead == 'l') ADVANCE(110);
      END_STATE();
    case 60:
      if (lookahead == 'r') ADVANCE(111);
      END_STATE();
    case 61:
      if (lookahead == 'e') ADVANCE(30);
      END_STATE();
    case 62:
      if (lookahead == 'l') ADVANCE(32);
      if (lookahead == 'n') ADVANCE(33);
      if (lookahead == 'x') ADVANCE(36);
      END_STATE();
    case 63:
      if (lookahead == 'f') ADVANCE(112);
      if (lookahead == 'n') ADVANCE(113);
      END_STATE();
    case 64:
      if (lookahead == 'v') ADVANCE(46);
      END_STATE();
    case 65:
      if (lookahead == 'r') ADVANCE(48);
      END_STATE();
    case 66:
      if (lookahead == 'h') ADVANCE(50);
      if (lookahead == 'i') ADVANCE(51);
      END_STATE();
    case 67:
      if (lookahead == 'p') ADVANCE(57);
      END_STATE();
    case 68:
      if (lookahead == 'T') ADVANCE(114);
      END_STATE();
    case 69:
      if (lookahead == 'p') ADVANCE(115);
      END_STATE();
    case 70:
      if (lookahead == 'p') ADVANCE(116);
      if (lookahead == 's') ADVANCE(117);
      END_STATE();
    case 71:
      ACCEPT_TOKEN(anon_sym_and);
      END_STATE();
    case 72:
      if (lookahead == 'e') ADVANCE(118);
      END_STATE();
    case 73:
      if (lookahead == 'l') ADVANCE(119);
      END_STATE();
    case 74:
      if (lookahead == 'i') ADVANCE(120);
      END_STATE();
    case 75:
      ACCEPT_TOKEN(anon_sym_dir);
      END_STATE();
    case 76:
      if (lookahead == 'e') ADVANCE(121);
      END_STATE();
    case 77:
      if (lookahead == 'i') ADVANCE(122);
      END_STATE();
    case 78:
      if (lookahead == 'o') ADVANCE(123);
      END_STATE();
    case 79:
      if (lookahead == 'l') ADVANCE(124);
      END_STATE();
    case 80:
      if (lookahead == 'o') ADVANCE(125);
      END_STATE();
    case 81:
      if (lookahead == 'e') ADVANCE(126);
      if (lookahead == 't') ADVANCE(127);
      END_STATE();
    case 82:
      if (lookahead == 'd') ADVANCE(128);
      END_STATE();
    case 83:
      if (lookahead == 's') ADVANCE(129);
      END_STATE();
    case 84:
      if (lookahead == 'v') ADVANCE(130);
      END_STATE();
    case 85:
      if (lookahead == 'e') ADVANCE(131);
      END_STATE();
    case 86:
      if (lookahead == 'e') ADVANCE(132);
      END_STATE();
    case 87:
      if (lookahead == 'q') ADVANCE(133);
      END_STATE();
    case 88:
      if (lookahead == 'd') ADVANCE(134);
      if (lookahead == 'e') ADVANCE(135);
      END_STATE();
    case 89:
      if (lookahead == 'l') ADVANCE(136);
      END_STATE();
    case 90:
      if (lookahead == 'o') ADVANCE(137);
      END_STATE();
    case 91:
      if (lookahead == 'n') ADVANCE(138);
      END_STATE();
    case 92:
      if (lookahead == 't') ADVANCE(139);
      END_STATE();
    case 93:
      if (lookahead == 'd') ADVANCE(140);
      END_STATE();
    case 94:
      if (lookahead == 'g') ADVANCE(141);
      END_STATE();
    case 95:
      if (lookahead == 'r') ADVANCE(142);
      END_STATE();
    case 96:
      if (lookahead == 's') ADVANCE(143);
      END_STATE();
    case 97:
      if (lookahead == 'v') ADVANCE(144);
      END_STATE();
    case 98:
      if (lookahead == 'l') ADVANCE(145);
      END_STATE();
    case 99:
      if (lookahead == 'l') ADVANCE(146);
      END_STATE();
    case 100:
      if (lookahead == 'c') ADVANCE(147);
      END_STATE();
    case 101:
      if (lookahead == 't') ADVANCE(148);
      END_STATE();
    case 102:
      if (lookahead == 'i') ADVANCE(149);
      END_STATE();
    case 103:
      if (lookahead == 's') ADVANCE(150);
      END_STATE();
    case 104:
      if (lookahead == 'f') ADVANCE(151);
      END_STATE();
    case 105:
      if (lookahead == 'e') ADVANCE(152);
      END_STATE();
    case 106:
      if (lookahead == 'x') ADVANCE(153);
      END_STATE();
    case 107:
      if (lookahead == 'u') ADVANCE(154);
      END_STATE();
    case 108:
      if (lookahead == 't') ADVANCE(155);
      END_STATE();
    case 109:
      if (lookahead == 'n') ADVANCE(156);
      END_STATE();
    case 110:
      if (lookahead == 'd') ADVANCE(157);
      END_STATE();
    case 111:
      if (lookahead == 'd') ADVANCE(158);
      END_STATE();
    case 112:
      if (lookahead == 'd') ADVANCE(86);
      if (lookahead == 'e') ADVANCE(87);
      if (lookahead == 'n') ADVANCE(88);
      END_STATE();
    case 113:
      if (lookahead == 'c') ADVANCE(89);
      END_STATE();
    case 114:
      if (lookahead == 'H') ADVANCE(159);
      END_STATE();
    case 115:
      if (lookahead == 'a') ADVANCE(160);
      END_STATE();
    case 116:
      if (lookahead == 'r') ADVANCE(161);
      END_STATE();
    case 117:
      if (lookahead == 'u') ADVANCE(162);
      END_STATE();
    case 118:
      if (lookahead == 'n') ADVANCE(163);
      END_STATE();
    case 119:
      ACCEPT_TOKEN(anon_sym_call);
      END_STATE();
    case 120:
      if (lookahead == 'n') ADVANCE(164);
      END_STATE();
    case 121:
      ACCEPT_TOKEN(anon_sym_else);
      END_STATE();
    case 122:
      if (lookahead == 'f') ADVANCE(165);
      END_STATE();
    case 123:
      if (lookahead == 'r') ADVANCE(166);
      END_STATE();
    case 124:
      ACCEPT_TOKEN(anon_sym_eval);
      END_STATE();
    case 125:
      if (lookahead == 'r') ADVANCE(167);
      END_STATE();
    case 126:
      ACCEPT_TOKEN(anon_sym_file);
      END_STATE();
    case 127:
      if (lookahead == 'e') ADVANCE(168);
      END_STATE();
    case 128:
      if (lookahead == 's') ADVANCE(169);
      END_STATE();
    case 129:
      if (lookahead == 't') ADVANCE(170);
      END_STATE();
    case 130:
      if (lookahead == 'o') ADVANCE(171);
      END_STATE();
    case 131:
      if (lookahead == 'a') ADVANCE(172);
      END_STATE();
    case 132:
      if (lookahead == 'f') ADVANCE(173);
      END_STATE();
    case 133:
      ACCEPT_TOKEN(anon_sym_ifeq);
      END_STATE();
    case 134:
      if (lookahead == 'e') ADVANCE(174);
      END_STATE();
    case 135:
      if (lookahead == 'q') ADVANCE(175);
      END_STATE();
    case 136:
      if (lookahead == 'u') ADVANCE(176);
      END_STATE();
    case 137:
      ACCEPT_TOKEN(anon_sym_info);
      END_STATE();
    case 138:
      ACCEPT_TOKEN(anon_sym_join);
      END_STATE();
    case 139:
      if (lookahead == 'w') ADVANCE(177);
      END_STATE();
    case 140:
      if (lookahead == 'i') ADVANCE(178);
      END_STATE();
    case 141:
      if (lookahead == 'i') ADVANCE(179);
      END_STATE();
    case 142:
      if (lookahead == 'r') ADVANCE(180);
      END_STATE();
    case 143:
      if (lookahead == 'u') ADVANCE(181);
      END_STATE();
    case 144:
      if (lookahead == 'a') ADVANCE(182);
      END_STATE();
    case 145:
      if (lookahead == 'p') ADVANCE(183);
      END_STATE();
    case 146:
      if (lookahead == 'l') ADVANCE(184);
      END_STATE();
    case 147:
      if (lookahead == 'l') ADVANCE(185);
      END_STATE();
    case 148:
      ACCEPT_TOKEN(anon_sym_sort);
      END_STATE();
    case 149:
      if (lookahead == 'p') ADVANCE(186);
      END_STATE();
    case 150:
      if (lookahead == 't') ADVANCE(187);
      END_STATE();
    case 151:
      if (lookahead == 'i') ADVANCE(188);
      END_STATE();
    case 152:
      if (lookahead == 'f') ADVANCE(189);
      END_STATE();
    case 153:
      if (lookahead == 'p') ADVANCE(190);
      END_STATE();
    case 154:
      if (lookahead == 'e') ADVANCE(191);
      END_STATE();
    case 155:
      if (lookahead == 'h') ADVANCE(192);
      END_STATE();
    case 156:
      if (lookahead == 'i') ADVANCE(193);
      END_STATE();
    case 157:
      if (lookahead == 'c') ADVANCE(194);
      END_STATE();
    case 158:
      ACCEPT_TOKEN(anon_sym_word);
      if (lookahead == 'l') ADVANCE(195);
      if (lookahead == 's') ADVANCE(196);
      END_STATE();
    case 159:
      ACCEPT_TOKEN(anon_sym_VPATH);
      END_STATE();
    case 160:
      if (lookahead == 't') ADVANCE(197);
      END_STATE();
    case 161:
      if (lookahead == 'e') ADVANCE(198);
      END_STATE();
    case 162:
      if (lookahead == 'f') ADVANCE(199);
      END_STATE();
    case 163:
      if (lookahead == 'a') ADVANCE(200);
      END_STATE();
    case 164:
      if (lookahead == 'e') ADVANCE(201);
      END_STATE();
    case 165:
      ACCEPT_TOKEN(anon_sym_endif);
      END_STATE();
    case 166:
      ACCEPT_TOKEN(anon_sym_error);
      END_STATE();
    case 167:
      if (lookahead == 't') ADVANCE(202);
      END_STATE();
    case 168:
      if (lookahead == 'r') ADVANCE(203);
      END_STATE();
    case 169:
      if (lookahead == 't') ADVANCE(204);
      END_STATE();
    case 170:
      if (lookahead == 'w') ADVANCE(205);
      END_STATE();
    case 171:
      if (lookahead == 'r') ADVANCE(206);
      END_STATE();
    case 172:
      if (lookahead == 'c') ADVANCE(207);
      END_STATE();
    case 173:
      ACCEPT_TOKEN(anon_sym_ifdef);
      END_STATE();
    case 174:
      if (lookahead == 'f') ADVANCE(208);
      END_STATE();
    case 175:
      ACCEPT_TOKEN(anon_sym_ifneq);
      END_STATE();
    case 176:
      if (lookahead == 'd') ADVANCE(209);
      END_STATE();
    case 177:
      if (lookahead == 'o') ADVANCE(210);
      END_STATE();
    case 178:
      if (lookahead == 'r') ADVANCE(211);
      END_STATE();
    case 179:
      if (lookahead == 'n') ADVANCE(212);
      END_STATE();
    case 180:
      if (lookahead == 'i') ADVANCE(213);
      END_STATE();
    case 181:
      if (lookahead == 'b') ADVANCE(214);
      END_STATE();
    case 182:
      if (lookahead == 't') ADVANCE(215);
      END_STATE();
    case 183:
      if (lookahead == 'a') ADVANCE(216);
      END_STATE();
    case 184:
      ACCEPT_TOKEN(anon_sym_shell);
      END_STATE();
    case 185:
      if (lookahead == 'u') ADVANCE(217);
      END_STATE();
    case 186:
      ACCEPT_TOKEN(anon_sym_strip);
      END_STATE();
    case 187:
      ACCEPT_TOKEN(anon_sym_subst);
      END_STATE();
    case 188:
      if (lookahead == 'x') ADVANCE(218);
      END_STATE();
    case 189:
      if (lookahead == 'i') ADVANCE(219);
      END_STATE();
    case 190:
      if (lookahead == 'o') ADVANCE(220);
      END_STATE();
    case 191:
      ACCEPT_TOKEN(anon_sym_value);
      END_STATE();
    case 192:
      ACCEPT_TOKEN(anon_sym_vpath);
      END_STATE();
    case 193:
      if (lookahead == 'n') ADVANCE(221);
      END_STATE();
    case 194:
      if (lookahead == 'a') ADVANCE(222);
      END_STATE();
    case 195:
      if (lookahead == 'i') ADVANCE(223);
      END_STATE();
    case 196:
      ACCEPT_TOKEN(anon_sym_words);
      END_STATE();
    case 197:
      if (lookahead == 'h') ADVANCE(224);
      END_STATE();
    case 198:
      if (lookahead == 'f') ADVANCE(225);
      END_STATE();
    case 199:
      if (lookahead == 'f') ADVANCE(226);
      END_STATE();
    case 200:
      if (lookahead == 'm') ADVANCE(227);
      END_STATE();
    case 201:
      ACCEPT_TOKEN(anon_sym_define);
      END_STATE();
    case 202:
      ACCEPT_TOKEN(anon_sym_export);
      END_STATE();
    case 203:
      ACCEPT_TOKEN(anon_sym_filter);
      if (lookahead == '-') ADVANCE(228);
      END_STATE();
    case 204:
      if (lookahead == 'r') ADVANCE(229);
      END_STATE();
    case 205:
      if (lookahead == 'o') ADVANCE(230);
      END_STATE();
    case 206:
      ACCEPT_TOKEN(anon_sym_flavor);
      END_STATE();
    case 207:
      if (lookahead == 'h') ADVANCE(231);
      END_STATE();
    case 208:
      ACCEPT_TOKEN(anon_sym_ifndef);
      END_STATE();
    case 209:
      if (lookahead == 'e') ADVANCE(232);
      END_STATE();
    case 210:
      if (lookahead == 'r') ADVANCE(233);
      END_STATE();
    case 211:
      ACCEPT_TOKEN(anon_sym_notdir);
      END_STATE();
    case 212:
      ACCEPT_TOKEN(anon_sym_origin);
      END_STATE();
    case 213:
      if (lookahead == 'd') ADVANCE(234);
      END_STATE();
    case 214:
      if (lookahead == 's') ADVANCE(235);
      END_STATE();
    case 215:
      if (lookahead == 'e') ADVANCE(236);
      END_STATE();
    case 216:
      if (lookahead == 't') ADVANCE(237);
      END_STATE();
    case 217:
      if (lookahead == 'd') ADVANCE(238);
      END_STATE();
    case 218:
      ACCEPT_TOKEN(anon_sym_suffix);
      END_STATE();
    case 219:
      if (lookahead == 'n') ADVANCE(239);
      END_STATE();
    case 220:
      if (lookahead == 'r') ADVANCE(240);
      END_STATE();
    case 221:
      if (lookahead == 'g') ADVANCE(241);
      END_STATE();
    case 222:
      if (lookahead == 'r') ADVANCE(242);
      END_STATE();
    case 223:
      if (lookahead == 's') ADVANCE(243);
      END_STATE();
    case 224:
      ACCEPT_TOKEN(anon_sym_abspath);
      END_STATE();
    case 225:
      if (lookahead == 'i') ADVANCE(244);
      END_STATE();
    case 226:
      if (lookahead == 'i') ADVANCE(245);
      END_STATE();
    case 227:
      if (lookahead == 'e') ADVANCE(246);
      END_STATE();
    case 228:
      if (lookahead == 'o') ADVANCE(247);
      END_STATE();
    case 229:
      if (lookahead == 'i') ADVANCE(248);
      END_STATE();
    case 230:
      if (lookahead == 'r') ADVANCE(249);
      END_STATE();
    case 231:
      ACCEPT_TOKEN(anon_sym_foreach);
      END_STATE();
    case 232:
      ACCEPT_TOKEN(anon_sym_include);
      END_STATE();
    case 233:
      if (lookahead == 'd') ADVANCE(250);
      END_STATE();
    case 234:
      if (lookahead == 'e') ADVANCE(251);
      END_STATE();
    case 235:
      if (lookahead == 't') ADVANCE(252);
      END_STATE();
    case 236:
      ACCEPT_TOKEN(anon_sym_private);
      END_STATE();
    case 237:
      if (lookahead == 'h') ADVANCE(253);
      END_STATE();
    case 238:
      if (lookahead == 'e') ADVANCE(254);
      END_STATE();
    case 239:
      if (lookahead == 'e') ADVANCE(255);
      END_STATE();
    case 240:
      if (lookahead == 't') ADVANCE(256);
      END_STATE();
    case 241:
      ACCEPT_TOKEN(anon_sym_warning);
      END_STATE();
    case 242:
      if (lookahead == 'd') ADVANCE(257);
      END_STATE();
    case 243:
      if (lookahead == 't') ADVANCE(258);
      END_STATE();
    case 244:
      if (lookahead == 'x') ADVANCE(259);
      END_STATE();
    case 245:
      if (lookahead == 'x') ADVANCE(260);
      END_STATE();
    case 246:
      ACCEPT_TOKEN(anon_sym_basename);
      END_STATE();
    case 247:
      if (lookahead == 'u') ADVANCE(261);
      END_STATE();
    case 248:
      if (lookahead == 'n') ADVANCE(262);
      END_STATE();
    case 249:
      if (lookahead == 'd') ADVANCE(263);
      END_STATE();
    case 250:
      ACCEPT_TOKEN(anon_sym_lastword);
      END_STATE();
    case 251:
      ACCEPT_TOKEN(anon_sym_override);
      END_STATE();
    case 252:
      ACCEPT_TOKEN(anon_sym_patsubst);
      END_STATE();
    case 253:
      ACCEPT_TOKEN(anon_sym_realpath);
      END_STATE();
    case 254:
      ACCEPT_TOKEN(anon_sym_sinclude);
      END_STATE();
    case 255:
      ACCEPT_TOKEN(anon_sym_undefine);
      END_STATE();
    case 256:
      ACCEPT_TOKEN(anon_sym_unexport);
      END_STATE();
    case 257:
      ACCEPT_TOKEN(anon_sym_wildcard);
      END_STATE();
    case 258:
      ACCEPT_TOKEN(anon_sym_wordlist);
      END_STATE();
    case 259:
      ACCEPT_TOKEN(anon_sym_addprefix);
      END_STATE();
    case 260:
      ACCEPT_TOKEN(anon_sym_addsuffix);
      END_STATE();
    case 261:
      if (lookahead == 't') ADVANCE(264);
      END_STATE();
    case 262:
      if (lookahead == 'g') ADVANCE(265);
      END_STATE();
    case 263:
      ACCEPT_TOKEN(anon_sym_firstword);
      END_STATE();
    case 264:
      ACCEPT_TOKEN(anon_sym_filter_DASHout);
      END_STATE();
    case 265:
      ACCEPT_TOKEN(anon_sym_findstring);
      END_STATE();
    default:
      return false;
  }
}


// Zstd-packed by tools/pack_tables.py.
static const uint8_t ts_packed_z[] = {
  40,181,47,253,160,200,86,1,0,180,214,0,154,39,185,58,40,16,176,43,195,24,240,160,
  134,128,66,65,161,168,32,130,144,97,164,144,45,31,241,183,79,125,106,76,191,46,133,240,
  165,33,119,109,14,162,173,79,10,177,3,153,3,209,3,243,173,132,150,139,241,23,42,7,
  82,64,211,216,143,246,225,131,184,39,18,18,49,239,213,147,103,197,115,231,215,206,45,214,
  199,89,48,89,235,208,65,156,131,41,39,142,194,25,202,251,230,85,29,111,163,136,41,190,
  162,230,13,77,227,43,227,239,153,197,213,140,162,216,91,16,185,172,96,238,194,101,203,122,
  168,165,238,43,171,161,149,42,83,89,11,167,252,74,137,50,148,87,39,63,147,119,201,74,
  6,223,36,72,142,168,145,34,68,134,8,9,2,228,199,175,15,193,64,133,235,177,2,242,
  216,241,247,251,173,56,94,111,252,218,168,171,161,112,125,107,243,156,198,58,99,190,117,79,
  6,92,140,21,134,222,139,243,86,23,175,119,179,88,237,126,87,212,209,41,156,138,20,43,
  138,19,115,203,173,38,226,224,222,86,183,18,36,70,172,34,66,180,129,248,240,235,161,195,
  239,6,4,43,155,134,53,3,134,11,107,22,174,176,82,152,176,74,136,160,6,33,109,125,
  224,0,237,172,1,131,87,179,223,5,10,202,222,4,8,126,13,236,239,0,1,235,238,193,
  94,96,191,86,74,95,107,47,94,235,46,93,184,222,91,153,171,45,204,75,165,172,53,107,
  149,117,44,133,245,43,117,117,43,101,245,42,85,149,106,32,138,106,75,61,181,41,45,53,
  169,29,37,42,148,130,250,147,122,234,180,114,122,147,86,174,73,51,141,105,31,47,173,150,
  42,125,88,41,77,169,147,110,162,146,142,180,144,30,173,142,26,205,72,23,41,58,145,78,
  142,104,15,25,90,11,77,104,7,9,146,212,64,3,210,63,35,241,115,31,229,243,185,123,
  34,33,245,228,25,143,222,177,243,163,214,153,206,206,161,176,202,137,51,28,125,179,27,117,
  28,135,182,153,141,174,89,141,166,25,141,54,206,168,103,22,55,163,138,39,106,153,17,201,
  140,17,19,102,245,114,151,125,228,178,110,249,80,181,156,69,177,124,69,13,31,84,43,87,
  81,42,23,234,148,165,104,148,161,232,147,157,16,238,67,155,204,68,151,172,68,7,147,140,
  68,143,108,68,139,76,68,135,28,168,66,14,162,64,254,161,62,4,39,211,192,123,40,224,
  60,116,199,127,170,227,37,154,99,63,197,241,13,181,113,14,173,113,159,54,63,149,198,51,
  148,239,61,149,113,12,133,177,158,190,56,111,93,180,88,241,190,91,22,118,43,182,142,78,
  133,166,24,197,158,152,147,83,19,199,45,220,219,46,136,15,239,178,13,120,247,157,32,33,
  194,170,246,15,214,1,218,123,214,96,101,176,217,46,88,129,150,157,96,17,76,182,7,54,
  160,123,129,37,48,224,177,21,211,55,64,24,128,131,1,251,181,190,122,241,218,165,43,23,
  174,91,153,107,11,243,178,22,173,89,178,98,193,122,229,170,213,172,86,169,58,21,170,181,
  60,101,170,20,169,71,137,10,5,234,147,167,78,156,54,85,106,202,132,233,146,165,74,148,
  94,41,39,73,218,199,72,47,164,71,142,110,196,104,145,162,68,147,136,14,25,42,68,104,
  144,32,201,64,128,254,248,233,195,103,79,36,228,122,222,60,120,238,108,231,125,172,67,103,
  142,156,56,112,222,172,27,199,54,108,214,168,73,131,166,241,151,241,204,226,154,81,76,220,
  50,136,47,153,49,175,152,48,47,152,47,175,151,46,47,151,45,239,161,150,55,11,150,247,
  138,161,149,173,66,165,112,167,52,165,68,105,66,217,39,77,39,75,216,108,194,164,185,100,
  149,52,7,147,52,145,236,145,166,145,45,210,36,178,67,0,133,108,144,38,144,253,209,244,
  177,55,0,107,172,96,51,176,7,32,143,221,209,252,91,29,205,28,235,215,196,177,55,108,
  212,216,190,230,185,52,86,204,224,219,147,17,3,134,94,139,23,119,121,46,90,224,189,119,
  44,236,86,188,117,116,42,80,188,41,80,172,2,228,78,232,156,156,9,141,27,78,223,118,
  211,18,147,208,17,139,208,16,183,41,136,63,168,135,59,40,135,55,176,169,134,51,40,134,
  47,232,218,22,182,2,133,9,43,33,130,90,2,8,155,246,192,193,162,37,56,219,6,9,
  24,172,217,2,5,91,150,0,193,146,29,48,176,5,8,12,80,1,99,98,26,32,12,64,
  54,110,254,207,120,25,49,96,252,231,169,237,162,5,222,29,11,59,181,21,215,113,160,251,
  231,228,76,196,193,189,113,112,43,65,98,68,155,135,127,195,103,248,53,11,18,254,255,193,
  127,214,224,255,11,140,1,24,91,76,76,197,244,127,247,55,176,237,238,238,238,17,118,119,
  119,55,1,2,178,3,6,182,0,129,7,188,2,198,196,52,64,24,128,131,1,251,181,175,
  85,117,245,86,166,170,170,170,234,166,66,245,170,90,138,148,170,170,170,82,78,250,215,87,
  85,85,85,85,85,61,219,121,92,225,188,81,85,85,61,179,104,70,49,177,12,34,153,49,
  98,194,128,249,226,165,11,151,45,135,90,178,96,185,162,187,84,22,202,19,50,89,162,228,
  36,72,254,119,247,93,193,192,30,203,99,255,116,228,240,219,223,26,191,125,205,147,6,223,
  222,122,47,242,92,180,120,199,91,213,110,197,130,189,142,78,69,10,20,39,222,231,86,57,
  51,19,123,28,220,250,230,86,226,157,196,58,66,196,250,225,221,195,170,170,15,97,77,123,
  176,170,94,182,238,100,235,1,3,171,142,189,139,173,250,191,45,204,56,178,130,184,106,197,
  106,149,157,85,53,185,233,223,80,160,44,45,167,77,154,222,76,43,41,146,163,201,93,164,
  104,242,208,43,72,18,208,47,100,152,157,201,214,22,225,184,113,164,81,8,96,75,128,53,
  175,26,70,22,155,121,21,57,92,80,49,47,138,26,107,177,187,98,88,162,202,75,197,172,
  80,74,20,39,77,222,48,38,113,131,39,89,189,15,42,134,108,145,22,27,180,131,238,157,
  143,119,194,250,24,134,113,108,99,13,212,88,251,110,234,39,141,25,124,191,49,196,214,97,
  188,112,193,130,46,197,139,226,196,175,137,184,127,69,132,120,219,64,252,118,224,192,150,225,
  197,112,225,93,179,176,132,55,130,218,139,118,246,54,96,240,191,190,122,237,202,245,152,151,
  180,142,5,203,213,239,42,85,239,114,82,76,170,145,110,180,50,90,148,104,157,68,180,18,
  90,85,50,208,10,232,207,234,167,207,30,200,197,115,231,17,112,206,43,39,206,11,231,205,
  235,198,145,205,105,26,25,255,237,194,5,240,41,82,2,15,12,84,242,30,49,242,22,33,
  242,14,17,242,6,1,242,254,240,177,10,6,254,242,216,241,183,222,205,224,219,61,25,105,
  27,3,134,33,189,182,21,155,183,31,240,238,148,241,196,206,201,161,173,137,56,184,247,205,
  77,196,150,32,225,0,109,71,72,104,3,177,31,60,108,96,91,13,25,48,236,133,181,10,
  18,34,172,26,132,180,125,224,0,77,151,129,217,2,178,3,6,32,119,11,188,217,49,177,
  87,3,132,1,216,16,176,247,151,175,215,205,173,205,180,53,230,94,214,26,69,107,103,201,
  138,245,106,87,219,138,213,42,85,155,10,213,107,201,104,138,212,168,21,21,42,147,209,19,
  167,77,147,203,136,201,18,37,202,73,146,234,64,114,52,249,184,140,139,18,77,110,29,68,
  135,10,189,132,6,9,90,201,64,191,182,14,160,63,126,248,64,226,177,243,184,117,232,200,
  121,227,102,29,235,218,44,35,155,117,141,154,52,139,166,241,119,209,140,226,38,150,121,17,
  201,252,134,1,147,184,95,188,116,57,92,45,89,94,44,134,86,22,223,194,41,81,94,40,
  79,94,39,132,111,19,37,239,96,146,23,201,145,215,72,145,151,200,144,87,72,144,23,200,
  143,223,192,30,47,32,15,17,187,227,239,213,145,227,245,195,177,136,173,209,247,54,207,183,
  165,49,99,47,134,94,222,219,139,119,247,47,157,138,87,206,196,27,7,247,182,110,37,110,
  243,208,225,186,43,80,152,48,132,180,23,40,40,75,128,224,186,3,106,96,11,16,24,32,
  96,76,76,95,1,172,193,128,253,210,186,93,170,43,215,43,174,235,50,245,145,173,49,245,
  209,101,45,90,235,172,101,197,130,181,190,218,85,43,86,171,84,165,122,81,89,158,42,181,
  146,26,181,138,10,245,169,19,167,202,76,99,186,180,150,42,81,122,41,39,173,144,30,57,
  98,164,170,135,250,86,67,15,6,255,43,87,140,167,66,101,249,165,72,61,170,77,84,168,
  59,158,58,113,250,241,111,250,76,255,83,18,77,34,170,36,52,72,144,100,156,251,240,217,
  19,57,164,158,60,10,30,207,29,59,63,214,161,51,71,78,156,223,184,113,188,77,27,155,
  53,106,254,52,104,26,11,153,81,76,188,52,70,76,24,56,127,65,155,203,91,14,181,196,
  250,44,88,174,108,104,165,10,149,11,167,72,137,194,224,161,60,113,242,146,149,12,38,89,
  181,145,139,16,25,34,228,32,64,126,248,88,48,176,7,224,60,118,252,233,200,225,103,163,
  198,52,230,219,107,147,241,122,191,120,81,139,199,187,99,177,221,255,116,42,82,44,247,112,
  111,187,149,32,65,224,16,31,60,220,129,195,6,182,47,80,144,84,131,144,246,89,228,2,
  5,101,79,118,96,1,99,153,47,166,0,14,54,176,95,190,122,241,218,165,43,215,182,198,
  188,172,69,107,89,177,12,60,172,87,174,86,117,42,84,150,174,254,148,169,82,147,26,37,
  42,212,157,214,180,165,39,253,232,255,69,147,143,232,144,161,11,181,17,26,244,130,36,15,
  4,232,239,51,159,247,28,9,169,231,243,224,249,206,117,254,15,135,243,255,233,248,107,86,
  147,198,203,163,249,124,198,207,188,184,25,197,196,50,136,147,57,199,12,166,11,151,45,105,
  231,225,255,99,249,138,5,67,43,47,164,10,149,31,23,254,80,158,156,79,120,147,153,188,
  228,193,51,201,72,62,178,145,53,156,69,38,242,63,5,31,7,10,6,6,206,3,144,7,
  143,117,252,233,208,161,3,135,31,14,28,199,168,241,140,223,227,219,219,27,70,12,24,48,
  206,123,145,151,55,94,11,60,188,237,88,216,217,77,87,71,71,119,138,255,221,222,220,220,
  220,74,144,40,36,98,132,8,17,131,104,3,1,226,14,30,58,116,152,109,3,27,219,24,
  50,96,192,176,133,53,11,22,158,64,97,194,132,213,34,168,169,253,32,237,193,131,207,208,
  206,206,54,99,96,102,118,153,130,178,178,178,4,79,134,128,140,108,3,91,128,192,0,73,
  1,145,98,99,98,98,98,250,97,1,194,194,194,0,172,8,44,24,48,96,247,242,213,171,
  87,47,94,187,114,233,202,149,235,204,91,153,153,95,98,94,94,94,206,162,53,107,214,176,
  98,193,130,117,43,87,173,90,173,106,149,42,85,91,162,178,180,188,148,169,82,165,22,53,
  74,148,168,63,129,250,244,233,147,167,231,212,137,19,167,53,85,106,210,52,166,75,91,154,
  242,73,255,8,210,163,71,143,28,53,74,164,40,81,162,68,147,136,24,25,58,100,200,208,
  131,8,13,26,116,32,201,64,129,2,1,250,227,135,15,227,158,55,144,145,144,144,144,122,
  126,180,243,248,248,88,103,56,113,224,192,217,209,141,163,163,99,27,54,149,106,214,168,81,
  115,35,154,198,198,70,198,95,60,179,184,184,104,230,19,21,19,19,19,203,32,138,161,12,
  211,197,75,151,46,31,110,57,60,252,13,175,24,26,26,90,169,2,169,144,74,97,225,223,
  54,225,146,75,74,192,12,146,249,143,44,100,32,65,128,0,89,208,135,160,224,128,61,0,
  1,255,219,241,247,247,231,151,195,207,111,27,55,108,216,176,81,227,155,125,205,102,243,164,
  49,201,55,131,143,111,25,231,141,247,118,163,248,19,115,167,201,109,162,195,199,237,246,136,
  53,252,191,134,12,107,255,15,28,160,253,25,153,6,12,54,163,92,160,224,178,202,4,8,
  38,155,60,96,224,157,83,128,192,3,10,9,24,91,44,82,3,28,198,8,192,7,243,4,
  236,215,251,98,236,197,235,93,146,186,114,141,203,207,173,204,109,177,193,188,252,127,22,36,
  89,177,134,165,248,202,213,173,222,176,90,181,42,60,169,80,253,111,234,82,41,82,255,135,
  242,4,234,147,167,43,57,109,170,252,82,38,76,151,166,172,68,137,114,72,146,34,65,154,
  145,163,70,140,158,188,208,33,67,133,150,220,15,160,63,126,142,228,179,39,114,60,122,242,
  224,249,255,57,117,232,204,153,243,102,54,142,109,216,176,249,159,17,77,35,227,138,138,137,
  79,166,12,34,153,193,136,9,3,230,181,100,193,114,197,240,169,20,158,47,229,159,236,100,
  194,38,51,249,193,143,108,228,33,11,57,200,251,88,240,1,231,241,247,233,56,199,126,227,
  184,113,153,30,211,91,250,231,76,146,244,163,27,13,201,182,158,27,40,58,209,228,31,218,
  208,132,6,9,146,60,16,160,63,126,26,245,225,179,231,200,33,153,172,231,60,223,249,127,
  252,159,206,203,137,179,227,108,214,60,154,103,60,243,138,39,254,35,146,121,140,152,195,92,
  4,204,139,123,233,194,101,204,45,135,90,178,140,229,202,134,86,170,252,83,160,204,224,38,
  76,126,240,147,32,129,64,161,209,145,159,19,52,82,132,200,16,33,191,22,100,32,63,4,
  125,8,6,254,58,114,248,217,168,49,199,216,215,20,53,131,239,189,143,49,140,39,205,253,
  34,143,209,197,45,240,238,88,216,189,226,186,233,62,113,110,21,41,80,156,176,241,166,185,
  229,76,28,247,112,111,171,219,37,38,241,205,17,139,216,195,30,222,240,39,97,211,112,134,
  45,92,225,41,4,147,16,65,13,194,127,218,143,118,182,217,47,80,48,99,217,139,143,32,
  197,147,125,160,0,129,1,2,198,196,94,3,28,246,0,190,11,54,176,127,249,250,239,53,
  175,93,140,186,254,111,125,230,219,194,188,252,82,139,214,44,89,191,114,213,138,213,42,199,
  83,161,98,180,60,101,170,212,23,82,163,68,133,2,245,201,83,39,78,95,6,55,149,185,
  242,53,101,114,188,201,99,186,180,165,255,73,101,142,4,233,70,175,40,209,36,162,67,134,
  10,17,98,92,252,14,208,247,121,145,207,158,143,60,15,158,59,118,30,235,208,153,35,39,
  14,156,95,205,55,254,47,99,196,39,243,152,15,3,198,203,217,101,46,159,91,62,252,212,
  114,150,79,44,95,249,52,220,202,132,85,166,82,248,103,148,161,236,253,185,100,37,231,39,
  145,135,124,2,249,199,103,224,61,206,29,255,125,230,248,244,27,199,167,141,207,26,247,125,
  158,39,223,123,159,50,142,241,9,99,189,9,95,252,103,139,241,182,188,155,197,167,221,43,
  62,235,166,251,84,113,138,79,20,159,216,114,110,185,45,77,28,247,9,247,219,167,219,37,
  38,49,98,17,15,34,237,195,30,62,59,204,225,92,27,126,242,201,182,134,207,12,99,152,
  240,194,107,231,57,225,83,194,17,38,84,251,119,128,246,217,13,24,152,45,80,80,54,130,
  255,178,129,183,192,4,30,240,2,198,102,141,73,76,3,28,246,15,160,111,214,177,254,72,
  255,137,71,193,250,16,253,175,251,40,247,149,168,23,47,203,93,235,250,255,86,38,229,182,
  48,47,175,53,173,245,102,189,172,255,181,86,179,106,92,181,170,79,53,42,83,165,214,180,
  33,53,234,23,69,39,20,38,80,159,246,212,233,43,57,157,155,254,53,125,201,82,165,41,
  173,71,249,147,136,252,138,199,212,104,253,25,125,219,34,69,79,174,119,104,67,133,8,13,
  18,180,100,32,66,64,127,246,243,124,42,5,133,236,57,18,82,79,158,53,60,119,236,60,
  214,161,51,231,151,19,231,255,205,109,110,168,124,27,54,107,212,164,65,211,200,216,118,198,
  201,162,98,98,25,196,201,140,17,19,6,12,225,151,153,120,185,11,151,45,135,90,178,96,
  185,242,27,254,91,169,66,165,240,41,82,162,64,249,223,9,225,131,127,146,71,255,70,138,
  16,25,242,11,9,2,68,240,199,239,163,82,48,240,68,207,163,114,199,223,235,168,204,225,
  135,163,242,198,218,187,232,115,210,60,159,70,229,140,231,171,220,147,241,49,42,97,172,183,
  165,95,228,185,104,81,137,215,118,247,19,22,191,226,235,42,233,84,124,138,74,20,127,229,
  137,159,171,148,123,19,149,113,255,99,13,238,223,218,220,30,241,183,189,135,255,13,235,159,
  225,191,2,133,95,240,18,254,8,105,67,248,255,116,128,166,224,172,193,12,204,78,128,128,
  236,223,2,11,248,255,182,167,19,236,127,95,189,116,229,194,245,173,76,91,152,95,214,162,
  53,107,89,177,96,5,135,208,168,227,161,55,82,38,170,208,136,136,140,20,36,73,210,1,
  147,85,50,24,18,73,162,32,20,183,249,243,73,104,17,36,149,148,36,169,76,115,44,93,
  138,27,210,230,121,118,25,118,161,46,200,89,189,112,160,250,49,107,42,227,114,248,84,167,
  1,91,125,6,2,48,171,195,236,6,70,84,168,32,236,227,145,254,186,122,22,171,128,142,
  240,13,52,195,70,235,225,99,86,109,145,116,34,46,108,149,189,124,97,229,229,98,124,161,
  26,151,237,19,94,33,160,104,243,113,70,91,24,186,56,23,71,157,142,73,70,22,81,166,
  185,111,112,200,13,205,70,226,130,92,47,41,118,46,56,46,77,51,198,28,125,80,120,49,
  44,234,164,183,160,255,27,94,3,103,190,204,188,196,132,176,28,253,221,172,173,231,180,27,
  251,55,50,82,51,167,252,190,167,152,126,63,180,129,120,123,143,15,98,24,110,44,182,101,
  7,83,117,61,205,146,50,53,173,20,91,46,47,120,170,148,97,201,202,52,82,84,232,235,
  44,86,208,101,37,90,240,173,110,138,181,204,88,90,112,3,97,35,238,142,99,201,170,187,
  31,35,113,241,241,124,4,98,107,159,171,5,3,156,217,229,162,183,155,22,218,117,55,251,
  161,76,179,42,108,157,52,85,113,74,115,253,85,31,242,246,116,45,169,17,65,241,175,252,
  246,122,0,111,44,154,154,83,55,124,47,179,239,94,225,130,205,53,187,226,98,244,130,185,
  174,38,145,222,180,33,0,182,8,120,63,183,193,42,52,152,199,134,15,17,114,186,173,224,
  141,191,158,210,99,80,176,140,187,221,153,185,116,3,106,94,185,216,54,166,233,112,7,18,
  224,134,60,72,160,157,55,135,77,96,153,144,208,228,225,9,30,250,161,195,94,178,98,10,
  132,31,5,126,38,157,231,81,250,53,120,54,135,228,32,159,142,249,43,87,229,208,248,192,
  93,4,242,52,76,254,27,165,150,223,237,124,233,40,187,232,211,98,1,54,74,252,56,233,
  212,4,215,6,236,194,99,241,137,68,141,218,59,142,252,179,191,102,108,54,195,232,109,253,
  218,228,129,107,191,30,94,96,181,130,21,136,174,154,158,53,205,2,212,42,50,108,125,236,
  61,58,83,231,66,46,151,177,134,153,159,33,143,66,241,236,157,239,166,71,66,53,0,254,
  32,226,151,159,106,247,114,100,114,126,44,237,231,14,159,43,75,141,178,250,137,158,102,155,
  103,200,41,209,190,66,180,248,43,100,185,43,18,239,198,77,225,150,196,202,246,26,51,107,
  56,216,181,220,139,57,104,15,58,115,153,165,49,37,217,55,143,62,41,204,43,6,202,213,
  179,151,109,156,204,143,40,225,60,51,116,217,190,97,90,115,142,80,195,219,192,223,196,101,
  250,109,123,100,123,7,231,90,139,85,4,129,106,223,172,173,64,215,224,76,215,243,120,127,
  244,51,104,231,47,23,125,187,103,39,201,155,233,221,127,95,74,113,85,229,11,184,44,132,
  170,18,27,99,110,116,112,76,100,52,178,221,119,111,42,192,113,122,233,217,162,6,207,119,
  215,204,222,174,212,70,106,236,144,167,150,174,222,183,106,159,143,185,149,246,87,163,118,171,
  125,64,43,197,253,134,137,156,24,32,7,183,157,106,189,127,135,44,249,92,202,105,199,225,
  89,223,115,171,11,217,101,69,29,238,206,146,9,40,246,27,109,226,211,226,189,91,237,15,
  248,17,71,141,65,48,103,127,209,65,153,97,31,204,177,78,218,226,184,182,230,72,3,49,
  41,84,173,99,179,12,227,244,215,206,162,210,33,158,249,115,179,115,153,20,146,192,101,193,
  193,143,23,234,232,98,216,88,77,207,226,186,49,155,195,142,73,87,130,89,92,126,221,193,
  221,213,185,173,232,56,18,58,174,111,56,130,239,193,28,13,144,212,17,156,5,17,183,100,
  33,158,201,119,141,254,206,78,144,233,156,195,164,101,197,253,30,148,163,121,80,90,124,131,
  97,18,208,41,60,239,29,219,28,204,26,46,230,220,108,142,171,60,134,217,64,101,43,188,
  29,0,200,163,131,207,88,219,147,150,71,145,68,132,53,221,1,237,207,12,254,158,182,128,
  67,6,132,175,131,150,31,0,168,216,66,84,192,106,127,180,138,69,52,128,201,145,21,196,
  64,25,190,25,92,106,119,192,219,187,87,94,196,117,145,162,33,81,58,94,53,148,83,166,
  124,29,128,167,109,242,80,12,49,26,235,134,22,191,184,108,97,250,143,95,56,194,29,248,
  27,50,160,221,15,163,169,121,180,86,242,24,189,29,143,251,232,57,39,1,121,21,175,25,
  67,107,114,60,16,20,187,232,171,166,68,34,49,54,119,89,161,155,203,70,71,174,68,98,
  210,82,158,39,99,10,26,223,66,137,115,17,127,104,136,187,57,224,198,68,88,91,168,87,
  178,237,204,73,176,14,176,2,68,197,133,128,216,120,167,64,29,64,35,241,216,84,14,30,
  195,96,126,118,120,129,231,28,234,230,145,80,251,192,162,247,223,254,49,90,21,110,5,138,
  209,13,252,238,119,12,89,213,113,57,101,9,91,252,44,34,53,98,29,208,131,16,203,239,
  145,159,36,149,88,246,112,66,51,236,201,88,220,26,73,33,137,3,5,87,132,76,78,163,
  87,174,107,92,79,185,137,147,239,129,215,159,243,109,142,247,133,0,237,239,218,116,95,222,
  225,18,18,164,50,130,247,228,110,3,142,113,214,239,4,102,106,244,11,91,215,118,39,208,
  53,97,46,217,65,163,30,95,44,104,191,0,217,11,151,4,148,101,91,76,178,11,110,229,
  19,95,142,20,226,121,173,28,157,98,174,182,189,148,204,37,64,242,73,156,194,224,97,148,
  155,25,3,190,75,16,108,169,201,4,15,126,137,85,1,121,167,37,221,214,100,108,171,88,
  159,181,44,118,66,1,207,36,178,15,151,105,110,118,26,108,221,217,202,13,98,15,193,178,
  234,154,51,71,111,164,106,164,55,176,53,28,108,22,77,175,240,241,225,187,47,54,189,128,
  233,189,135,88,94,191,136,219,143,225,164,181,196,253,139,86,229,245,227,61,165,113,117,110,
  4,233,29,74,171,249,235,110,40,147,117,14,11,33,113,111,185,231,109,135,195,87,167,238,
  65,156,85,0,50,26,202,123,255,169,197,100,253,127,51,175,102,251,237,148,150,192,242,109,
  160,138,252,221,243,232,13,9,127,132,6,141,21,61,101,221,86,80,228,191,219,252,29,155,
  125,89,207,154,100,174,61,35,245,145,119,27,81,166,140,243,203,149,172,237,18,88,145,225,
  45,73,117,30,20,218,156,158,62,248,70,248,149,220,129,162,195,224,73,182,143,65,224,85,
  237,229,82,158,111,113,62,44,205,49,206,150,224,115,87,199,153,17,72,58,139,1,96,98,
  229,208,46,149,104,78,222,199,45,148,116,68,52,29,229,98,8,66,236,29,114,4,183,35,
  242,99,101,117,139,199,111,63,151,211,238,13,199,38,1,173,218,91,97,22,12,46,113,108,
  255,48,187,241,179,171,0,3,31,108,227,208,120,27,153,88,195,120,94,38,168,248,220,15,
  44,102,190,1,214,120,246,76,113,98,163,0,6,4,124,129,112,29,121,189,103,183,205,194,
  161,109,200,96,144,100,99,22,130,39,96,36,141,165,204,160,5,140,58,75,36,22,238,210,
  25,49,78,108,220,165,183,177,255,194,174,244,28,135,231,61,217,143,136,220,180,56,232,19,
  129,214,89,224,14,243,12,153,183,113,110,132,154,181,37,20,223,138,88,108,115,148,13,37,
  246,8,148,205,10,90,230,221,45,146,206,79,217,98,122,74,147,84,9,129,153,12,91,237,
  1,177,115,34,102,134,109,208,139,232,204,112,113,98,62,222,70,17,184,26,12,203,171,88,
  159,231,58,134,248,255,41,179,240,147,46,14,74,108,88,86,88,56,11,50,238,68,70,174,
  44,83,245,109,251,28,200,133,196,229,207,86,140,165,254,116,114,174,47,234,90,3,127,189,
  113,111,167,125,175,224,169,189,180,177,192,38,221,18,26,58,200,38,244,6,12,150,52,175,
  177,109,31,109,217,41,138,112,180,66,24,133,238,216,79,69,243,80,188,186,157,54,67,117,
  78,53,37,237,221,186,2,127,14,52,188,105,161,172,179,19,100,154,252,224,33,190,129,140,
  80,30,100,135,120,160,49,250,131,140,176,15,188,194,255,208,57,57,99,187,161,193,103,40,
  3,217,90,30,62,205,216,234,115,54,185,203,243,12,202,179,142,35,175,62,227,220,188,197,
  115,31,149,189,122,209,217,70,121,129,96,192,126,233,28,64,116,65,232,17,111,62,104,51,
  238,146,167,225,227,169,155,99,82,4,110,121,7,162,7,191,32,248,4,15,252,6,136,71,
  23,135,19,55,36,128,255,99,149,217,112,95,167,44,227,128,123,248,124,141,179,128,87,73,
  128,121,148,95,28,239,112,84,107,232,217,157,214,145,103,236,109,115,0,158,59,157,68,56,
  192,169,27,29,177,73,249,72,247,148,122,178,90,209,46,246,246,57,192,54,57,216,46,253,
  132,51,90,243,191,225,113,136,49,8,181,201,214,164,245,153,35,32,182,28,122,242,120,247,
  166,137,102,8,180,232,127,40,39,219,92,98,200,133,161,51,184,165,25,92,182,227,154,5,
  1,225,132,246,223,85,78,124,167,107,142,199,142,226,104,102,82,245,108,126,194,250,223,221,
  255,189,120,43,238,13,146,224,30,249,206,199,131,125,137,161,27,141,181,6,175,194,169,56,
  79,71,84,80,8,168,10,30,177,229,49,88,216,16,183,190,90,77,244,223,25,172,161,178,
  15,253,224,11,238,114,139,132,90,37,248,158,125,14,35,93,92,248,171,147,242,176,99,96,
  143,54,140,178,172,185,5,59,143,66,234,188,0,98,22,73,196,158,199,35,250,90,86,90,
  116,151,30,21,154,27,106,104,250,124,220,55,13,26,239,80,249,252,184,236,13,138,182,12,
  73,100,185,193,95,231,18,70,216,147,237,63,219,160,237,199,166,47,171,212,63,125,178,164,
  132,134,21,94,129,40,114,41,196,181,121,91,123,144,120,149,212,48,218,108,234,127,228,57,
  37,215,47,9,6,63,113,74,174,242,113,122,197,168,67,220,101,110,218,110,89,100,47,45,
  249,255,156,196,78,210,76,179,156,101,249,72,63,120,120,60,15,26,111,54,160,60,89,69,
  231,81,179,80,120,60,136,50,209,15,232,149,237,144,118,173,100,183,172,78,16,55,175,151,
  206,67,179,206,47,255,98,22,250,167,141,179,89,8,181,102,170,6,255,22,188,85,132,127,
  220,172,139,189,153,188,108,45,134,25,180,102,242,135,47,190,226,246,56,6,45,95,142,236,
  11,10,124,14,223,63,193,58,42,61,29,104,11,232,166,63,251,66,217,69,165,253,65,226,
  117,201,41,58,38,110,141,92,63,113,248,184,31,113,172,239,187,178,158,114,193,13,131,39,
  12,175,244,206,25,163,127,9,121,177,240,136,68,3,189,62,60,100,7,236,99,218,144,62,
  58,87,10,233,165,4,51,29,237,159,8,63,216,143,62,49,103,216,30,177,237,240,163,8,
  63,234,249,254,195,59,119,170,204,11,64,221,6,59,136,181,58,64,45,130,127,18,50,165,
  206,31,182,175,100,127,196,198,152,248,229,79,48,229,5,140,3,161,159,101,240,136,110,5,
  144,183,0,248,1,32,252,18,246,19,24,237,55,252,59,107,90,11,253,231,15,84,26,59,
  253,184,148,235,2,124,41,157,77,59,177,110,170,231,149,193,220,23,237,174,151,125,151,118,
  213,164,156,232,26,164,175,124,70,228,24,43,149,31,208,183,138,180,150,251,188,78,249,111,
  220,48,64,136,119,213,6,39,63,125,198,253,185,247,61,65,234,243,130,235,255,85,251,180,
  23,123,229,31,240,21,107,198,59,144,70,192,179,130,225,62,230,5,246,255,221,133,206,19,
  142,249,222,175,250,179,196,122,219,122,140,47,205,9,239,248,7,63,94,34,140,106,27,78,
  65,7,143,224,12,147,99,217,134,116,145,123,195,157,67,101,253,140,158,244,55,196,60,212,
  188,135,231,57,102,16,204,169,215,62,137,173,244,221,221,99,214,145,70,161,95,129,236,206,
  121,81,112,237,231,22,12,203,192,143,49,65,59,129,101,225,210,116,249,117,209,175,97,190,
  177,199,129,215,209,156,71,119,38,212,92,86,205,65,54,0,185,58,61,56,250,108,103,7,
  177,6,162,14,123,205,3,200,203,213,134,165,20,79,23,223,59,60,217,103,209,242,238,94,
  238,185,138,108,27,46,104,172,178,23,158,211,13,205,158,66,181,247,230,120,29,131,51,67,
  253,113,119,59,247,186,239,226,227,193,143,1,108,124,218,86,162,31,123,247,207,238,140,57,
  95,148,92,122,244,168,33,120,51,28,137,140,79,144,239,156,134,118,58,11,88,175,29,181,
  237,203,190,177,150,238,29,186,237,176,19,224,113,139,89,111,12,247,230,195,247,194,226,216,
  58,35,178,190,223,234,53,227,55,235,183,252,167,176,34,175,21,61,224,27,47,113,61,47,
  48,195,144,156,95,131,69,68,164,88,195,180,119,213,87,137,95,190,96,170,121,241,15,128,
  252,222,252,246,135,34,33,60,33,200,41,61,229,111,218,36,51,19,122,213,206,154,164,102,
  122,99,135,209,93,56,190,219,145,120,169,196,43,105,148,128,246,36,86,92,82,185,76,177,
  232,61,33,46,190,133,113,244,128,126,123,236,242,26,174,6,118,207,238,18,174,78,28,61,
  191,224,201,193,150,175,250,236,203,229,41,185,154,113,209,6,230,230,100,94,57,192,230,104,
  74,69,255,13,253,145,241,153,160,0,80,140,96,160,133,232,240,126,91,120,141,128,199,101,
  175,32,52,56,134,238,40,159,167,172,167,188,180,132,130,234,82,4,238,37,190,9,15,100,
  242,99,184,248,36,217,164,225,236,116,167,119,94,186,255,83,57,218,9,99,18,229,135,187,
  128,183,109,25,38,207,20,194,136,216,47,46,54,163,110,242,137,46,92,84,0,154,103,108,
  18,16,32,188,237,255,225,171,76,103,236,47,30,86,119,252,60,5,10,1,2,1,28,1,
  171,251,12,25,219,138,238,56,159,43,215,68,184,77,148,200,173,239,227,180,97,187,218,212,
  218,26,237,31,91,44,179,139,21,118,216,127,229,245,111,213,56,45,18,178,86,113,213,234,
  72,162,166,66,117,170,169,75,161,176,148,212,40,81,158,6,212,210,57,247,180,82,137,142,
  45,122,184,87,194,6,19,172,55,200,74,115,34,61,170,231,136,209,119,86,16,41,25,20,
  40,160,255,248,201,231,241,4,185,243,183,5,157,61,188,113,179,141,132,167,105,48,193,97,
  130,249,47,123,186,124,203,158,150,89,176,100,112,197,74,149,126,33,80,153,34,101,148,237,
  160,116,82,161,9,147,37,74,62,153,132,9,146,35,70,62,200,64,254,184,136,144,231,104,
  227,38,53,210,152,165,239,140,99,228,56,139,33,86,228,171,98,138,247,99,98,137,127,36,
  142,216,174,68,17,98,114,132,0,209,161,176,119,57,236,61,211,187,167,122,55,133,159,224,
  6,190,94,122,135,119,239,93,119,215,157,110,115,247,52,44,151,220,113,226,194,129,251,205,
  91,55,110,103,195,246,215,182,86,45,181,211,238,229,42,45,84,103,205,190,201,149,217,91,
  37,11,32,126,216,33,135,247,158,33,134,23,182,64,97,194,14,30,193,3,13,124,192,2,
  62,0,128,245,232,61,30,188,237,216,93,167,46,93,116,207,93,46,185,127,203,109,109,79,
  245,163,125,101,47,54,156,194,130,253,203,87,175,187,116,229,122,107,90,101,125,149,213,42,
  85,255,148,169,165,146,58,170,168,80,160,126,242,212,41,167,77,49,93,186,226,137,150,86,
  162,116,36,72,143,58,210,176,17,163,69,138,18,33,58,212,80,33,66,31,84,80,32,64,
  127,250,153,207,30,61,223,177,243,87,39,157,57,114,224,188,217,77,155,108,174,249,140,153,
  203,248,13,230,11,151,183,104,57,11,150,171,248,45,37,10,148,109,221,182,68,73,92,23,
  32,55,9,146,71,54,82,36,145,133,12,242,31,62,254,57,66,220,78,220,95,171,236,51,
  190,105,115,24,191,24,205,69,139,44,24,60,206,60,85,76,161,1,197,19,38,170,13,162,
  223,27,52,108,108,10,127,86,6,47,80,144,96,174,72,54,112,92,1,2,82,94,27,32,
  224,0,1,172,71,111,197,121,242,30,140,7,111,193,239,246,59,220,148,2,151,42,149,234,
  82,166,80,159,38,85,170,212,105,211,124,10,20,40,200,247,232,65,131,18,25,170,146,17,
  160,62,122,238,192,241,50,167,141,154,51,100,194,108,193,242,247,151,143,10,21,41,82,34,
  64,240,175,14,130,124,80,222,236,112,242,163,30,52,124,76,12,24,136,243,229,175,142,129,
  124,74,18,36,176,196,236,175,78,130,124,72,126,28,48,192,80,184,191,58,3,222,72,136,
  16,67,130,164,72,36,135,139,29,55,106,244,201,128,193,130,175,199,143,193,18,88,160,128,
  131,55,141,249,171,83,96,136,17,39,74,24,248,67,135,13,123,23,24,100,168,48,33,194,
  131,6,10,16,4,38,64,195,247,56,96,16,240,0,0,60,239,240,190,219,221,234,142,238,
  123,219,45,183,167,253,43,59,172,176,191,235,183,214,74,235,172,175,42,21,170,83,166,150,
  26,21,212,157,106,250,210,41,93,210,31,109,244,162,19,61,52,161,130,6,10,200,79,62,
  247,232,137,231,157,235,164,115,206,112,190,233,230,52,209,252,152,247,210,37,151,45,90,254,
  202,251,165,50,165,148,161,124,210,201,38,87,242,72,26,25,50,200,31,251,216,131,199,142,
  113,188,241,190,99,192,216,69,22,249,84,44,65,226,33,6,39,82,252,124,124,103,193,226,
  96,154,1,211,215,81,95,141,140,106,100,216,171,180,225,136,18,15,209,225,195,9,43,76,
  248,96,132,7,25,108,192,32,130,10,16,36,16,64,1,0,234,205,139,165,33,44,239,198,
  123,247,219,50,227,218,165,43,119,174,76,179,103,31,109,217,182,215,166,85,251,90,38,59,
  86,108,24,48,97,194,124,249,194,85,151,43,87,182,104,153,66,245,0,88,146,170,146,149,
  85,32,160,138,210,164,105,72,16,72,255,192,73,82,74,158,90,250,99,95,159,163,26,53,
  24,121,241,162,72,140,24,68,88,176,52,212,164,9,33,43,86,4,69,137,2,72,139,22,
  63,100,200,240,201,145,67,143,159,31,158,41,83,236,236,72,167,200,142,25,51,102,200,225,
  194,5,206,141,27,110,150,44,97,243,228,201,0,56,112,224,0,19,205,7,48,3,36,67,
  166,24,49,193,128,233,197,75,46,92,106,209,18,11,150,86,172,244,243,59,101,202,40,81,
  62,121,242,38,77,46,89,114,71,36,69,134,0,233,177,99,67,142,28,111,220,88,163,198,
  190,190,9,140,24,49,226,151,113,66,197,11,22,244,38,17,194,195,134,11,6,52,80,136,
  224,128,65,130,1,0,46,92,184,240,130,188,134,12,25,98,199,14,158,187,39,74,148,8,
  29,186,146,36,5,7,142,156,53,57,114,228,104,123,104,208,168,73,43,84,40,50,100,204,
  126,165,73,51,88,48,98,183,62,125,250,244,92,185,122,237,154,85,143,158,86,173,98,141,
  34,69,138,212,131,232,168,2,137,94,167,104,36,73,33,59,99,34,187,200,40,100,12,98,
  98,222,1,2,19,22,44,61,20,172,130,166,214,180,111,192,73,180,149,54,81,142,159,204,
  75,219,231,255,199,99,207,252,138,20,40,16,43,147,193,186,61,245,151,50,29,145,116,181,
  96,174,228,240,46,232,79,118,100,4,61,213,4,239,210,118,25,199,1,228,255,90,211,202,
  21,157,90,39,19,205,170,30,200,75,120,124,58,102,72,142,99,0,13,254,227,203,115,84,
  37,82,223,97,217,238,153,185,97,190,103,53,76,102,27,100,190,169,180,146,92,197,6,89,
  161,28,218,211,138,27,231,112,225,59,140,52,205,251,1,173,171,31,139,173,28,2,93,129,
  92,169,36,231,208,170,37,219,5,65,76,85,12,57,69,70,229,12,222,251,82,192,30,200,
  103,151,198,1,73,242,117,150,226,133,151,1,38,192,79,116,181,56,54,186,48,137,217,90,
  197,129,236,203,59,203,200,174,192,4,132,234,176,173,192,177,16,242,101,142,226,149,92,200,
  166,97,247,200,81,116,97,237,16,69,222,34,181,177,155,54,105,95,121,163,158,19,186,206,
  5,191,68,76,185,108,171,120,15,223,12,8,105,82,64,191,48,1,218,34,79,174,227,47,
  42,210,61,31,44,196,215,86,120,225,15,241,3,155,58,23,189,230,29,190,83,69,131,166,
  59,38,4,239,13,75,8,66,234,149,37,136,91,57,117,142,229,160,3,185,70,30,135,82,
  4,114,173,44,16,156,165,78,48,74,4,157,28,14,184,42,15,39,112,142,140,129,165,137,
  144,55,194,221,8,221,112,25,110,31,62,236,182,125,56,14,174,13,109,130,198,37,185,111,
  187,203,178,113,99,119,49,70,238,193,159,181,225,74,71,155,24,237,34,230,41,109,134,130,
  137,155,156,17,13,99,218,117,87,44,12,72,223,182,254,216,186,105,169,163,154,58,110,89,
  143,231,250,245,58,88,81,5,227,10,19,122,25,203,198,49,63,3,76,22,104,201,146,181,
  72,228,88,106,190,46,174,30,187,133,129,186,167,29,84,222,144,217,106,103,45,242,197,188,
  99,175,27,77,194,152,151,232,243,160,223,247,171,122,10,103,128,22,33,46,117,227,236,52,
  78,106,45,33,21,243,211,4,160,53,47,245,123,211,125,181,57,226,83,62,77,230,141,116,
  58,142,72,88,125,13,30,214,54,183,4,147,133,72,49,169,47,166,86,181,73,44,246,246,
  132,200,166,139,83,228,216,244,157,115,207,251,222,174,57,6,158,171,169,200,220,140,160,115,
  115,141,203,78,103,3,102,24,179,230,251,109,162,213,211,249,30,175,151,74,204,245,123,234,
  118,211,207,180,191,0,113,35,42,209,187,251,87,249,28,56,48,176,119,143,246,254,174,198,
  102,138,208,16,252,7,44,184,82,152,54,242,137,204,109,179,220,253,102,200,254,66,108,223,
  127,126,91,241,233,110,128,211,239,91,168,107,20,71,163,249,201,39,161,123,150,175,199,208,
  231,239,64,142,26,247,40,251,240,218,136,83,216,131,137,205,95,163,155,242,218,66,96,247,
  241,158,9,128,11,43,129,96,79,5,34,91,92,98,99,83,145,99,143,2,47,179,191,149,
  237,139,67,254,105,136,18,34,186,46,12,53,96,12,17,232,57,245,233,8,252,179,161,203,
  157,148,42,175,249,53,41,5,51,240,120,67,7,11,0,127,26,50,0,149,206,194,229,11,
  172,129,200,100,34,8,138,244,226,101,144,79,51,225,208,146,172,99,58,198,86,87,171,93,
  251,198,42,48,104,73,192,204,89,29,70,207,224,4,225,112,183,216,96,16,56,16,40,15,
  52,185,125,51,248,200,238,204,225,199,34,74,153,170,129,23,215,184,212,244,234,140,255,10,
  248,205,55,95,21,4,231,21,73,80,245,253,79,174,12,96,69,227,199,13,208,220,16,122,
  218,0,112,47,155,149,110,32,197,250,246,26,84,15,156,185,19,123,155,180,60,36,102,181,
  135,60,48,224,92,218,202,87,122,143,26,21,108,95,102,74,46,117,147,222,16,128,30,233,
  214,57,48,214,211,207,115,195,246,108,244,126,240,174,158,134,196,244,145,186,75,213,184,195,
  212,118,246,145,121,68,114,231,207,7,251,224,87,146,43,182,164,158,101,160,61,116,39,246,
  223,19,161,175,211,50,161,63,13,111,112,113,96,124,128,76,155,244,6,48,103,175,26,85,
  208,3,193,124,80,180,181,108,226,18,42,65,5,19,152,225,238,168,150,214,122,140,113,143,
  214,81,14,195,139,224,224,127,179,218,194,152,114,95,89,204,205,239,158,199,46,14,4,129,
  209,171,92,196,69,224,198,130,225,218,11,151,77,231,199,223,173,83,239,169,202,242,248,51,
  117,161,25,25,51,80,73,33,206,75,231,164,18,146,190,1,9,106,208,251,32,53,99,75,
  205,144,242,107,4,233,56,140,178,20,243,42,229,120,74,220,146,227,123,206,255,217,211,70,
  44,72,50,72,149,133,114,229,49,125,162,233,6,165,236,180,222,11,179,104,183,35,14,233,
  16,232,102,57,123,231,208,167,48,245,108,169,147,190,232,241,134,189,89,158,209,29,95,214,
  89,114,48,155,148,245,211,99,189,217,82,113,43,39,87,98,138,135,39,173,145,128,114,118,
  156,194,54,100,76,59,13,121,188,47,208,143,51,180,68,131,45,243,91,113,238,150,247,234,
  11,210,220,49,164,41,192,205,155,176,32,174,124,147,116,195,29,18,91,67,57,255,194,126,
  65,4,111,215,78,152,188,232,237,198,42,144,152,12,142,38,219,219,10,109,15,50,57,200,
  211,66,102,103,138,168,119,157,49,241,46,88,76,233,154,195,164,142,219,208,16,230,215,76,
  200,164,128,142,76,183,90,201,219,40,89,60,130,225,86,158,144,198,16,71,152,162,96,194,
  97,240,145,177,252,20,18,249,166,210,8,120,72,231,76,235,215,160,135,49,98,102,117,99,
  194,242,23,201,9,184,107,53,227,101,96,252,42,159,86,247,253,135,54,155,214,111,111,109,
  86,37,10,205,41,72,7,70,108,164,165,244,182,177,194,167,254,27,199,244,136,16,22,179,
  221,220,16,9,158,43,99,131,93,84,76,119,151,94,235,233,48,63,155,243,143,80,60,230,
  224,90,173,113,50,102,251,158,115,35,228,19,119,24,90,238,210,248,31,137,178,237,119,166,
  151,3,236,189,210,211,136,65,210,46,130,79,228,124,170,199,91,85,134,120,102,84,49,5,
  15,162,5,236,88,86,169,213,182,104,169,182,253,6,122,151,222,113,112,120,171,223,169,139,
  229,9,252,65,110,108,74,234,127,64,109,63,82,115,243,26,189,27,135,215,146,23,126,249,
  44,217,50,149,173,236,169,117,13,144,211,61,163,140,141,25,146,251,92,69,85,186,122,193,
  145,209,117,219,113,232,225,12,172,110,0,26,161,80,28,13,32,124,216,13,191,237,163,0,
  0,0,192,226,41,250,1,212,1,151,1,210,174,101,203,150,237,108,91,182,188,133,192,55,
  48,142,28,57,114,147,187,114,229,43,48,100,200,144,113,25,241,226,205,203,146,229,44,62,
  6,146,110,221,186,117,233,78,215,238,221,187,119,237,110,247,139,65,131,6,13,107,96,177,
  139,47,95,254,82,239,123,249,246,237,219,151,143,71,157,58,117,120,204,99,219,221,12,25,
  50,196,192,129,3,7,59,64,160,64,129,130,175,0,128,0,1,2,22,0,102,49,52,108,
  216,176,65,227,215,175,98,194,112,245,186,235,189,122,249,73,203,214,101,160,100,145,194,228,
  106,88,178,160,153,82,85,203,20,170,202,64,121,42,234,129,2,5,34,69,10,147,166,157,
  57,139,15,148,167,79,173,62,103,206,28,72,223,179,103,143,23,82,132,24,17,186,166,108,
  80,165,91,135,200,147,34,69,174,112,25,74,136,144,33,67,152,4,193,242,67,137,18,165,
  124,152,248,144,193,213,14,30,60,77,201,57,36,72,144,232,208,105,71,195,205,166,184,102,
  131,70,213,213,168,33,115,82,100,158,12,25,51,96,138,1,147,75,47,92,98,169,5,75,
  42,173,80,73,196,8,146,80,164,220,137,18,38,64,230,209,199,97,148,1,35,139,46,88,
  228,224,33,210,52,21,163,216,132,8,18,71,210,128,97,151,138,186,28,239,188,120,219,125,
  215,110,93,186,191,231,126,199,37,55,238,183,111,135,155,165,159,44,91,2,218,114,37,162,
  43,219,118,219,246,218,108,215,242,88,135,199,180,213,166,133,86,26,180,83,50,154,194,172,
  51,102,202,144,25,35,38,12,88,94,125,241,138,171,46,92,105,181,69,43,172,178,96,185,
  98,21,85,85,168,146,106,138,148,40,80,57,245,196,169,40,77,42,80,80,98,193,98,75,
  150,88,148,36,9,146,163,138,50,82,212,80,68,134,134,105,40,140,160,132,4,245,19,144,
  159,122,242,209,211,78,60,118,250,40,200,71,148,115,162,200,73,71,78,55,225,184,169,38,
  27,53,205,68,99,166,152,100,196,244,18,140,23,72,105,180,228,162,165,149,88,172,148,146,
  138,148,78,66,113,82,73,38,74,150,41,169,140,145,72,140,20,146,136,144,62,2,241,113,
  28,117,224,56,230,157,49,52,218,160,81,134,140,111,109,106,177,45,218,228,15,153,104,255,
  62,219,236,247,202,13,150,37,251,61,118,149,143,253,94,172,193,176,191,118,245,202,245,183,
  94,235,183,214,88,179,254,234,183,213,170,83,149,57,181,168,212,239,55,212,167,119,186,105,
  151,207,244,187,84,233,213,26,37,250,207,159,72,63,58,105,209,161,66,191,15,26,232,247,
  62,247,252,230,57,99,103,78,155,93,143,249,173,73,243,229,153,95,153,48,99,126,249,117,
  185,129,178,217,252,182,180,248,101,121,114,202,239,202,71,126,85,162,76,249,228,215,228,37,
  127,73,134,252,21,57,242,67,126,65,86,209,227,31,63,126,59,114,204,241,187,81,99,198,
  25,191,24,255,94,164,216,226,183,226,119,226,6,37,142,144,6,47,196,179,13,31,114,137,
  233,112,211,27,100,36,53,66,132,12,23,26,60,216,204,132,164,230,19,83,130,23,12,134,
  227,3,199,183,143,64,128,93,67,198,52,175,51,80,161,149,104,247,187,191,246,196,192,224,
  211,139,41,93,114,160,126,106,243,181,184,249,112,4,157,144,28,58,116,232,124,58,97,194,
  28,198,7,44,89,178,100,125,89,180,108,217,178,101,11,151,46,93,186,190,46,76,208,164,
  241,242,229,203,215,190,200,152,33,242,11,76,152,48,97,11,51,131,6,13,154,209,136,17,
  35,134,12,57,114,189,0,1,2,68,72,154,52,167,81,146,27,55,113,223,178,237,82,195,
  134,13,155,207,166,76,153,203,24,65,130,4,201,72,132,16,33,66,100,34,40,148,93,171,
  13,84,181,118,240,224,193,179,75,151,187,232,249,124,206,180,105,211,230,204,103,48,77,187,
  26,180,121,150,44,89,26,115,231,206,157,49,143,33,102,172,14,29,235,160,96,1,130,4,
  9,18,32,64,144,16,37,202,81,20,69,166,76,153,178,43,67,133,106,84,156,238,137,203,
  94,152,49,219,153,35,71,59,114,6,237,24,40,105,159,56,185,202,108,102,204,168,124,43,
  63,173,90,181,106,87,195,241,117,76,97,196,136,209,148,167,128,90,20,43,86,187,130,246,
  3,130,116,93,50,20,64,61,157,35,43,157,59,251,234,35,137,156,28,73,77,192,121,204,
  100,206,92,77,155,99,93,205,203,137,204,117,23,197,252,89,105,133,202,67,54,164,98,41,
  67,233,36,147,173,140,167,4,201,68,140,152,41,228,35,251,0,114,134,71,45,150,226,216,
  86,27,179,200,160,209,13,70,23,89,92,182,138,155,109,2,69,21,18,95,41,2,4,7,
  15,165,174,33,30,6,11,37,132,32,41,160,9,8,168,160,193,62,0,101,222,251,94,190,
  245,10,125,23,79,71,187,108,175,253,59,14,216,110,223,254,108,155,45,57,61,118,158,182,
  170,68,156,125,233,18,52,105,104,2,27,182,175,100,99,169,1,215,105,181,85,23,175,46,
  209,140,39,235,176,162,249,79,213,81,101,229,74,66,83,79,234,244,232,209,115,7,170,167,
  115,42,99,196,136,53,197,36,78,156,56,74,230,36,61,164,227,195,135,175,188,140,94,81,
  68,13,13,23,46,161,111,130,30,208,251,57,55,110,220,242,249,205,154,53,139,135,29,59,
  118,237,60,157,93,229,60,156,119,115,123,246,236,101,243,106,126,52,31,204,68,75,230,197,
  160,67,135,46,152,247,178,53,107,214,106,137,101,43,193,82,121,177,98,197,22,65,114,201,
  66,133,30,101,39,223,49,228,131,252,143,30,191,227,215,175,95,111,172,241,51,176,133,145,
  34,5,175,204,162,253,110,241,226,112,83,92,177,176,219,142,59,49,73,178,100,201,134,125,
  111,131,183,14,51,28,164,173,9,23,42,68,120,176,83,173,13,26,188,193,5,11,158,96,
  193,7,28,184,230,128,2,95,92,4,125,1,226,35,114,165,152,236,61,118,157,60,121,225,
  189,188,120,207,206,93,117,213,125,57,115,163,251,20,38,113,207,225,13,156,183,185,173,45,
  127,97,133,97,70,184,166,84,223,244,0,218,145,30,125,79,158,223,185,129,175,95,217,167,
  154,234,129,86,183,90,53,224,128,2,3,206,84,223,3,124,157,243,92,128,128,143,202,251,
  57,105,122,102,202,126,76,24,117,127,127,235,98,183,143,188,246,105,27,250,32,111,182,44,
  217,177,202,152,29,102,204,213,134,189,88,171,53,113,90,195,175,94,31,88,245,42,214,153,
  54,253,40,210,125,254,156,103,207,117,238,204,33,215,174,47,106,116,157,48,243,164,58,223,
  77,220,234,179,104,39,179,50,189,34,119,233,213,87,99,197,250,234,85,172,123,191,107,149,
  106,170,83,165,10,245,169,81,165,126,213,78,63,101,250,76,153,54,61,122,23,28,42,109,
  187,244,202,146,152,244,40,210,23,109,52,81,161,67,129,250,220,167,207,159,60,247,212,121,
  231,206,215,169,115,167,205,155,56,175,57,115,204,207,242,151,45,93,86,185,85,67,148,116,
  167,252,201,146,142,128,12,25,148,17,29,231,250,88,71,30,230,66,116,139,163,91,14,215,
  128,241,251,193,88,238,247,187,176,139,123,217,93,2,197,87,136,51,65,238,219,16,35,114,
  120,225,132,58,136,240,95,20,50,200,224,219,136,32,120,5,191,28,7,2,63,122,52,17,
  3,227,238,19,160,109,223,0,222,155,175,50,13,245,222,27,219,239,247,110,30,186,119,241,
  254,214,165,123,242,100,186,113,63,238,179,110,219,182,125,243,113,79,197,217,94,219,55,153,
  2,166,90,218,95,144,51,2,202,42,83,22,140,216,99,86,154,232,21,210,93,219,238,29,
  53,208,45,86,28,98,61,138,56,183,89,213,170,213,171,86,61,82,81,165,14,10,149,43,
  79,84,52,213,116,81,207,179,163,72,167,116,233,224,142,18,15,36,57,79,160,32,154,80,
  67,187,6,131,233,168,50,121,77,40,185,154,153,36,201,112,162,169,16,133,40,12,131,22,
  107,188,1,66,29,113,237,20,10,203,254,255,29,8,210,111,48,2,160,33,242,123,160,229,
  128,81,8,21,73,105,86,184,50,114,175,11,79,142,148,33,99,114,146,168,211,75,140,124,
  8,167,28,72,90,181,230,243,112,179,123,160,242,72,161,51,165,30,55,113,107,245,67,170,
  16,4,190,203,76,232,214,48,36,5,93,61,244,75,7,57,249,114,159,80,198,64,144,135,
  88,247,22,156,36,137,223,65,198,164,19,54,243,124,204,61,131,46,86,77,18,31,128,61,
  192,245,162,141,211,131,151,138,251,119,28,153,24,138,224,40,227,228,97,47,49,8,60,10,
  26,120,148,173,90,184,129,229,225,159,51,134,137,145,149,4,80,162,131,223,185,222,95,110,
  23,247,14,146,79,42,12,220,241,184,177,226,183,65,26,57,92,66,101,39,244,198,227,203,
  136,145,207,60,41,160,12,168,106,64,86,206,15,6,124,75,27,96,24,96,180,242,177,109,
  134,50,164,213,236,61,129,223,11,140,63,235,202,118,153,235,137,15,225,179,230,39,82,50,
  9,203,96,120,19,135,236,204,50,132,13,58,240,46,52,13,5,115,187,25,95,230,171,65,
  69,169,209,113,149,138,102,64,203,218,88,69,214,104,70,28,79,138,108,45,156,150,198,96,
  89,207,177,13,29,37,66,169,11,227,195,166,56,22,61,21,99,134,141,85,141,17,113,139,
  158,253,81,79,245,17,199,186,114,68,164,155,170,195,61,30,200,21,27,4,61,31,70,41,
  240,51,62,146,241,176,103,204,156,176,211,253,222,252,129,191,160,247,178,131,22,207,170,249,
  249,238,182,73,219,183,165,89,67,234,36,112,230,179,97,151,111,120,176,88,118,215,223,162,
  6,176,151,93,59,85,12,167,205,222,130,91,45,17,54,72,146,181,40,185,12,98,87,249,
  93,162,129,29,8,63,19,171,242,26,126,57,16,231,4,0,60,207,157,166,133,120,92,111,
  29,51,31,185,185,221,91,134,245,103,179,203,204,56,132,191,110,137,59,154,185,170,149,66,
  70,36,124,150,49,53,248,145,243,27,196,128,206,205,71,121,254,197,48,148,92,140,183,118,
  127,224,109,51,231,167,243,106,188,239,240,0,221,167,188,200,156,215,115,141,122,86,133,251,
  194,157,12,14,165,221,94,160,237,59,242,182,217,83,27,216,94,211,85,115,196,171,166,121,
  155,166,207,29,125,123,5,150,248,228,101,146,250,196,103,19,211,17,29,30,224,244,51,28,
  101,69,108,9,29,15,185,43,187,92,70,51,47,66,134,210,140,35,236,112,99,44,20,131,
  56,106,104,194,245,155,33,39,62,221,202,73,147,49,192,176,140,94,143,229,46,184,145,65,
  164,156,161,60,211,113,11,156,120,215,202,27,43,0,137,103,31,114,115,105,10,10,219,22,
  128,180,245,23,199,35,228,36,6,120,230,148,82,12,147,35,253,77,105,3,106,156,21,205,
  233,176,33,204,223,170,182,131,59,99,188,180,22,112,207,185,165,171,49,23,59,129,70,53,
  103,250,211,181,194,81,54,119,48,205,87,46,250,168,217,10,142,28,70,93,36,43,138,241,
  111,202,83,245,221,127,182,76,97,2,129,58,35,96,4,183,54,162,76,172,131,199,214,130,
  38,25,245,130,207,65,138,145,28,143,45,241,150,20,52,137,238,217,69,8,16,186,49,194,
  56,152,149,62,87,185,181,149,192,105,66,235,154,49,116,240,120,225,100,168,157,42,13,177,
  142,22,203,16,202,232,206,31,80,217,170,212,255,118,83,25,252,194,137,165,15,31,191,83,
  19,148,1,224,111,94,161,22,168,152,237,188,71,203,198,240,57,57,80,245,188,8,76,97,
  40,16,116,116,132,231,50,148,6,3,69,128,188,38,90,28,240,179,50,164,225,62,190,61,
  168,216,43,11,131,253,218,196,177,243,224,39,95,246,10,189,134,163,5,0,79,13,185,172,
  228,85,65,78,97,48,74,224,164,96,78,219,5,92,53,124,78,133,62,114,199,72,22,7,
  189,146,127,57,153,78,149,121,2,91,42,2,27,148,125,63,44,14,247,53,186,77,73,250,
  16,165,192,173,146,69,87,148,229,129,54,245,80,171,65,161,116,242,17,182,72,151,33,13,
  31,141,138,19,133,155,173,21,164,165,43,115,11,31,61,250,149,55,114,7,74,165,110,138,
  113,160,150,210,117,59,15,229,172,73,247,144,46,157,164,207,18,182,49,220,45,251,189,139,
  65,163,91,210,41,66,64,39,86,171,255,218,192,132,127,234,248,136,27,128,243,169,210,169,
  106,101,191,240,57,190,130,63,183,141,178,54,220,209,83,157,180,250,110,61,15,218,79,248,
  51,146,172,134,50,213,50,244,247,58,156,163,246,8,111,153,233,164,138,134,176,118,21,39,
  185,124,133,95,166,125,167,197,18,17,121,15,130,215,173,36,51,163,247,10,227,5,240,252,
  239,221,215,94,97,156,56,138,105,254,191,192,32,199,158,39,52,79,129,3,8,158,249,71,
  9,126,66,72,170,50,54,214,227,88,214,226,5,6,247,176,62,17,41,55,44,22,19,138,
  92,71,1,11,179,114,27,10,98,211,10,173,22,255,205,105,179,223,50,0,184,226,185,56,
  57,133,159,248,27,246,221,222,79,240,119,137,122,48,51,123,216,198,113,47,8,112,25,38,
  216,230,188,13,130,117,129,173,228,225,160,99,211,154,237,76,196,175,199,86,192,96,202,212,
  216,21,191,215,45,130,75,0,157,160,10,189,34,16,161,203,54,125,240,31,206,65,172,120,
  170,212,7,186,154,116,232,220,234,178,252,166,127,98,236,151,65,150,119,215,179,159,180,7,
  158,140,39,31,31,129,108,229,213,38,145,175,249,1,15,31,180,111,167,226,114,131,142,230,
  128,185,6,184,79,183,106,105,180,45,121,94,222,136,70,37,153,11,252,202,250,37,210,193,
  62,215,6,47,140,151,107,255,92,222,170,168,107,151,96,56,118,171,32,67,5,171,194,110,
  9,255,92,193,55,172,54,54,40,131,206,118,167,72,230,21,189,247,108,247,227,188,116,169,
  45,185,247,99,230,123,54,88,87,3,192,20,247,234,119,216,104,43,5,190,44,149,41,22,
  131,135,66,64,207,131,137,216,237,111,208,125,184,226,22,128,102,204,243,120,231,127,60,249,
  30,149,143,16,218,96,180,166,137,50,13,43,118,101,153,180,247,47,169,61,146,208,151,181,
  209,108,246,163,195,162,192,183,3,172,144,62,87,218,108,89,109,228,228,9,234,125,45,42,
  75,146,133,9,59,146,150,224,14,242,60,118,131,168,85,145,170,145,88,195,37,195,108,154,
  10,33,74,141,21,120,248,191,50,88,124,127,212,82,134,230,148,115,101,5,232,141,217,184,
  113,7,197,135,250,58,252,132,69,162,44,175,188,5,199,217,185,32,65,96,164,39,217,235,
  17,42,33,170,7,89,247,30,56,16,96,154,83,227,208,41,175,15,167,237,129,177,139,67,
  8,13,157,233,242,110,8,195,93,153,129,170,117,54,217,249,36,177,78,136,10,12,43,141,
  232,65,132,200,200,233,248,66,124,164,128,197,26,149,85,233,36,33,35,200,236,5,4,151,
  239,136,185,64,35,22,201,225,101,63,124,238,118,78,46,237,87,78,58,74,86,55,13,235,
  95,63,53,201,252,10,26,120,121,173,155,25,193,148,63,73,194,51,214,252,154,180,206,136,
  161,10,190,137,234,250,104,108,246,68,115,254,22,54,67,70,61,254,219,25,176,242,241,30,
  203,64,60,143,193,53,90,165,68,224,84,68,10,55,139,109,13,67,81,22,76,216,205,50,
  184,194,77,108,35,59,154,217,252,150,182,12,186,192,105,240,43,158,44,198,226,136,107,120,
  116,132,0,154,121,40,12,55,192,242,164,57,124,1,53,142,103,114,174,116,51,38,56,105,
  113,195,146,171,197,43,12,5,41,35,248,149,97,165,12,223,210,48,172,148,9,127,149,20,
  173,220,5,232,169,209,142,162,27,217,123,203,45,101,10,58,1,144,0,117,0,79,16,65,
  129,3,10,24,64,85,236,235,136,145,34,68,31,34,244,127,238,243,158,241,180,115,233,58,
  231,196,121,115,167,219,100,179,102,52,102,30,19,230,47,187,172,37,203,87,62,229,79,30,
  137,145,23,33,82,72,132,3,217,199,30,81,119,132,186,81,99,27,103,44,227,133,11,22,
  79,175,112,170,2,69,19,73,108,10,241,97,3,43,166,123,120,4,171,165,213,13,159,80,
  194,4,86,16,134,176,122,176,161,85,131,7,172,22,172,30,184,86,6,78,96,128,159,125,
  181,126,180,173,26,45,154,232,131,22,42,8,208,122,242,153,231,78,58,203,25,206,6,39,
  173,220,60,245,51,211,124,194,138,204,98,30,140,151,31,172,184,108,201,130,229,66,171,43,
  55,13,97,133,202,85,162,156,242,227,106,169,37,55,18,202,20,19,147,145,40,249,119,82,
  129,17,63,23,9,116,34,135,14,81,20,4,10,8,141,30,171,137,58,176,67,198,117,44,
  120,10,42,70,142,165,96,224,72,186,241,20,6,27,227,137,81,227,83,84,84,26,223,139,
  45,92,76,101,79,44,166,28,57,41,85,177,66,138,7,138,20,83,12,78,40,45,97,66,
  10,200,8,18,83,77,101,14,1,34,136,153,148,60,236,112,7,15,75,74,28,164,112,208,
  176,65,42,201,12,45,148,114,65,138,201,21,40,40,21,49,130,210,58,147,58,112,16,95,
  183,239,255,125,181,255,191,187,255,207,253,247,223,251,219,253,175,123,247,246,253,246,103,189,
  221,191,111,251,253,254,189,239,221,223,254,255,206,250,111,214,230,186,255,255,173,251,237,255,
  127,251,255,255,255,127,251,236,199,254,199,98,215,88,44,246,234,254,95,95,255,125,159,245,
  189,159,219,89,111,237,172,255,110,251,255,127,231,186,127,219,254,223,110,45,161,255,220,243,
  155,54,108,206,244,139,150,179,180,210,228,196,145,30,127,7,212,56,126,99,26,191,248,169,
  139,157,94,113,21,81,52,113,83,16,127,120,135,165,23,90,120,5,165,8,73,59,8,111,
  255,254,189,245,239,220,255,255,183,90,255,255,223,117,239,126,247,173,245,173,255,255,173,247,
  94,255,255,255,255,145,30,233,145,144,254,255,255,191,234,127,127,253,99,239,191,42,118,44,
  27,155,253,85,170,170,170,85,191,198,110,237,223,251,239,117,253,221,182,125,44,195,254,199,
  126,247,255,103,179,89,203,254,207,178,179,255,255,255,255,239,250,122,236,15,251,95,221,111,
  152,251,223,191,174,29,118,236,122,195,98,223,126,239,181,253,219,219,223,23,255,63,0,0,
  95,165,250,85,35,253,127,171,53,210,72,255,251,253,110,125,134,61,108,246,63,214,176,179,
  95,166,218,190,61,166,82,189,85,255,235,85,171,84,51,213,255,221,153,181,185,173,99,95,
  89,123,247,223,253,179,175,63,59,139,101,51,44,203,174,177,216,221,95,95,187,215,214,199,
  254,173,215,43,246,181,44,236,255,181,110,237,92,235,254,62,182,253,94,236,127,191,187,221,
  215,239,247,255,251,239,223,95,255,250,219,174,255,117,93,215,247,255,223,127,191,239,239,255,
  255,191,239,231,222,239,246,189,191,247,190,183,253,190,245,91,7,135,208,168,115,212,61,169,
  74,210,1,227,18,74,92,58,157,76,123,239,170,3,83,35,152,88,32,148,131,64,34,8,
  5,201,8,8,135,16,130,17,66,156,144,16,34,56,66,34,82,162,36,29,1,101,161,73,
  48,187,63,201,32,56,200,0,219,36,9,136,67,43,186,136,31,65,243,91,109,150,236,107,
  167,175,11,108,102,234,5,255,220,248,42,109,0,28,50,61,229,91,116,222,174,76,254,97,
  19,36,19,251,26,0,22,30,70,13,122,226,191,192,190,131,170,200,22,118,155,201,63,141,
  176,206,191,35,124,190,232,204,191,39,118,253,106,43,255,9,143,224,151,195,163,30,180,158,
  208,7,166,255,63,88,46,194,139,227,83,55,250,227,208,118,13,178,109,185,103,151,100,217,
  200,25,164,3,129,73,58,254,209,71,86,233,231,35,145,251,226,133,15,128,151,179,11,13,
  6,44,183,34,43,163,230,225,143,141,28,70,123,69,30,229,7,98,127,118,197,167,2,167,
  157,99,123,241,104,56,204,64,81,130,155,9,110,94,141,235,90,31,88,125,22,39,4,139,
  206,35,98,3,202,230,249,234,114,124,131,185,20,69,244,224,128,208,124,126,173,196,159,10,
  88,249,207,35,97,9,159,98,119,68,227,46,174,176,232,133,50,37,245,209,190,226,64,7,
  20,60,220,114,224,91,53,36,91,56,114,29,194,54,54,71,181,82,233,53,226,197,58,89,
  60,165,141,216,101,84,40,99,166,96,180,55,215,193,186,44,119,200,139,254,80,114,255,207,
  188,209,13,193,113,177,31,194,46,173,104,143,71,242,233,181,217,87,108,31,3,198,206,144,
  127,247,44,186,102,251,190,133,67,103,58,133,64,133,177,19,4,218,223,43,119,217,13,4,
  27,181,1,155,39,174,13,193,7,77,61,236,42,174,55,69,209,187,189,205,20,218,202,170,
  235,149,157,231,138,221,144,145,181,185,147,255,110,130,96,92,209,172,99,101,136,111,100,44,
  226,105,50,164,144,177,215,192,43,66,198,244,239,215,94,172,187,231,156,211,247,27,39,187,
  196,167,21,79,245,42,185,244,207,170,175,190,235,214,174,109,185,78,138,110,92,108,0,179,
  159,60,78,200,173,161,156,195,216,116,251,216,45,119,128,183,228,36,132,231,206,205,80,6,
  158,200,41,4,215,179,166,225,67,246,146,232,162,157,105,233,201,108,195,141,99,214,170,65,
  34,191,63,14,105,177,167,239,67,236,33,12,237,128,104,117,13,61,159,187,67,100,255,197,
  72,45,69,207,111,230,151,120,115,182,105,75,140,71,121,51,229,122,19,190,240,219,52,136,
  91,1,183,217,188,220,126,180,197,203,43,185,89,83,98,183,38,108,8,212,58,202,226,57,
  161,216,135,76,68,120,221,96,106,47,100,244,135,43,6,232,154,238,52,157,121,218,67,146,
  77,231,85,54,181,94,190,119,31,167,59,181,245,244,248,204,22,214,164,216,142,163,52,153,
  26,50,231,255,76,220,205,26,21,25,64,237,7,113,222,201,223,56,202,244,188,216,219,100,
  98,130,213,62,86,163,108,214,159,214,104,249,187,9,167,111,145,229,29,188,20,211,153,186,
  67,61,187,253,108,179,191,244,60,89,95,186,87,244,99,26,195,59,8,51,249,167,27,13,
  122,154,187,246,161,127,146,99,236,164,225,120,227,136,228,110,11,159,200,103,32,136,128,112,
  113,159,129,71,55,224,223,53,86,87,79,100,65,3,117,131,225,102,207,91,206,151,63,117,
  194,187,223,111,110,24,203,123,205,27,71,186,39,89,227,251,120,187,172,35,187,157,86,246,
  114,205,38,156,131,32,75,219,94,80,26,255,183,250,133,98,123,193,248,153,127,180,96,6,
  144,229,57,224,13,148,9,123,30,5,103,196,227,207,128,245,121,10,173,2,246,95,208,206,
  165,30,80,84,235,38,138,46,240,114,109,72,167,210,237,6,46,30,36,247,99,183,240,141,
  22,8,0,212,238,227,194,45,35,234,199,73,168,147,48,199,41,62,67,189,252,25,88,30,
  113,77,178,12,45,98,250,245,63,57,133,41,128,221,224,142,195,239,232,184,82,209,249,193,
  216,240,26,223,182,139,58,39,65,236,192,35,225,128,223,2,134,99,255,159,127,137,190,186,
  109,64,98,218,244,254,27,165,204,215,182,34,101,201,71,156,208,79,239,30,155,61,109,242,
  166,237,38,29,216,111,110,181,190,150,203,214,220,209,194,197,191,53,25,118,41,150,225,41,
  249,28,1,4,150,236,38,54,13,103,143,240,223,179,181,176,216,47,199,43,185,239,184,99,
  179,33,49,234,205,73,82,90,244,123,36,104,31,165,19,244,49,165,139,101,121,110,249,54,
  235,211,127,150,247,9,48,158,96,217,223,158,22,241,23,60,32,170,51,98,157,164,94,112,
  227,76,46,22,102,180,159,107,66,243,8,200,218,242,226,188,161,14,253,57,61,226,5,31,
  72,251,62,39,181,128,217,57,53,134,189,78,247,1,48,103,172,212,198,44,8,61,180,95,
  69,1,117,121,83,99,139,156,198,241,8,125,97,252,92,98,224,50,25,39,218,187,14,95,
  197,122,202,107,244,163,184,92,22,243,199,95,14,29,46,86,82,165,163,14,136,255,110,89,
  142,148,171,99,44,87,229,216,227,4,184,45,155,46,135,67,212,214,112,43,117,66,71,188,
  84,230,134,166,117,131,2,47,141,3,156,117,156,198,55,245,108,234,135,31,63,159,131,120,
  97,216,9,221,227,151,48,26,115,222,208,254,47,73,28,152,255,9,10,226,201,177,4,130,
  6,104,224,108,17,221,14,214,77,92,154,54,32,30,102,13,159,129,190,150,173,104,17,108,
  194,227,207,188,37,89,142,37,193,49,14,68,20,77,162,156,177,123,193,83,20,141,251,6,
  122,18,222,181,55,77,119,249,238,50,138,86,163,81,14,2,215,38,158,77,249,30,196,95,
  44,98,205,12,101,202,179,50,184,44,90,69,8,253,37,213,105,56,139,154,149,9,227,51,
  187,61,163,73,88,15,255,64,237,82,252,112,239,94,132,171,129,226,118,115,107,249,3,115,
  92,183,245,9,73,255,122,133,23,29,76,213,88,238,223,158,193,152,134,232,211,102,124,2,
  199,155,37,29,82,184,158,215,161,242,146,99,238,31,107,79,106,3,246,67,60,235,28,107,
  17,98,16,57,29,56,71,90,119,21,179,246,114,212,95,54,123,217,212,150,115,34,250,98,
  132,191,235,112,71,129,177,231,94,104,238,195,44,209,166,36,143,233,74,235,228,54,249,130,
  213,187,114,183,118,64,44,138,65,217,249,44,191,206,209,88,68,183,133,183,122,95,19,43,
  99,96,202,110,219,100,253,165,194,108,221,170,86,70,231,129,210,38,143,77,12,148,161,15,
  178,193,171,49,223,165,98,142,90,119,154,115,199,12,205,10,99,80,140,191,94,19,127,102,
  179,131,199,173,228,172,122,64,38,58,169,110,51,216,91,98,199,105,201,86,45,69,147,88,
  3,9,37,57,96,236,227,220,112,154,72,52,235,5,125,159,214,118,230,13,45,2,50,150,
  174,149,201,67,154,161,237,190,95,222,238,39,134,182,221,89,20,192,27,36,143,114,181,99,
  40,96,137,162,55,54,97,198,196,33,189,26,166,38,215,7,128,241,53,92,195,78,189,63,
  68,151,153,8,243,19,205,191,89,227,65,18,44,135,81,231,156,48,149,57,78,191,11,68,
  153,136,118,83,115,160,198,25,154,245,168,219,58,121,82,102,198,99,23,193,240,143,215,110,
  230,4,188,16,25,161,183,52,37,60,89,120,204,156,52,66,106,97,19,236,202,102,233,172,
  26,66,173,65,45,224,86,156,252,157,145,101,40,78,31,115,140,79,222,238,129,227,99,206,
  186,219,254,97,169,124,82,251,19,211,68,91,242,161,35,24,10,19,139,231,176,126,185,51,
  15,180,117,34,108,246,106,91,82,125,76,133,168,157,240,80,112,233,40,231,18,96,161,6,
  184,118,92,67,40,64,92,48,107,146,106,8,154,142,116,39,66,196,249,127,136,206,51,195,
  229,129,30,229,140,75,188,75,119,132,192,208,85,66,211,131,170,81,227,131,24,233,31,64,
  236,156,251,26,8,184,54,11,234,235,177,153,249,163,5,199,38,180,168,161,25,160,231,38,
  70,234,223,88,47,14,133,106,198,86,221,110,241,240,53,195,126,233,199,101,220,44,146,73,
  104,86,11,55,91,146,121,75,187,113,239,142,210,246,47,120,140,169,180,155,232,82,170,45,
  255,172,106,216,78,140,94,132,16,198,182,245,198,156,93,180,57,142,162,82,92,217,5,186,
  200,187,214,142,85,108,106,44,245,74,179,119,169,226,164,37,246,204,184,239,50,51,139,49,
  129,109,232,6,34,29,203,30,128,230,22,129,58,138,121,10,215,119,120,142,182,209,100,33,
  171,150,215,12,118,201,200,104,29,26,202,77,214,166,246,62,237,142,61,12,175,77,237,12,
  192,108,10,9,224,153,254,9,177,229,116,218,189,79,82,228,73,200,100,224,102,238,113,172,
  183,121,188,53,104,140,71,201,109,191,134,120,122,57,247,39,149,49,45,50,232,193,142,144,
  233,77,108,222,61,125,240,62,179,192,49,73,222,225,63,2,0,126,253,198,204,218,255,58,
  189,125,79,112,71,148,67,168,92,147,7,240,222,71,27,111,13,23,235,194,218,97,138,239,
  61,146,143,129,109,25,124,175,108,156,81,183,225,118,254,168,168,189,160,225,82,218,125,182,
  74,61,236,7,208,220,142,52,166,148,40,79,158,29,146,110,111,248,100,230,86,24,98,26,
  192,28,4,26,118,156,145,101,220,91,231,55,216,36,3,29,244,208,64,54,61,164,105,136,
  184,55,147,230,144,175,53,23,58,22,61,31,79,114,86,153,68,19,243,140,100,161,26,170,
  174,84,47,226,1,173,36,53,37,31,245,48,25,186,184,215,100,91,4,28,11,235,224,116,
  243,217,207,63,24,167,74,190,25,98,219,79,154,96,174,93,124,228,124,188,190,217,32,172,
  164,179,64,110,81,201,18,44,11,136,213,192,92,238,234,200,220,189,169,76,62,214,185,93,
  108,172,251,216,47,115,218,208,6,72,120,237,214,168,39,195,195,89,78,162,227,106,112,251,
  133,141,86,95,64,167,25,41,55,59,238,184,31,27,149,104,172,238,58,39,113,187,193,141,
  246,51,211,164,73,249,223,185,191,133,192,221,130,44,213,107,186,59,171,111,124,76,243,51,
  235,51,173,248,173,177,27,91,209,198,131,65,70,212,196,132,204,186,162,142,53,209,246,238,
  46,159,237,56,27,130,56,220,191,21,217,21,83,116,44,119,167,236,22,82,207,243,96,252,
  76,124,244,143,149,105,171,236,82,115,0,37,245,196,140,44,172,87,127,91,181,35,192,155,
  137,17,206,92,124,218,186,209,48,216,210,238,194,169,142,121,247,173,159,95,65,69,154,57,
  74,3,239,204,49,170,115,173,126,65,139,242,102,128,107,91,117,249,122,112,213,48,10,163,
  134,30,131,15,63,203,177,53,253,35,39,171,7,68,219,113,115,212,230,91,94,164,14,198,
  228,139,193,97,93,248,141,42,244,98,52,135,154,241,152,161,14,110,54,137,94,123,94,22,
  220,176,181,185,89,7,177,61,7,167,59,7,106,149,90,19,128,138,198,18,187,161,76,128,
  204,4,135,198,238,106,205,232,199,62,82,185,190,161,180,252,104,33,19,107,11,137,95,156,
  173,30,199,185,18,4,30,35,221,110,102,124,115,249,74,182,70,212,223,98,113,92,13,104,
  189,138,199,56,200,251,59,101,175,123,197,90,6,181,185,47,61,44,246,133,53,57,222,25,
  160,228,251,19,248,56,24,134,52,239,119,114,227,25,123,159,114,42,119,153,188,34,56,84,
  110,120,19,209,234,231,85,127,140,143,204,30,153,230,0,221,167,3,220,6,177,75,142,200,
  104,182,68,249,135,246,217,197,152,110,136,225,15,60,95,15,240,250,122,39,145,53,128,16,
  248,144,136,160,59,158,20,27,253,32,147,115,152,112,219,82,121,238,16,217,193,7,92,237,
  39,218,74,160,221,211,9,199,238,136,33,95,249,185,193,101,174,219,89,241,138,112,27,205,
  186,150,145,208,119,217,175,224,11,168,190,94,253,125,20,171,116,172,188,210,159,141,125,125,
  14,122,240,77,211,137,253,250,155,212,255,33,11,199,168,126,22,108,8,95,84,106,1,67,
  152,165,47,138,175,176,38,244,124,171,193,249,89,240,121,88,202,207,54,94,82,116,20,31,
  202,250,14,251,35,233,100,134,126,70,188,172,46,106,254,237,62,49,193,215,219,172,132,75,
  95,95,195,143,53,250,69,235,90,69,103,251,87,214,26,128,121,54,237,197,112,254,134,253,
  246,197,251,229,177,239,84,159,218,83,199,224,57,43,59,165,51,86,163,71,140,125,113,199,
  210,80,247,231,217,51,99,74,155,247,186,247,21,173,112,64,192,181,222,147,133,91,187,159,
  236,99,118,38,128,209,112,67,199,65,81,19,70,207,201,234,175,238,45,214,123,105,255,100,
  169,247,58,25,192,252,179,116,24,157,47,83,186,226,60,27,191,123,86,97,183,83,200,60,
  214,255,6,123,197,11,252,246,15,50,134,252,241,228,172,198,218,29,34,127,24,36,240,3,
  144,195,30,66,53,132,172,53,187,225,247,251,127,82,17,37,214,9,130,136,106,199,169,192,
  29,22,204,253,6,125,57,56,237,198,6,203,85,208,28,139,100,197,27,182,162,111,22,178,
  114,222,148,17,109,233,21,173,41,112,139,158,72,141,128,150,168,168,112,65,68,70,180,116,
  249,168,173,173,43,47,123,70,16,14,193,217,2,62,123,7,233,215,71,121,12,69,87,21,
  22,83,73,87,25,15,253,73,177,156,37,11,166,190,140,222,157,161,101,84,92,236,102,229,
  47,106,210,146,185,39,142,190,132,171,248,163,66,34,83,151,8,217,58,221,114,3,200,187,
  182,126,155,197,160,174,91,118,189,80,51,216,175,131,240,77,2,23,49,52,73,18,225,252,
  152,147,24,141,119,32,84,51,231,63,45,239,58,39,238,72,36,99,104,252,59,82,1,45,
  208,104,230,204,211,51,87,153,56,169,123,147,193,251,56,232,246,38,227,100,219,139,224,242,
  90,235,83,180,204,252,75,193,30,150,38,224,166,139,55,169,250,205,235,244,156,138,245,226,
  11,43,251,192,43,232,111,249,227,159,184,48,226,46,214,47,162,148,158,76,134,235,11,35,
  204,1,72,24,227,104,162,227,216,40,234,214,132,179,40,56,65,77,167,10,5,149,239,249,
  226,43,213,85,139,186,131,164,192,82,50,12,12,123,126,146,5,68,203,217,100,145,250,58,
  160,109,128,69,194,160,102,191,177,1,28,158,43,50,108,225,196,31,177,106,116,196,101,212,
  136,86,205,145,207,238,134,210,254,75,170,209,176,189,243,138,82,85,184,6,138,185,107,248,
  54,159,79,108,29,181,127,27,120,56,255,224,108,76,16,13,179,57,49,10,19,159,7,117,
  44,220,178,15,74,219,158,249,246,207,126,236,43,2,50,172,162,63,179,148,206,133,152,0,
  154,231,184,223,216,102,149,199,231,171,184,77,92,117,28,166,162,112,144,194,135,221,198,47,
  20,108,220,25,120,185,133,63,189,46,53,128,208,15,157,37,126,158,99,232,111,127,162,107,
  70,46,123,172,245,63,78,209,249,117,253,232,204,134,126,53,60,248,115,89,67,195,249,192,
  82,233,224,22,234,47,255,202,177,247,35,93,175,86,168,219,100,116,75,242,24,179,5,145,
  91,234,252,70,85,72,187,50,208,22,166,253,46,190,144,21,1,125,124,0,26,120,4,26,
  48,32,40,107,14,64,137,100,241,15,68,0,9,200,2,192,144,244,9,0,137,190,97,144,
  1,185,223,83,72,111,236,79,230,180,205,18,100,200,113,149,114,120,200,110,127,75,41,101,
  10,126,1,170,1,156,1,195,229,184,192,107,249,248,29,239,170,89,33,239,184,192,225,44,
  226,239,251,190,246,3,105,7,5,223,250,227,125,180,187,229,208,161,227,185,102,127,193,236,
  135,29,126,130,219,169,201,254,36,225,135,197,87,137,83,229,228,160,223,93,171,110,103,103,
  60,246,100,215,217,29,87,56,60,65,226,236,145,169,140,204,50,14,160,136,187,133,215,166,
  96,103,167,98,233,82,215,77,136,226,33,127,41,195,128,105,67,192,10,250,109,55,120,195,
  95,184,78,157,97,170,191,225,46,96,199,219,26,250,160,183,183,169,197,41,43,114,62,68,
  43,84,124,214,120,172,222,41,91,221,90,179,19,46,74,164,72,177,10,79,74,17,220,1,
  87,33,127,137,3,240,68,186,174,207,27,134,79,25,146,93,205,79,217,170,106,44,203,178,
  140,44,203,178,44,227,179,108,218,98,106,28,166,122,66,213,157,128,6,53,194,109,40,248,
  93,2,13,232,236,237,21,177,161,191,61,53,27,141,41,161,148,32,219,57,137,197,204,212,
  108,223,56,191,133,190,50,92,191,183,98,101,7,13,169,63,77,129,65,114,176,48,68,140,
  120,15,68,8,78,125,64,252,58,185,128,33,195,213,43,212,33,160,68,224,7,27,53,94,
  22,47,102,96,50,177,71,15,34,143,77,155,222,0,236,8,197,46,69,119,12,219,57,169,
  83,25,25,230,153,108,156,63,58,54,108,19,177,95,74,119,191,120,251,129,221,177,134,180,
  110,158,82,54,223,49,236,143,133,138,243,71,199,166,137,216,214,75,233,206,110,14,119,78,
  154,237,84,70,134,153,169,217,190,113,178,85,94,178,182,133,190,50,92,191,186,5,159,117,
  217,159,234,169,62,107,230,44,96,132,202,19,75,175,249,78,230,92,104,244,226,248,198,204,
  24,165,149,42,87,134,124,18,137,3,137,101,80,137,152,111,25,57,117,38,124,224,244,89,
  223,74,134,229,217,142,34,23,10,151,49,220,8,50,154,162,166,7,25,202,44,143,75,34,
  43,5,49,41,51,57,223,25,139,135,189,245,67,135,196,131,33,147,25,185,226,225,126,81,
  70,20,146,72,164,112,204,54,120,64,58,9,211,88,4,141,165,162,148,30,87,67,65,201,
  27,132,76,30,35,29,23,135,96,105,167,196,235,82,102,50,75,229,21,48,52,44,3,181,
  98,126,44,102,198,227,229,204,153,173,28,234,8,99,73,229,189,42,249,13,8,6,17,13,
  233,61,41,253,93,230,50,134,157,3,228,233,139,38,190,0,140,158,11,131,46,45,226,87,
  190,55,21,37,175,165,91,6,61,190,137,12,161,170,209,253,146,71,136,199,192,110,26,114,
  28,60,233,189,60,232,36,113,146,183,53,205,91,29,59,142,24,152,154,153,224,217,221,26,
  154,244,7,227,98,225,108,109,116,113,156,184,140,96,216,4,180,167,14,83,191,4,189,57,
  186,112,65,3,92,221,222,84,64,31,164,159,13,81,212,12,204,13,121,88,15,9,19,60,
  84,64,147,80,125,145,70,233,22,45,115,240,222,38,160,163,87,158,118,210,193,142,26,125,
  143,158,223,196,70,191,189,147,227,176,96,182,142,172,192,119,78,250,92,205,119,51,184,64,
  0,194,29,254,137,224,158,45,37,119,118,246,47,223,242,151,93,150,215,155,213,9,40,222,
  39,191,1,111,65,194,108,90,190,81,42,158,234,197,38,16,63,9,102,10,16,197,47,88,
  11,81,85,31,88,17,151,72,252,22,118,58,32,83,5,121,234,135,219,150,177,209,164,206,
  3,232,122,41,31,67,123,184,174,59,56,24,23,183,226,214,35,18,65,91,97,121,5,151,
  37,188,132,248,203,150,156,47,8,171,185,17,118,247,66,96,136,193,240,29,173,109,230,72,
  7,145,20,69,51,52,115,7,24,46,57,9,15,99,170,176,69,89,52,49,40,209,153,150,
  56,116,98,40,250,65,252,179,197,228,213,204,27,80,32,76,153,174,131,34,199,68,212,146,
  200,59,35,248,12,63,199,108,99,28,194,226,204,166,164,8,107,30,48,73,100,166,16,202,
  238,230,208,33,222,12,170,107,87,153,37,0,30,136,16,183,146,151,8,123,247,174,240,64,
  108,5,209,41,51,192,165,125,155,101,77,45,110,58,43,167,225,207,198,206,144,85,227,185,
  4,116,94,20,54,88,157,60,129,202,145,198,67,85,53,0,87,201,203,76,129,133,247,64,
  131,4,108,191,229,157,31,232,125,127,23,205,254,245,71,43,12,106,125,204,8,33,10,21,
  88,88,60,186,22,62,97,141,65,71,203,125,252,11,114,92,154,124,183,148,194,105,64,119,
  218,92,151,135,16,22,134,3,69,97,49,175,129,8,79,94,70,134,153,249,11,88,144,85,
  157,13,72,121,115,40,116,65,131,243,24,208,204,250,247,54,255,30,0,138,203,168,207,112,
  10,92,237,66,113,116,252,36,173,116,173,15,22,168,79,191,230,1,63,167,132,42,236,65,
  230,91,94,92,42,159,103,0,201,225,122,241,169,43,35,65,66,112,104,73,99,58,240,78,
  102,169,174,182,81,168,57,63,202,149,15,125,74,102,169,23,167,10,17,98,139,172,100,37,
  113,126,229,217,137,236,131,137,15,4,81,163,240,116,171,2,31,92,229,241,241,34,82,82,
  128,175,97,45,45,165,96,88,26,137,229,129,254,175,73,147,190,47,175,172,12,245,14,30,
  161,21,202,0,232,138,196,142,202,244,174,73,209,65,139,229,229,38,32,163,108,173,160,247,
  93,14,120,255,255,217,210,95,250,255,255,191,244,207,94,122,181,186,109,71,173,78,157,186,
  93,171,215,195,164,97,210,176,229,224,172,109,210,225,14,164,182,193,5,186,111,70,157,42,
  125,42,160,116,79,10,248,128,84,192,190,62,51,119,207,236,95,143,111,58,189,203,202,158,
  99,107,59,110,42,141,139,30,181,90,173,114,113,104,209,29,88,3,173,213,151,219,26,183,
  220,129,112,213,143,187,250,121,128,213,40,224,94,245,188,227,0,251,246,214,227,123,62,63,
  191,63,61,63,190,63,119,215,253,207,90,235,234,167,105,105,79,177,172,176,166,211,233,120,
  183,157,54,149,182,77,111,251,165,82,169,153,219,82,234,104,211,232,148,26,189,238,54,90,
  244,179,232,25,154,86,214,102,212,167,94,141,101,117,25,219,101,215,179,119,92,95,17,247,
  11,78,60,190,125,50,4,8,55,163,176,170,94,12,131,51,128,252,132,194,187,38,183,30,
  9,101,93,91,102,98,123,190,226,3,22,253,195,168,209,23,173,46,30,30,37,77,130,68,
  252,112,154,5,12,84,2,168,110,111,34,0,152,200,58,112,11,205,204,64,123,46,109,112,
  113,18,82,84,233,205,156,76,46,10,223,125,203,212,23,49,10,210,212,214,164,84,134,96,
  103,194,156,35,192,235,66,106,46,135,58,126,20,186,66,130,84,190,200,161,13,4,21,198,
  136,211,60,136,112,221,145,255,2,107,28,78,155,10,103,41,68,112,182,32,241,38,186,50,
  146,100,75,153,85,149,193,32,253,136,177,136,162,68,136,178,100,17,32,34,217,57,100,202,
  33,67,137,88,158,133,186,88,189,44,0,45,92,146,51,182,92,41,107,220,212,232,24,169,
  100,58,4,62,161,25,199,28,174,135,209,168,67,130,206,117,163,231,34,138,7,106,94,194,
  235,6,83,18,160,208,48,60,6,1,36,2,193,98,175,68,68,130,73,225,68,81,80,144,
  20,36,105,12,59,106,140,116,166,215,246,145,127,223,75,108,95,249,51,87,204,244,4,150,
  39,230,47,122,222,135,112,75,250,41,254,144,95,23,253,96,139,62,253,79,107,72,227,78,
  204,223,158,94,214,175,127,150,238,173,186,143,130,19,205,204,12,8,208,62,255,249,241,43,
  2,53,225,139,250,119,196,233,174,225,115,202,163,150,154,132,135,48,24,154,238,179,36,44,
  63,21,4,129,175,44,39,179,175,87,32,114,149,55,163,9,110,102,63,66,234,143,174,166,
  62,28,39,176,167,230,3,196,225,240,124,99,117,181,45,217,88,152,129,46,114,249,39,88,
  161,221,92,55,166,184,223,160,176,235,46,47,46,62,174,176,223,120,87,226,49,180,253,231,
  199,213,17,31,12,87,193,93,83,242,185,236,185,157,134,251,219,240,8,203,20,35,208,16,
  163,27,175,71,97,58,224,249,223,118,68,156,253,51,106,205,15,113,106,110,199,226,121,236,
  12,218,252,60,140,220,180,116,238,183,111,125,113,215,77,189,107,230,125,130,225,45,156,185,
  139,119,79,140,203,176,250,89,107,92,133,114,254,187,211,247,228,212,182,45,194,252,179,109,
  157,230,129,161,189,137,225,5,186,103,103,9,162,39,57,181,202,183,150,6,20,142,251,205,
  39,77,237,253,161,194,60,122,225,124,239,32,40,214,100,126,135,171,220,87,57,34,61,41,
  27,125,136,34,255,36,136,214,58,0,227,237,145,236,180,109,116,10,253,206,129,151,1,16,
  182,136,209,227,246,180,239,75,67,62,23,50,70,179,21,180,142,90,189,233,141,192,153,58,
  193,146,245,136,39,4,141,115,167,211,0,243,123,7,246,26,92,140,224,18,62,154,163,75,
  164,37,110,148,239,101,201,86,235,76,16,63,92,50,101,28,123,19,1,222,188,41,6,251,
  70,111,191,212,208,210,46,157,187,2,136,54,110,11,72,250,32,195,162,142,139,231,213,57,
  194,31,193,179,127,147,153,231,35,223,170,199,78,74,9,22,177,152,17,46,242,68,188,251,
  236,216,183,106,85,197,34,101,24,39,133,192,181,120,242,102,0,46,215,210,19,176,229,123,
  132,173,9,20,245,145,30,184,55,204,58,102,142,2,222,6,157,43,85,7,236,190,56,244,
  166,9,242,116,105,206,103,181,153,236,178,101,224,212,179,134,216,1,236,118,206,55,171,91,
  195,197,183,100,183,7,112,173,126,125,150,54,172,188,9,142,61,234,240,70,127,109,26,179,
  112,156,66,237,63,199,145,119,59,46,31,104,121,196,164,17,153,55,134,69,224,117,208,99,
  35,249,241,24,243,92,140,88,29,142,182,159,104,22,231,79,55,86,151,118,8,42,247,255,
  39,14,38,28,119,100,93,214,51,86,145,184,101,219,23,115,94,48,203,195,179,124,123,242,
  157,28,188,229,161,84,126,34,126,215,44,245,76,156,78,30,192,91,206,100,229,36,243,167,
  55,78,206,220,234,238,65,38,169,57,63,208,105,249,105,221,163,51,107,134,174,150,196,34,
  38,190,47,159,216,245,83,189,150,48,137,3,110,78,210,55,246,198,56,97,114,106,99,227,
  29,45,226,59,206,207,218,153,216,9,245,182,230,49,166,67,14,139,97,119,99,62,227,76,
  92,252,236,208,26,3,56,119,227,177,55,2,166,17,234,110,252,184,41,55,105,73,235,184,
  233,147,153,177,18,24,164,179,76,20,58,220,65,91,117,94,104,207,179,252,124,90,182,195,
  71,186,200,253,23,200,134,19,224,238,209,190,204,22,23,67,133,5,146,41,141,135,142,126,
  168,115,217,26,141,199,18,170,169,24,216,115,38,79,175,232,26,95,193,81,156,91,129,27,
  148,149,243,128,14,3,159,236,71,247,148,57,109,16,46,83,56,50,115,6,196,97,128,55,
  253,33,235,207,159,225,136,110,90,102,107,118,214,53,209,179,245,17,244,6,213,85,7,55,
  207,211,56,77,46,192,29,63,124,202,171,153,192,236,31,107,173,166,109,199,48,139,243,239,
  113,31,42,88,215,211,89,82,55,93,27,87,110,58,123,217,13,24,156,82,52,177,155,159,
  240,239,145,180,106,162,166,164,143,0,141,149,235,73,91,231,106,40,65,48,198,35,250,120,
  64,220,69,167,23,173,211,184,60,7,98,187,243,61,206,17,81,157,121,16,91,138,2,108,
  135,214,3,41,29,14,205,98,121,117,55,192,38,241,96,151,216,6,6,224,232,248,173,39,
  65,239,33,246,234,131,189,7,202,252,72,175,161,38,102,243,92,221,59,206,247,216,171,219,
  68,216,190,162,187,240,152,162,173,49,226,193,25,57,5,75,211,92,158,106,146,131,131,156,
  221,140,180,208,118,195,26,97,246,148,151,253,210,183,207,56,236,107,75,192,192,153,28,43,
  202,230,183,107,38,56,152,183,172,166,61,12,200,85,52,234,56,198,138,233,247,234,93,140,
  51,177,122,0,84,25,198,112,215,192,152,91,219,150,179,100,170,173,31,117,182,185,7,172,
  151,247,157,109,175,15,201,245,26,36,167,193,119,135,251,11,59,203,88,203,196,200,104,125,
  151,142,223,8,31,188,2,106,225,201,23,126,170,239,245,171,183,45,236,67,87,222,191,112,
  134,30,77,132,143,37,173,161,143,31,232,192,206,19,28,216,111,44,4,29,146,180,76,121,
  51,161,254,102,244,102,86,167,195,202,196,8,37,193,131,163,119,59,54,114,172,249,142,106,
  219,211,156,229,167,62,233,112,222,111,1,159,169,134,83,214,89,227,102,132,90,149,249,231,
  159,33,113,189,10,191,227,17,64,142,96,56,198,196,49,80,13,228,45,249,161,217,33,125,
  170,233,198,60,103,241,228,114,208,162,121,106,21,109,237,178,182,94,219,151,206,106,48,7,
  12,50,7,123,70,102,107,197,14,70,34,118,130,54,247,243,209,43,243,90,105,252,189,164,
  134,102,123,26,202,109,103,161,247,252,205,220,244,183,21,14,25,184,26,35,188,209,48,121,
  42,244,107,92,26,180,26,37,131,129,241,156,65,19,156,173,217,207,89,121,32,204,105,216,
  166,177,30,143,8,146,113,127,182,223,96,183,174,250,229,173,38,62,81,135,108,199,145,145,
  175,92,196,134,150,146,195,59,139,17,157,142,50,54,202,208,243,106,98,51,91,166,239,141,
  136,33,219,244,201,118,42,228,99,86,185,40,57,35,112,235,249,88,143,88,112,224,134,170,
  202,32,51,37,180,125,3,226,39,249,126,199,65,71,21,102,105,227,203,193,186,56,161,230,
  143,113,13,230,104,182,153,250,116,189,63,144,141,231,163,53,240,52,111,98,146,201,106,210,
  154,60,5,19,197,113,190,242,116,61,76,154,13,38,56,180,152,60,218,75,16,116,223,193,
  63,167,152,216,235,246,227,163,60,232,22,90,152,145,126,252,150,201,150,116,173,184,29,103,
  223,190,66,189,208,114,180,46,154,206,128,246,33,106,189,219,205,67,200,16,249,76,211,199,
  62,85,7,245,147,1,171,108,33,180,184,192,106,171,182,31,67,14,24,68,120,62,166,185,
  103,250,233,49,97,115,251,92,39,170,118,94,208,86,101,89,33,233,218,120,62,183,209,35,
  30,147,60,20,98,66,231,187,65,239,53,250,166,165,49,42,185,38,31,73,176,25,106,90,
  197,0,219,73,118,24,25,84,50,141,53,91,195,72,212,96,74,59,165,205,125,179,249,106,
  126,110,66,119,52,140,142,185,77,4,237,103,96,137,10,213,163,58,188,224,135,234,20,95,
  143,29,41,49,190,117,214,168,31,18,142,176,254,81,231,35,33,141,152,252,237,9,42,19,
  136,186,84,141,241,51,58,151,0,31,65,59,188,11,1,161,76,133,176,15,215,16,212,231,
  253,177,55,131,140,36,52,105,70,69,130,63,22,217,52,216,165,249,204,201,137,89,35,196,
  40,161,193,121,19,136,49,13,129,219,130,157,229,65,44,52,210,216,62,163,198,70,156,108,
  243,152,35,152,61,202,172,12,238,189,112,32,2,189,31,0,145,3,37,46,77,40,179,75,
  235,19,97,139,62,211,91,113,27,106,39,3,33,126,105,19,52,143,163,7,253,29,153,55,
  113,126,192,164,147,106,90,244,40,154,78,247,13,232,38,167,213,226,51,101,0,25,140,141,
  36,182,192,0,23,114,30,249,151,14,236,89,139,122,97,179,70,86,19,209,185,54,41,135,
  69,16,17,85,193,218,163,84,44,70,19,178,86,83,111,208,11,57,25,141,163,192,109,14,
  212,116,40,207,183,19,104,36,248,78,210,31,147,105,103,58,6,196,24,198,122,80,146,223,
  164,60,212,92,2,75,160,15,226,236,152,203,21,223,104,93,135,215,38,3,103,255,212,62,
  65,217,100,99,154,83,51,84,74,111,194,177,50,176,178,144,209,117,207,229,77,97,217,234,
  189,113,118,79,51,80,204,238,167,166,51,170,9,53,46,87,219,151,113,239,244,44,221,19,
  24,156,6,158,233,99,27,215,180,141,239,76,132,169,151,75,235,100,58,5,130,252,146,26,
  81,214,10,25,249,227,141,232,203,85,38,114,125,75,207,206,216,121,9,179,244,56,159,189,
  24,75,215,54,99,108,248,160,212,194,35,202,96,43,231,214,170,126,85,56,97,179,148,77,
  151,165,150,239,254,239,206,24,193,235,169,188,19,218,185,190,163,4,186,168,25,60,10,204,
  48,42,70,17,90,209,196,197,201,247,62,157,80,63,115,251,73,175,231,215,195,249,217,97,
  173,111,75,141,188,153,51,94,58,98,15,159,205,63,39,216,169,250,70,143,204,219,254,27,
  182,60,44,123,228,77,123,248,97,199,57,239,76,14,147,225,40,95,10,29,208,230,167,156,
  115,220,69,238,175,223,183,119,45,225,24,86,114,154,89,74,52,17,55,173,83,132,102,13,
  182,202,224,151,71,164,169,98,5,79,161,44,120,245,177,110,237,110,147,124,173,128,82,23,
  35,33,6,179,84,128,196,113,96,183,41,175,115,128,181,147,166,119,121,174,49,202,67,196,
  16,62,254,20,24,124,178,244,143,236,68,222,71,56,72,158,52,238,97,30,31,217,47,229,
  160,100,152,29,68,154,116,158,169,112,47,116,118,143,132,196,9,216,121,188,247,22,223,130,
  24,116,145,123,220,45,194,75,147,179,182,121,154,142,185,5,139,45,157,
};
static const uint32_t ts_small_parse_table_map[8] = {4, 5144, 19880, 21355, 60224, 22384, 5144, 0};
static const uint16_t ts_parse_table[SYMBOL_COUNT] = {
0,91,90,66,37,38,64,52,53,29,4,29,75,48,47,47,47,47,76,9,83,39,77,77,77,78,79,80,81,84,82,74,
73,85,86,87,88,3,49,72,95,94,67,44,65,43,45,45,45,45,45,45,45,45,28,28,28,28,28,28,34,34,26,26,
26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,26,
26,27,63,35,35,92,93,46,36,89,40,59,62,61,96,1,18,18,21,22,15,50,51,55,5,18,18,18,20,18,19,18,
18,18,18,18,18,19,18,56,24,23,58,17,58,58,58,58,2,70,70,70,70,71,71,33,71,54,13,69,69,30,69,12,
11,42,60,6,57,10,41,24,7,32,8,68,14,25,16,31,
};






#ifdef __cplusplus
extern "C" {
#endif
#ifdef _WIN32
#define extern __declspec(dllexport)
#endif

extern const TSLanguage *tree_sitter_make(void) {
  static const TSLanguage language = {
    .version = LANGUAGE_VERSION,
    .symbol_count = SYMBOL_COUNT,
    .alias_count = ALIAS_COUNT,
    .token_count = TOKEN_COUNT,
    .external_token_count = EXTERNAL_TOKEN_COUNT,
    .state_count = STATE_COUNT,
    .large_state_count = LARGE_STATE_COUNT,
    .production_id_count = PRODUCTION_ID_COUNT,
    .field_count = FIELD_COUNT,
    .max_alias_sequence_length = MAX_ALIAS_SEQUENCE_LENGTH,
    .parse_table = ts_parse_table,
    .small_parse_table = (const uint16_t *)ts_packed_z,
    .small_parse_table_map = ts_small_parse_table_map,
    .parse_actions = NULL,
    .symbol_names = ts_symbol_names,
    .field_names = ts_field_names,
    .field_map_slices = ts_field_map_slices,
    .field_map_entries = ts_field_map_entries,
    .symbol_metadata = ts_symbol_metadata,
    .public_symbol_map = ts_symbol_map,
    .alias_map = ts_non_terminal_alias_map,
    .alias_sequences = &ts_alias_sequences[0][0],
    .lex_modes = NULL,
    .lex_fn = ts_lex,
    .keyword_lex_fn = ts_lex_keywords,
    .keyword_capture_token = sym_word,
  };
  return &language;
}
#ifdef __cplusplus
}
#endif
