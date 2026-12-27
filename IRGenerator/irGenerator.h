#ifndef IRGENERATOR_H
#define IRGENERATOR_H

#include<string>
#include "../Intermediate/irProgram.h"
#include "../Ast/ast.h"
#include "../Semantic/scope.h"
#include "../Semantic/functionTable.h"

class IRGenerator{
private:
    IRProgram* program;
    FunctionTable* functionTable;

    int tempCounter;
    int labelCounter;
    Scope* currScope;

    string newTemp();
    string newLabel();
    IROp convertOperator(tokenType op,bool unary=false);

    void visit(AST* node);
    void visitStatement(AST* node);
    IROperand* visitExpression(AST* node);
public:
    IRGenerator(FunctionTable* table);
    IRProgram* generate(AST* root);
};
#endif