#pragma once

#include <iostream>
#include "parser.tab.hh"

#include "lexer.hpp"
#include "ast.hpp"

namespace driver {

class Driver {
 public:
  Driver(std::istream& istream = std::cin, std::ostream& ostream = std::cout)
    : lexer_{*this, istream, ostream}, ostream_(ostream) {}

  int Parse() {
    yy::parser parser(*this, root_);

    return parser.parse();
  }

  yy::parser::symbol_type next_symbol() {
    return lexer_.next_symbol(*this);
  }

  std::unique_ptr<ast::AstNode> TakeAst() {
    return std::move(root_);
  }

  void LogError(const yy::parser::location_type& loc, const std::string& msg) {
    ostream_ << msg << '\n' << loc << "\n\n";
  }

 private:
  lexer::Lexer lexer_;
  std::ostream& ostream_;
  std::unique_ptr<ast::AstNode> root_;
};
} // namespace driver
