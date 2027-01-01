module;

#include <variant>
#include <iostream>
#include <string_view>

#include "ast.hpp"
#include "visitor.hpp"

export module ast_dumper;

namespace visitor {

using VarValue = std::variant<int, float>;

export class AstDumper: public Visitor {

  void Visit(const ast::ProgramNode& node) override {
    
    for (auto node: node.GetStatements()) {
      node->Accept(*this);
    }
  }
  
  void Visit(const ast::BlockNode& node) override {

    std::cout << "BlockNode:\n";
    
    for (auto node: node.GetStatements()) {
      std::cout << "\t\t";
      node->Accept(*this);
      std::cout << '\n';
    }
  }

  void Visit(const ast::EqNode& node) override {
    std::cout << "EqNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::LtNode& node) override {
    std::cout << "LtNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::LteNode& node) override {
    std::cout << "LteNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::GtNode& node) override {
    std::cout << "GtNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::GteNode& node) override {
    std::cout << "GteNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::MinusNode& node) override {
    std::cout << "-";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::PlusNode& node) override {
    std::cout << "+";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::PrExprNode& node) override {
    std::cout << "(",
    node.GetExpr().Accept(*this);
    std::cout << ")";
  }

  void Visit(const ast::IntNumNode& node) override {
    std::cout << node.GetVal();
  }

  void Visit(const ast::FloatNumNode& node) override {
    std::cout << node.GetVal();
  }

  void Visit(const ast::VarNode& node) override {
    std::cout << node.GetVar();
  }

  void Visit(const ast::InputNode& node) override {
    std::cout << "input()";
  }

  void Visit(const ast::AddNode& node) override {
    node.GetArith().Accept(*this);
    std::cout << " + ";
    node.GetTerm().Accept(*this);
  }

  void Visit(const ast::SubNode& node) override {
    node.GetArith().Accept(*this);
    std::cout << " - ";
    node.GetTerm().Accept(*this);
  }

  void Visit(const ast::MulNode& node) override {
    node.GetTerm().Accept(*this);
    std::cout << " * ";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::DivNode& node) override {
    node.GetTerm().Accept(*this);
    std::cout << " / ";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::IfNode& node) override {
    std::cout << "if (";
    node.GetExpr().Accept(*this);
    std::cout << ") {\n";
    node.GetBlock().Accept(*this);
    std::cout << "}\n";
  }

  void Visit(const ast::WhileNode& node) override {
    std::cout << "while (";
    node.GetExpr().Accept(*this);
    std::cout << ") {\n";
    node.GetBlock().Accept(*this);
    std::cout << "}\n";
  }

  void Visit(const ast::PrintNode& node) override {
    std::cout << "print(";
    node.GetExpr().Accept(*this);
    std::cout << ");\n";
  }

  void Visit(const ast::AssignmentNode& node) override {
    node.GetVar().Accept(*this);
    std::cout << " = ";
    node.GetExpr().Accept(*this);
  }

  void Visit(const ast::VarDeclNode& node) override {
    std::string_view node_type= node.GetDeclType();

    std::cout << "\n\ttype = " << node_type << "\n\t" << node.GetStrVarType() << " ";
    node.GetVar().Accept(*this);
    if (node_type == "Def") {
      std::cout << " = ";
      node.GetExpr()->Accept(*this);
    }
    std::cout << ";\n";
  }

 public:
  AstDumper() = default;

 private:
  VarValue value_;
};
} // namespace visitor
