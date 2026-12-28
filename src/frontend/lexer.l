%option c++
%option noyywrap
%option yyclass="Lexer"

%{
#include "parser.tab.hh"
#include <string>
#undef yyFlexLexer
#include "lexer.hpp"

namespace driver { class Driver; }

#undef YY_DECL
#define YY_DECL yy::parser::symbol_type lexer::Lexer::next_symbol(class driver::Driver& driver)

// yyleng - token len
#define YY_USER_ACTION this->Step(); this->ColumnShift(yyleng);
%}

%option yylineno
%option noyywrap

%%

";" return yy::parser::make_SEMICOLON(this->GetLocation());
"==" return yy::parser::make_EQ(this->GetLocation());
"<" return yy::parser::make_LT(this->GetLocation());
"<=" return yy::parser::make_LTE(this->GetLocation());
">" return yy::parser::make_GT(this->GetLocation());
">=" return yy::parser::make_GTE(this->GetLocation());
"=" return yy::parser::make_ASSIGNMENT(this->GetLocation());
"input()" return yy::parser::make_INPUT(this->GetLocation());
"print" return yy::parser::make_PRINT(this->GetLocation());
"+" return yy::parser::make_PLUS(this->GetLocation());
"-" return yy::parser::make_MINUS(this->GetLocation());
"*" return yy::parser::make_MUL(this->GetLocation());
"/" return yy::parser::make_DIV(this->GetLocation());
"if" return yy::parser::make_IF(this->GetLocation());
"while" return yy::parser::make_WHILE(this->GetLocation());
"(" return yy::parser::make_OPEN_R_BRACKET(this->GetLocation());
")" return yy::parser::make_CLOSE_R_BRACKET(this->GetLocation());
"{" return yy::parser::make_OPEN_C_BRACKET(this->GetLocation());
"}" return yy::parser::make_CLOSE_C_BRACKET(this->GetLocation());
"int" return yy::parser::make_INT(this->GetLocation());
"float" return yy::parser::make_FLOAT(this->GetLocation());
<<EOF>> return yy::parser::make_YYEOF(this->GetLocation());

[0-9]+ return yy::parser::make_INT_NUM(std::stoi(yytext), this->GetLocation());
[0-9]+\.[0-9]+ return yy::parser::make_FLOAT_NUM(std::stof(yytext), this->GetLocation());
[A-Za-z_][A-Za-z0-9_]* return yy::parser::make_VAR(std::string(yytext), this->GetLocation());

[ \t\r]+ {
  /* skip */
}
\n+ {
  /* skip */
  this->Step(); this->LineShift(yyleng);
}

. {
  return yy::parser::make_YYerror(this->GetLocation());
}


