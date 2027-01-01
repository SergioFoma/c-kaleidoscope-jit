#pragma once

#include <variant>

#include "ast_decl.hpp"

namespace visitor {

class Visitor {
 public:

  virtual void Visit(const ast::ProgramNode& node) = 0;
   
  virtual void Visit(const ast::BlockNode& node) = 0;

  virtual void Visit(const ast::EqNode& node) = 0;

  virtual void Visit(const ast::LtNode& node) = 0;

  virtual void Visit(const ast::LteNode& node) = 0;

  virtual void Visit(const ast::GtNode& node) = 0;

  virtual void Visit(const ast::GteNode& node) = 0;

  virtual void Visit(const ast::MinusNode& node) = 0;

  virtual void Visit(const ast::PlusNode& node) = 0;

  virtual void Visit(const ast::PrExprNode& node) = 0;

  virtual void Visit(const ast::IntNumNode& node) = 0;

  virtual void Visit(const ast::FloatNumNode& node) = 0;

  virtual void Visit(const ast::VarNode& node) = 0;

  virtual void Visit(const ast::InputNode& node) = 0;

  virtual void Visit(const ast::AddNode& node) = 0;

  virtual void Visit(const ast::SubNode& node) = 0;

  virtual void Visit(const ast::MulNode& node) = 0;

  virtual void Visit(const ast::DivNode& node) = 0;

  virtual void Visit(const ast::IfNode& node) = 0;

  virtual void Visit(const ast::WhileNode& node) = 0;

  virtual void Visit(const ast::PrintNode& node) = 0;

  virtual void Visit(const ast::AssignmentNode& node) = 0;

  virtual void Visit(const ast::VarDeclNode& node) = 0;

  virtual ~Visitor() = default;

 protected:
  Visitor() = default;
};
} // namespace visitor
