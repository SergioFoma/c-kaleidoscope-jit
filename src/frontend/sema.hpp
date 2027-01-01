#pragma once

#include "visitor.hpp"
#include "types.hpp"

import symtab;
import exceptions;

namespace visitor {

class Sema: public Visitor {
 public:
   Sema() = default;
   
  void Visit(const ast::ProgramNode& node) override {
    for (auto stmt_ptr: node.GetStatements()) {
      stmt_ptr->Accept(*this);
    }
  }
  
  void Visit(const ast::BlockNode& node) override {
    environment_.CreateScope();

    for (auto stmt_ptr: node.GetStatements()) {
      stmt_ptr->Accept(*this);
    }

    environment_.LeaveScope();
  }
 
  void Visit(const ast::EqNode& node) override {
    const ast::ArithNode& left = node.GetLeft();
    const ast::ArithNode& right = node.GetRight();

    left.Accept(*this);
    right.Accept(*this);
  }
 
  void Visit(const ast::LtNode& node) override {
    const ast::ArithNode& left = node.GetLeft();
    const ast::ArithNode& right = node.GetRight();

    left.Accept(*this);
    right.Accept(*this);
  }
 
  void Visit(const ast::LteNode& node) override {
    const ast::ArithNode& left = node.GetLeft();
    const ast::ArithNode& right = node.GetRight();

    left.Accept(*this);
    right.Accept(*this);
  }
 
  void Visit(const ast::GtNode& node) override {
    const ast::ArithNode& left = node.GetLeft();
    const ast::ArithNode& right = node.GetRight();

    left.Accept(*this);
    right.Accept(*this);
  }
 
  void Visit(const ast::GteNode& node) override {
    const ast::ArithNode& left = node.GetLeft();
    const ast::ArithNode& right = node.GetRight();

    left.Accept(*this);
    right.Accept(*this);
  }
 
  void Visit(const ast::MinusNode& node) override {
    const ast::UnaryNode& un_node = node.GetUnary();

    un_node.Accept(*this);
  }
 
  void Visit(const ast::PlusNode& node) override {
    const ast::UnaryNode& un_node = node.GetUnary();

    un_node.Accept(*this);
  }
 
  void Visit(const ast::PrExprNode& node) override {
    const ast::ExprNode& expr = node.GetExpr();

    expr.Accept(*this);
  }
 
  void Visit(const ast::IntNumNode& node) override {}
 
  void Visit(const ast::FloatNumNode& node) override {}
 
  void Visit(const ast::VarNode& node) override {
    const std::string& var_name = node.GetVar();
    
    if (!environment_.FullFind(var_name)) {
      std::string log = "Undeclared Variable " + var_name;
      throw exception::SemaError{log.data()};
    }
  }
 
  void Visit(const ast::InputNode& node) override {}
 
  void Visit(const ast::AddNode& node) override {
    const ast::ArithNode& arith = node.GetArith();
    const ast::TermNode& term = node.GetTerm();

    arith.Accept(*this);
    term.Accept(*this);
  }
 
  void Visit(const ast::SubNode& node) override {
    const ast::ArithNode& arith = node.GetArith();
    const ast::TermNode& term = node.GetTerm();

    arith.Accept(*this);
    term.Accept(*this);
  }
 
  void Visit(const ast::MulNode& node) override {
   const ast::TermNode& term = node.GetTerm();
   const ast::UnaryNode& un_node = node.GetUnary();

   term.Accept(*this);
   un_node.Accept(*this);
  }
 
  void Visit(const ast::DivNode& node) override {
    const ast::TermNode& term = node.GetTerm();
    const ast::UnaryNode& un_node = node.GetUnary();
 
    term.Accept(*this);
    un_node.Accept(*this);
  }
 
  void Visit(const ast::IfNode& node) override {
    const ast::ExprNode& expr = node.GetExpr();
    const ast::BlockNode& block = node.GetBlock();

    expr.Accept(*this);
    block.Accept(*this);
  }
 
  void Visit(const ast::WhileNode& node) override {
    const ast::ExprNode& expr = node.GetExpr();
    const ast::BlockNode& block = node.GetBlock();

    expr.Accept(*this);
    block.Accept(*this);
  }
 
  void Visit(const ast::PrintNode& node) override {
    const ast::ExprNode& expr = node.GetExpr();

    expr.Accept(*this);
  }
 
  void Visit(const ast::AssignmentNode& node) override {
    const ast::ExprNode& expr = node.GetExpr();
    const ast::VarNode& var = node.GetVar();

    expr.Accept(*this);
    var.Accept(*this);
  }
 
  void Visit(const ast::VarDeclNode& node) override {
    const ast::ExprNode* expr_ptr = node.GetExpr();

    if (expr_ptr) {
      expr_ptr->Accept(*this);
    }
    
    const ast::VarNode& var = node.GetVar();
    const std::string& var_name = var.GetVar();
    std::string log = "Redefinition of variable " + var_name;

    if (environment_.LocalFind(var_name)) {
      throw exception::SemaError{log.data()};
    }

    symtab::VarData var_data{var_name, node.GetVarType()};
    environment_.Set(var_data);

    var.Accept(*this);
  }
  
 private:
  symtab::Environment environment_;
};
} // namespace sema