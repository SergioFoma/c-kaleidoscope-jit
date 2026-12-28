#pragma once

#include <FlexLexer.h>
#include <iostream>

#include "parser.tab.hh"

namespace driver { class Driver; }

namespace lexer {

class Lexer: public yyFlexLexer {
 public:
  explicit Lexer(driver::Driver& driver,
                 std::istream& istream = std::cin, std::ostream& ostream = std::cout)
    : yyFlexLexer{&istream, &ostream}, driver_(driver) {}

  yy::parser::symbol_type next_symbol(class driver::Driver& driver);

  void Step() {
    location_.step();
  }

  void ColumnShift(int count) {
    location_.columns(count);
  }

  void LineShift(int count) {
    location_.lines(count);
  }

  const yy::location& GetLocation() const & {
    return location_;
  }

 private:
  class driver::Driver& driver_;
  yy::location location_;
};
} // namespace lexer
