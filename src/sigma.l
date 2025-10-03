%{
#include "../build/sigma.tab.h"
#include "../include/sigma.h"
%}

%option noyywrap
%option yylineno

%x COMMENT

%%

[ \t]+                { /* skip whitespace */ }
\n                    { /* skip newlines, yylineno tracks automatically */ }
"~*"                  { BEGIN(COMMENT); /* start multiline comment */ }
<COMMENT>"*~"         { BEGIN(INITIAL); /* end multiline comment */ }
<COMMENT>[^*\n]+      { /* skip non-star characters in comments */ }
<COMMENT>"*"          { /* skip lone stars */ }
<COMMENT>\n           { yylineno++; /* track line numbers in comments */ }
"~"[^\n]*             { /* skip single-line comments */ }

"alpha"               { return ALPHA; }
"rizz"                { return RIZZ; }
"noCap"               { return NOCAP; }
"cap"                 { return CAP; }
"sus"                 { return SUS; }
"bussin"              { return BUSSIN; }
"return"              { return RETURN; }
"else"                { return ELSE; }
"vibes"               { return VIBES; }
"squad"               { return SQUAD; }
"dizz"                { return THIS; }

"tralalero"           { return TRALALERO; }
"bombardiro"          { return BOMBARDIRO; }
"lirili"              { return LIRILI; }
"patapim"             { return PATAPIM; }

[a-zA-Z_][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return IDENTIFIER; }
[0-9]+                { yylval.num = atoi(yytext); return NUMBER; }

"=="                  { return EQ; }
"!="                  { return NE; }
">="                  { return GE; }
"<="                  { return LE; }
">"                   { return GT; }
"<"                   { return LT; }

"="                   { return '='; }
"+"                   { return '+'; }
"-"                   { return '-'; }
"*"                   { return '*'; }
"/"                   { return '/'; }
"("                   { return '('; }
")"                   { return ')'; }
"{"                   { return '{'; }
"}"                   { return '}'; }
"["                   { return '['; }
"]"                   { return ']'; }
";"                   { return ';'; }
","                   { return ','; }
"."                   { return '.'; }

.                     { fprintf(stderr, "Error: Unknown character '%s' at line %d\n", yytext, yylineno); }

%%
