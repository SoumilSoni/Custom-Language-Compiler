#ifndef IROPERAND_H
#define IROPERAND_H

#include "../Semantic/symbol.h"

class IROperand{
public:
    virtual ~IROperand(){};
};

class VariableOperand:public IROperand{
public:
    DataType type;
    string name;
    VariableOperand(DataType type, const string &name){
        this->type=type;
        this->name=name;
    }
};

class ConstantOperand:public IROperand{
public:
    DataType type;
    int value;
    ConstantOperand(DataType type,int value){
        this->type=type;
        this->value=value;
    }
};

class TemporaryOperand:public IROperand{
public:
    DataType type;
    string name;
    TemporaryOperand(DataType type,const string &name){
        this->type=type;
        this->name=name;
    }
};

#endif