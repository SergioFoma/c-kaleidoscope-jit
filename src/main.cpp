#include <CLI/CLI.hpp>
#include <iostream>
#include <fstream>

#include "ast.hpp"
#include "driver.hpp"

import ast_dumper;
import file_management;
import exceptions;

int main(int argc, char** argv) try {
  std::string input_path;

  CLI::App app("c-kaleidoscope");
  argv = app.ensure_utf8(argv);
  app.add_option("-f,--input_file,input_file", input_path, "The input code file")
                ->required();
  CLI11_PARSE(app, argc, argv);
  
  std::ifstream stream = file_manager::OpenStream(input_path);

  driver::Driver driver{stream};
  int error_code = driver.ExecuteAnalysis();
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
