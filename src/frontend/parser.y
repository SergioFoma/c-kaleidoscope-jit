%language "c++"

%define api.value.type variant    // include c++ type
%define api.value.automove        // automatic wrapper std::move()
%define api.token.constructor
%define parse.error verbose       // detailed report

%locations

%code requires {
  #include <iostream>
  #include <string>
  #include "ast.hpp"

  namespace driver { class Driver; }
}

%code provides {
  namespace yy {
    parser::symbol_type yylex(driver::Driver& driver);
  }
}

%code {
  #include "driver.hpp"

  yy::parser::symbol_type yy::yylex(driver::Driver& driver) {
    return driver.next_symbol();
  }
}

%parse-param { class driver::Driver& driver }
%parse-param { std::unique_ptr<ast::AstNode>& root } // add field in parser constructor
%lex-param { driver::Driver& driver } // add parameter in yylex()

%token SEMICOLON ";"
%token EQ "=="
%token LT "<"
%token LTE "<="
%token GT ">"
%token GTE ">="
%token ASSIGNMENT "="
%token <int> INT_NUM
%token <float> FLOAT_NUM
%token <std::string> VAR
%token INPUT "input()"
%token PRINT "print"
%token PLUS "+"
%token MINUS "-"
%token MUL "*"
%token DIV "/"
%token IF "if"
%token WHILE "while"
%token OPEN_R_BRACKET "("
%token CLOSE_R_BRACKET ")"
%token OPEN_C_BRACKET "{"
%token CLOSE_C_BRACKET "}"
%token INT "int"
%token FLOAT "float"

%nterm <std::unique_ptr<ast::StmtList>> stmt_list
%nterm <std::unique_ptr<ast::BlockNode>> block
%nterm <std::unique_ptr<ast::ExprNode>> expr
%nterm <std::unique_ptr<ast::StmtNode>> stmt
%nterm <std::unique_ptr<ast::ArithNode>> arith
%nterm <std::unique_ptr<ast::TermNode>> term
%nterm <std::unique_ptr<ast::UnaryNode>> unary
%nterm <std::unique_ptr<ast::AtomNode>> atom
%nterm <std::unique_ptr<ast::VarNode>> var

%%

program:
  stmt_list { root = std::make_unique<ast::ProgramNode>($1); }

stmt_list:
  %empty { $$ = std::make_unique<ast::StmtList>(); }
  | stmt_list stmt {
    $$ = $1;
    $$->AddStmt($2);
  }
  
block:
  "{" stmt_list "}" { $$ = std::make_unique<ast::BlockNode>($2); }

expr:
  arith "==" arith { $$ = std::make_unique<ast::EqNode>($1, $3); }
  | arith "<" arith { $$ = std::make_unique<ast::LtNode>($1, $3); }
  | arith "<=" arith { $$ = std::make_unique<ast::LteNode>($1, $3); }
  | arith ">" arith { $$ = std::make_unique<ast::GtNode>($1, $3); }
  | arith ">=" arith { $$ = std::make_unique<ast::GteNode>($1, $3); }
  | arith { $$ = $1; }

stmt:
  "if" "(" expr ")" block { $$ = std::make_unique<ast::IfNode>($3, $5); }
  | "while" "(" expr ")" block { $$ = std::make_unique<ast::WhileNode>($3, $5); }
  | "print" "(" expr ")" ";" { $$ = std::make_unique<ast::PrintNode>($3); }
  | var "=" expr ";" { $$ = std::make_unique<ast::AssignmentNode>($1, $3); }
  | block { $$ = $1; }
  | "int" var ";" { $$ = std::make_unique<ast::VarDeclNode>(types::VarType::kInt,
                                                            $2,
                                                            ast::DeclType::kDecl); }
  | "int" var "=" expr ";" { $$ = std::make_unique<ast::VarDeclNode>(types::VarType::kInt,
                                                                     $2,
                                                                     ast::DeclType::kDef,
                                                                     $4); }
  | "float" var ";" { $$ = std::make_unique<ast::VarDeclNode>(types::VarType::kFloat,
                                                               $2,
                                                               ast::DeclType::kDecl); }
  | "float" var "=" expr ";" { $$ = std::make_unique<ast::VarDeclNode>(types::VarType::kFloat,
                                                                       $2,
                                                                       ast::DeclType::kDef,
                                                                       $4); }

arith:
  arith "+" term { $$ = std::make_unique<ast::AddNode>($1, $3); }
  | arith "-" term { $$ = std::make_unique<ast::SubNode>($1, $3); }
  | term { $$ = $1; }

term:
  term "*" unary { $$ = std::make_unique<ast::MulNode>($1, $3); }
  | term "/" unary { $$ = std::make_unique<ast::DivNode>($1, $3); }
  | unary { $$ = $1; }

unary:
  "-" atom { $$ = std::make_unique<ast::MinusNode>($2); }
  | "+" atom { $$ = std::make_unique<ast::PlusNode>($2); }
  | atom { $$ = $1; }

atom:
 "(" expr ")" { $$ = std::make_unique<ast::PrExprNode>($2); }
  | INT_NUM { $$ = std::make_unique<ast::IntNumNode>($1); }
  | FLOAT_NUM { $$ = std::make_unique<ast::FloatNumNode>($1); }
  | INPUT { $$ = std::make_unique<ast::InputNode>(); }
  | var { $$ = $1; }

var:
  VAR { $$ = std::make_unique<ast::VarNode>($1); }

%%

void yy::parser::error(const location_type& loc, const std::string& msg) {
  driver.LogError(loc, msg);
}




