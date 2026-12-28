#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <utility>

#include "visitor.hpp"

namespace ast {

enum class VarType {
  kInt,
  kFloat
};

enum class DeclType {
  kDecl,
  kDef
};

/**
 * Basic class for AST node;
*/
class AstNode {
 public:
  virtual ~AstNode() = default;

  virtual void Accept(const visitor::Visitor& visitor) const = 0;
};

/**
 * Basic class for expression AST node: eq, lt, lte, gt, gte, arith
*/
class ExprNode: public AstNode {};

/**
 * Basic class for statement AST node: if, while, assignment, var decl, print
*/
class StmtNode: public AstNode {};

/**
 * Basic class for arithmetic AST node: sum, sub, term
*/
class ArithNode: public ExprNode {};

/**
 * Basic class for term AST node: mul, div, atom
*/
class TermNode: public ArithNode {};

/**
  * Basic class for unary op AST node: -, +
*/
class UnaryNode: public TermNode {};

/**
 * Basic class for atom AST node: primary_expr, input, int_num, float_num , var
*/
class AtomNode: public UnaryNode {};

/*
 * Class for blocks: {}
 * When BlockNode have only stmt, right is nullptr
*/
class BlockNode: public AstNode {
 public:
  BlockNode(std::unique_ptr<StmtNode> left, std::unique_ptr<BlockNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const StmtNode& GetStmt() const & {
    return *left_;
  }

  const BlockNode* GetBlock() const {
    return right_.get();
  }

 private:
  std::unique_ptr<StmtNode> left_;
  std::unique_ptr<BlockNode> right_;
};

// ================================ Expressions ===============================

class EqNode: public ExprNode {
 public:
  EqNode(std::unique_ptr<ArithNode> left, std::unique_ptr<ArithNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetLeft() const & {
    return *left_;
  }

  const ArithNode& GetRight() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<ArithNode> right_;
};

class LtNode: public ExprNode {
 public:
  LtNode(std::unique_ptr<ArithNode> left, std::unique_ptr<ArithNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetLeft() const & {
    return *left_;
  }

  const ArithNode& GetRight() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<ArithNode> right_;
};

class LteNode: public ExprNode {
 public:
  LteNode(std::unique_ptr<ArithNode> left, std::unique_ptr<ArithNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetLeft() const & {
    return *left_;
  }

  const ArithNode& GetRight() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<ArithNode> right_;
};

class GtNode: public ExprNode {
 public:
  GtNode(std::unique_ptr<ArithNode> left, std::unique_ptr<ArithNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetLeft() const & {
    return *left_;
  }

  const ArithNode& GetRight() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<ArithNode> right_;
};

class GteNode: public ExprNode {
 public:
  GteNode(std::unique_ptr<ArithNode> left, std::unique_ptr<ArithNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetLeft() const & {
    return *left_;
  }

  const ArithNode& GetRight() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<ArithNode> right_;
};

// ================================ Unary ====================================

class MinusNode: public UnaryNode {
 public:
  MinusNode(std::unique_ptr<UnaryNode> unary)
    : unary_(std::move(unary)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const UnaryNode& GetUnary() const & {
    return *unary_;
  }

 private:
  std::unique_ptr<UnaryNode> unary_;
};

class PlusNode: public UnaryNode {
 public:
  PlusNode(std::unique_ptr<UnaryNode> unary)
    : unary_(std::move(unary)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const UnaryNode& GetUnary() const & {
    return *unary_;
  }

 private:
  std::unique_ptr<UnaryNode> unary_;
};

// ================================ Atoms =====================================

class PrExprNode: public AtomNode {
 public:
  PrExprNode(std::unique_ptr<ExprNode> expr)
    : expr_(std::move(expr)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ExprNode& GetExpr() const & {
    return *expr_;
  }

 private:
  std::unique_ptr<ExprNode> expr_;
};

class IntNumNode: public AtomNode {
 public:
  IntNumNode(int val) : val_(val) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  int GetVal() const {
    return val_;
  }

 private:
  int val_;
};

class FloatNumNode: public AtomNode {
 public:
  FloatNumNode(float val) : val_(val) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  float GetVal() const {
    return val_;
  }

private:
  float val_;
};

class VarNode: public AtomNode {
 public:
  VarNode(std::string name)
    : name_(std::move(name)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const std::string& GetVar() const & {
    return name_;
  }

 private:
  std::string name_;
};

class InputNode: public AtomNode {

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }
};

// ================================ Arithmetics ===============================

class AddNode: public ArithNode {
 public:
  AddNode(std::unique_ptr<ArithNode> left, std::unique_ptr<TermNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetArith() const & {
    return *left_;
  }

  const TermNode& GetTerm() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<TermNode> right_;
};

class SubNode: public ArithNode {
 public:
  SubNode(std::unique_ptr<ArithNode> left, std::unique_ptr<TermNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ArithNode& GetArith() const & {
    return *left_;
  }

  const TermNode& GetTerm() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ArithNode> left_;
  std::unique_ptr<TermNode> right_;
};

// ================================ Terms =====================================

class MulNode: public TermNode {
 public:
  MulNode(std::unique_ptr<TermNode> left, std::unique_ptr<UnaryNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const TermNode& GetTerm() const & {
    return *left_;
  }

  const UnaryNode& GetUnary() const & {
    return *right_;
  }

 private:
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<UnaryNode> right_;
};

class DivNode: public TermNode {
 public:
  DivNode(std::unique_ptr<TermNode> left, std::unique_ptr<UnaryNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const TermNode& GetTerm() const & {
    return *left_;
  }

  const UnaryNode& GetUnary() const & {
    return *right_;
  }

 private:
  std::unique_ptr<TermNode> left_;
  std::unique_ptr<UnaryNode> right_;
};

// ================================ Statements ================================

class IfNode: public StmtNode {
 public:
  IfNode(std::unique_ptr<ExprNode> left, std::unique_ptr<BlockNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ExprNode& GetExpr() const & {
    return *left_;
  }

  const BlockNode& GetBlock() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<BlockNode> right_;
};

class WhileNode: public StmtNode {
 public:
  WhileNode(std::unique_ptr<ExprNode> left, std::unique_ptr<BlockNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ExprNode& GetExpr() const & {
    return *left_;
  }

  const BlockNode& GetBlock() const & {
    return *right_;
  }

 private:
  std::unique_ptr<ExprNode> left_;
  std::unique_ptr<BlockNode> right_;
};

class PrintNode: public StmtNode {
 public:
  PrintNode(std::unique_ptr<ExprNode> arg):
    arg_(std::move(arg)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const ExprNode& GetExpr() const & {
    return *arg_;
  }

 private:
  std::unique_ptr<ExprNode> arg_;
};

class AssignmentNode: public StmtNode {
 public:
  AssignmentNode(std::unique_ptr<VarNode> left, std::unique_ptr<ExprNode> right)
    : left_(std::move(left)), right_(std::move(right)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  const VarNode& GetVar() const & {
    return *left_;
  }

  const ExprNode& GetExpr() const & {
    return *right_;
  }

 private:
  std::unique_ptr<VarNode> left_;
  std::unique_ptr<ExprNode> right_;
};

class VarDeclNode: public StmtNode {
 public:
  VarDeclNode(VarType type, std::unique_ptr<VarNode> var,
              DeclType decl_type, std::unique_ptr<ExprNode> expr = nullptr)
    : type_(type), var_(std::move(var)), decl_type_(decl_type), expr_(std::move(expr)) {}

  void Accept(const visitor::Visitor& visitor) const override {
    visitor.Visit(*this);
  }

  std::string_view GetVarType() const {
    switch(type_) {
      case VarType::kFloat : return "float";
      case VarType::kInt   : return "int";
      default: break;
    }
    std::unreachable();
  }

  const VarNode& GetVar() const & {
    return *var_;
  }

  std::string_view GetDeclType() const {
    switch(decl_type_) {
      case DeclType::kDecl : return "Decl";
      case DeclType::kDef  : return "Def";
      default: break;
    }
    std::unreachable();
  }

  const ExprNode& GetExpr() const & {
    return *expr_;
  }

 private:
  VarType type_;
  std::unique_ptr<VarNode> var_;
  DeclType decl_type_ = DeclType::kDecl;
  std::unique_ptr<ExprNode> expr_;
};
} // namespace ast
