#ifndef IRINSTRUCTION_H
#define IRINSTRUCTION_H

#include "irOperator.h"
#include "irOperand.h"
#include<string>

class IRInstruction{
public:
    IROp op;
    virtual ~IRInstruction(){};
};

class AssignInstruction:public IRInstruction{
public:
    IROperand* value;
    IROperand* result;
    AssignInstruction(IROperand* value,IROperand* result){
        this->value=value;
        this->result=result;
        this->op=IROp::ASSIGN;
    }
};

class BinaryInstruction:public IRInstruction{
public:
    IROperand* left;
    IROperand* right;
    IROperand* result;
    BinaryInstruction(IROperand* left,IROperand* right,IROp op,IROperand* result){
        this->left=left;
        this->right=right;
        this->op=op;
        this->result=result;
    }
};

class UnaryInstruction:public IRInstruction{
public:
    IROperand* value;
    IROperand* result;
    UnaryInstruction(IROp op,IROperand* value,IROperand* result){
        this->op=op;
        this->value=value;
        this->result=result;
    }
};

class LabelInstruction:public IRInstruction{
public: 
    std::string label;
    LabelInstruction(const std::string &label){
        this->label=label;
        this->op=IROp::LABEL;
    }
};

class JumpInstruction:public IRInstruction{
public:
    std::string target;
    JumpInstruction(const std::string &target){
        this->target=target;
        this->op=IROp::GOTO;
    }
};

class ConditionalJumpInstruction:public IRInstruction{
public:
    IROperand* condition;
    std::string target;
    ConditionalJumpInstruction(IROperand* condition,const std::string &target){
        this->condition=condition;
        this->target=target;
        this->op=IROp::IF_GOTO;
    }
};

class ParameterInstruction:public IRInstruction{
public:
    IROperand* parameter;
    ParameterInstruction(IROperand* parameter){
        this->parameter=parameter;
        this->op=IROp::PARAM;
    }
};

class FunctionCallInstruction:public IRInstruction{
public:
    std::string name;
    int argumentCount;
    IROperand* result;
    FunctionCallInstruction(const std::string &name,int argumentCount,IROperand* result){
        this->name=name;
        this->argumentCount=argumentCount;
        this->result=result;
        this->op=IROp::CALL;
    }
};

class ReturnInstruction:public IRInstruction{
public:
    IROperand* value;
    ReturnInstruction(IROperand* value){
        this->value=value;
        this->op=IROp::RETURN;
    }
};

class FunctionInstruction:public IRInstruction{
public:
    string name;
    FunctionInstruction(const string &name){
        this->name=name;
        this->op=IROp::FUNCTION;
    }
};

class EndFunctionInstruction:public IRInstruction{
public:
    string name;
    EndFunctionInstruction(const string &name){
        this->name=name;
        this->op=IROp::END_FUNCTION;
    }
};

#endif