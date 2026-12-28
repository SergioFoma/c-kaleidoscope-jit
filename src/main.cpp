#include <iostream>
#include <fstream>

#include "ast.hpp"
#include "driver.hpp"

import ast_dumper;
import file_management;
import exceptions;

int main(int arc, char** argv) try {

  std::ifstream stream = file_manager::OpenStream(argv[1]);

  driver::Driver driver{stream};

  int error_code = driver.Parse();
  if (error_code) {
    std::cout << "driver has error!\n";
    return error_code;
  }

  std::unique_ptr<ast::AstNode> root = driver.TakeAst();

  visitor::AstDumper ast_dumper;

  root->Accept(ast_dumper);

  return 0;
} catch (const exception::KaleidoscopeError& e) {
  std::cerr << "Error: " << e.what() << '\n';
  return 1;
} catch (const std::ios_base::failure& e) {
  std::cerr << "Error: " << e.what() << '\n';
  std::cin.clear();
  return 1;
}
