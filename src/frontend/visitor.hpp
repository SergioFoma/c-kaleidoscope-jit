#pragma once

#include <variant>

#include "ast_decl.hpp"

namespace visitor {

class Visitor {
 public:

  virtual void Visit(const ast::ProgramNode& node) const = 0;
   
  virtual void Visit(const ast::BlockNode& node) const = 0;

  virtual void Visit(const ast::EqNode& node) const = 0;

  virtual void Visit(const ast::LtNode& node) const = 0;

  virtual void Visit(const ast::LteNode& node) const = 0;

  virtual void Visit(const ast::GtNode& node) const = 0;

  virtual void Visit(const ast::GteNode& node) const = 0;

  virtual void Visit(const ast::MinusNode& node) const = 0;

  virtual void Visit(const ast::PlusNode& node) const = 0;

  virtual void Visit(const ast::PrExprNode& node) const = 0;

  virtual void Visit(const ast::IntNumNode& node) const = 0;

  virtual void Visit(const ast::FloatNumNode& node) const = 0;

  virtual void Visit(const ast::VarNode& node) const = 0;

  virtual void Visit(const ast::InputNode& node) const = 0;

  virtual void Visit(const ast::AddNode& node) const = 0;

  virtual void Visit(const ast::SubNode& node) const = 0;

  virtual void Visit(const ast::MulNode& node) const = 0;

  virtual void Visit(const ast::DivNode& node) const = 0;

  virtual void Visit(const ast::IfNode& node) const = 0;

  virtual void Visit(const ast::WhileNode& node) const = 0;

  virtual void Visit(const ast::PrintNode& node) const = 0;

  virtual void Visit(const ast::AssignmentNode& node) const = 0;

  virtual void Visit(const ast::VarDeclNode& node) const = 0;

  virtual ~Visitor() = default;

 protected:
  Visitor() = default;
};
} // namespace visitor
