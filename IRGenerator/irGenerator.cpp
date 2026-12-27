#include<string>
#include<stdexcept>
#include "irGenerator.h"
#include "../Intermediate/irOperand.h"

IRGenerator::IRGenerator(FunctionTable* table){
    program=new IRProgram();
    functionTable=table;

    tempCounter=0;
    labelCounter=0;
    currScope=new Scope(nullptr);
}

string IRGenerator::newLabel(){
    string label="L"+to_string(labelCounter);
    labelCounter++;
    return label;
}

string IRGenerator::newTemp(){
    string temp="t"+to_string(tempCounter);
    tempCounter++;
    return temp;
}

IROp IRGenerator::convertOperator(tokenType op,bool unary){
    if(unary){
        switch(op){
            case PLUS: return IROp::POS;
            case MINUS: return IROp::NEG;
            case NOT: return IROp::NOT;
            default:
                throw runtime_error("Unsupported unary operator");
        }
    }
    switch(op){
        case PLUS: return IROp::ADD;
        case MINUS: return IROp::SUB;
        case MULTIPLY: return IROp::MUL;
        case DIVIDE: return IROp::DIV;
        case EQUAL: return IROp::EQUAL;
        case NOT_EQUAL: return IROp::NOT_EQUAL;
        case GREATER: return IROp::GREATER;
        case GREATER_EQUAL: return IROp::GREATER_EQUAL;
        case LESS: return IROp::LESS;
        case LESS_EQUAL: return IROp::LESS_EQUAL;
        case AND: return IROp::AND;
        case OR: return IROp::OR;
        default: 
            throw runtime_error("Unexpected binary operator");
    }
}

void IRGenerator::visit(AST* node){
    if(node==nullptr){
        return ;
    }
    if(ProgramNode* programNode=dynamic_cast<ProgramNode*>(node)){
        visitStatement(programNode);
        return ;
    }
    visitStatement(node);
}

void IRGenerator::visitStatement(AST* node){

    if(DeclareNode* declare=dynamic_cast<DeclareNode*>(node)){
        string name=declare->variable->name;
        DataType type=declare->type;
        Symbol sym(name,type,declare->initializer!=nullptr);
        if(!currScope->insert(sym)){
            throw runtime_error("Redeclaration of variable: "+name);
        }

        if(declare->initializer){
            IROperand* value=visitExpression(declare->initializer);
            IROperand* variable=new VariableOperand(type,name);

            IRInstruction* inst=new AssignInstruction(value,variable);
            program->addInstruction(inst);
        }

        return ;
    }

    if(AssignNode* assign=dynamic_cast<AssignNode*>(node)){

        string name=assign->left->name;
        Symbol* sym=currScope->lookup(name);
        if(sym==nullptr){
            throw runtime_error("variable: '"+name+"' not declared");
        }
        IROperand* value=visitExpression(assign->right);
        IROperand* variable=new VariableOperand(sym->type,name);
        IRInstruction* inst=new AssignInstruction(value,variable);
        program->addInstruction(inst);

        return ;
    }

    if(ReturnNode* returnNode=dynamic_cast<ReturnNode*>(node)){
        IROperand* value=visitExpression(returnNode->expression);
        IRInstruction* inst=new ReturnInstruction(value);
        program->addInstruction(inst);

        return ;
    }

    if(ProgramNode* programNode=dynamic_cast<ProgramNode*>(node)){
        for(auto function:programNode->functions){
            visitStatement(function);
        }

        return ;
    }

    if(FunctionNode* functionNode=dynamic_cast<FunctionNode*>(node)){
        Scope* newScope=new Scope(currScope);
        Scope* oldScope=currScope;
        currScope=newScope;

        IRInstruction* funcInst=new FunctionInstruction(functionNode->name);
        program->addInstruction(funcInst);

        for(auto params:functionNode->parameters){
            Symbol sym(params->name,params->type,true);
            if(!newScope->insert(sym)){
                throw runtime_error("Duplicate Parameter: "+params->name);
            }
            
            IROperand* var=new VariableOperand(params->type,params->name);
            IRInstruction* para=new ParameterInstruction(var);
            program->addInstruction(para);
        }

        visitStatement(functionNode->body);

        IRInstruction* endFunc=new EndFunctionInstruction(functionNode->name);
        program->addInstruction(endFunc);

        currScope=oldScope;

        return ;
    }

    if(BlockNode* blockNode=dynamic_cast<BlockNode*>(node)){
        Scope* newScope=new Scope(currScope);
        Scope* oldScope=currScope;
        currScope=newScope;
        for(auto stats:blockNode->statements){
            visitStatement(stats);
        }
        currScope=oldScope;
        delete newScope;
        return ;
    }

    if(IfNode* ifNode=dynamic_cast<IfNode*>(node)){
        IROperand* condition=visitExpression(ifNode->condition);

        string thenLabelVar=newLabel();
        string endLabelVar=newLabel();
        IRInstruction* thenLabel=new LabelInstruction(thenLabelVar);
        IRInstruction* endLabel=new LabelInstruction(endLabelVar);

        IRInstruction* conditionJump=new ConditionalJumpInstruction(condition,thenLabelVar);
        IRInstruction* jump=new JumpInstruction(endLabelVar);

        program->addInstruction(conditionJump);
        if(ifNode->elsebody){
            visitStatement(ifNode->elsebody);
        }

        program->addInstruction(jump);

        program->addInstruction(thenLabel);

        visitStatement(ifNode->thenbody);

        program->addInstruction(endLabel);
        
        return ;
    }

    if(WhileNode* whileNode=dynamic_cast<WhileNode*>(node)){
        string condLabelVar=newLabel();
        string thenLabelVar=newLabel();
        string endLabelVar=newLabel();

        IRInstruction* condLabel=new LabelInstruction(condLabelVar);
        program->addInstruction(condLabel);

        IROperand* condition=visitExpression(whileNode->condition);

        IRInstruction* condJump=new ConditionalJumpInstruction(condition,thenLabelVar);
        program->addInstruction(condJump);

        IRInstruction* endJump=new JumpInstruction(endLabelVar);
        program->addInstruction(endJump);

        IRInstruction* thenLabel=new LabelInstruction(thenLabelVar);
        program->addInstruction(thenLabel);

        visitStatement(whileNode->body);

        IRInstruction* loopJump=new JumpInstruction(condLabelVar);
        program->addInstruction(loopJump);

        IRInstruction* endLabel=new LabelInstruction(endLabelVar);
        program->addInstruction(endLabel);

        return ;
    }

}

IROperand* IRGenerator::visitExpression(AST* node){

    if(NumberNode* numberNode=dynamic_cast<NumberNode*>(node)){
        return new ConstantOperand(DataType::INT,stoi(numberNode->value));
    }

    if(BooleanNode* booleanNode=dynamic_cast<BooleanNode*>(node)){
        return new ConstantOperand(DataType::BOOL,booleanNode->value);
    }

    if(VariableNode* variableNode=dynamic_cast<VariableNode*>(node)){
        Symbol* sym=currScope->lookup(variableNode->name);
        if(sym==nullptr){
            throw runtime_error("Uninitialized variable: "+variableNode->name);
        }
        return new VariableOperand(sym->type,sym->name);
    }

    if(BinaryOpNode* opNode=dynamic_cast<BinaryOpNode*>(node)){
        IROperand* left=visitExpression(opNode->left);
        IROperand* right=visitExpression(opNode->right);
        IROp op=convertOperator(opNode->op.type);
        string var=newTemp();
        DataType type;
        if(op==IROp::ADD || op==IROp::SUB || op==IROp::MUL || op==IROp::DIV){
            type=DataType::INT;
        }else{
            type=DataType::BOOL;
        }
        IROperand* temp=new TemporaryOperand(type,var);
        IRInstruction* inst=new BinaryInstruction(left,right,op,temp);
        program->addInstruction(inst);
        return temp;
    }

    if(UnaryOpNode* opNode=dynamic_cast<UnaryOpNode*>(node)){
        IROperand* value=visitExpression(opNode->exp);
        IROp op=convertOperator(opNode->op.type,true);
        string var=newTemp();
        DataType type=(op==IROp::NOT)?DataType::BOOL:DataType::INT;
        IROperand* temp=new TemporaryOperand(type,var);
        IRInstruction* inst=new UnaryInstruction(op,value,temp);
        program->addInstruction(inst);
        return temp;
    }

    if(FunctionCallNode* funcNode=dynamic_cast<FunctionCallNode*>(node)){
        string funcName=funcNode->name;
        FunctionSymbol* funcSym=functionTable->lookup(funcName);
        DataType funcType=funcSym->returnType;

        int argCount=funcNode->arguments.size();
        for(auto args:funcNode->arguments){
            IROperand* param=visitExpression(args);
            IRInstruction* inst=new ParameterInstruction(param);
            program->addInstruction(inst);
        }

        string var=newTemp();
        IROperand* temp=new TemporaryOperand(funcType,var);

        IRInstruction* inst=new FunctionCallInstruction(funcName,argCount,temp);
        program->addInstruction(inst);
        return temp;
    }

}

IRProgram* IRGenerator::generate(AST* root){
    visit(root);
    return program;
}