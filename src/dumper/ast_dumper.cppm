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

  void Visit(const ast::ProgramNode& node) const override {
    
    for (auto node: node.GetStatements()) {
      node->Accept(*this);
    }
  }
  
  void Visit(const ast::BlockNode& node) const override {

    std::cout << "BlockNode:\n";
    
    for (auto node: node.GetStatements()) {
      std::cout << "\t\t";
      node->Accept(*this);
      std::cout << '\n';
    }
  }

  void Visit(const ast::EqNode& node) const override {
    std::cout << "EqNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::LtNode& node) const override {
    std::cout << "LtNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::LteNode& node) const override {
    std::cout << "LteNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::GtNode& node) const override {
    std::cout << "GtNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::GteNode& node) const override {
    std::cout << "GteNode:\n\tleft: ";
    node.GetLeft().Accept(*this);
    std::cout << "\n\tright: ";
    node.GetRight().Accept(*this);
  }

  void Visit(const ast::MinusNode& node) const override {
    std::cout << "-";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::PlusNode& node) const override {
    std::cout << "+";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::PrExprNode& node) const override {
    std::cout << "(",
    node.GetExpr().Accept(*this);
    std::cout << ")";
  }

  void Visit(const ast::IntNumNode& node) const override {
    std::cout << node.GetVal();
  }

  void Visit(const ast::FloatNumNode& node) const override {
    std::cout << node.GetVal();
  }

  void Visit(const ast::VarNode& node) const override {
    std::cout << node.GetVar();
  }

  void Visit(const ast::InputNode& node) const override {
    std::cout << "input();\n";
  }

  void Visit(const ast::AddNode& node) const override {
    node.GetArith().Accept(*this);
    std::cout << " + ";
    node.GetTerm().Accept(*this);
  }

  void Visit(const ast::SubNode& node) const override {
    node.GetArith().Accept(*this);
    std::cout << " - ";
    node.GetTerm().Accept(*this);
  }

  void Visit(const ast::MulNode& node) const override {
    node.GetTerm().Accept(*this);
    std::cout << " * ";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::DivNode& node) const override {
    node.GetTerm().Accept(*this);
    std::cout << " / ";
    node.GetUnary().Accept(*this);
  }

  void Visit(const ast::IfNode& node) const override {
    std::cout << "if (";
    node.GetExpr().Accept(*this);
    std::cout << ") {\n";
    node.GetBlock().Accept(*this);
    std::cout << "}\n";
  }

  void Visit(const ast::WhileNode& node) const override {
    std::cout << "while (";
    node.GetExpr().Accept(*this);
    std::cout << ") {\n";
    node.GetBlock().Accept(*this);
    std::cout << "}\n";
  }

  void Visit(const ast::PrintNode& node) const override {
    std::cout << "print(";
    node.GetExpr().Accept(*this);
    std::cout << ");\n";
  }

  void Visit(const ast::AssignmentNode& node) const override {
    node.GetVar().Accept(*this);
    std::cout << " = ";
    node.GetExpr().Accept(*this);
  }

  void Visit(const ast::VarDeclNode& node) const override {
    std::string_view node_type= node.GetDeclType();

    std::cout << "\n\ttype = " << node_type << "\n\t" << node.GetVarType() << " ";
    node.GetVar().Accept(*this);
    if (node_type == "Def") {
      std::cout << " = ";
      node.GetExpr().Accept(*this);
    }
    std::cout << ";\n";
  }

 public:
  AstDumper() = default;

 private:
  VarValue value_;
};
} // namespace visitor
