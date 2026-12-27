#include<iostream>
#include<vector>
#include<string>
#include "irProgram.h"

void IRProgram::addInstruction(IRInstruction* instruction){
    instructions.push_back(instruction);
}

const vector<IRInstruction*>& IRProgram::getInstructions() const{
    return instructions;
}

string IRProgram::operandToString(IROperand* operand){

    if(TemporaryOperand* temp=dynamic_cast<TemporaryOperand*>(operand)){
        return temp->name;
    }

    if(VariableOperand* var=dynamic_cast<VariableOperand*>(operand)){
        return var->name;
    }

    if(ConstantOperand* cons=dynamic_cast<ConstantOperand*>(operand)){
        if(cons->type==DataType::INT){
            return to_string(cons->value);
        }else if(cons->value==1){
            return "true";
        }else{
            return "false";
        }
    }

    return "";
}

string  IRProgram::getOperatorSymbol(IROp op){
    switch(op){
        case IROp::ADD: return "+";
        case IROp::SUB: return "-";
        case IROp::MUL: return "*";
        case IROp::DIV: return "/";

        case IROp::POS: return "+";
        case IROp::NEG: return "-";

        case IROp::EQUAL: return "==";
        case IROp::NOT_EQUAL: return "!=";
        case IROp::GREATER: return ">";
        case IROp::GREATER_EQUAL: return ">=";
        case IROp::LESS: return "<";
        case IROp::LESS_EQUAL: return "<=";

        case IROp::AND: return "&&";
        case IROp::OR: return "||";
        case IROp::NOT: return "!";
        default: return "?";
    }
}

void IRProgram::print(){

    for(auto inst:instructions){

        if(AssignInstruction* assign=dynamic_cast<AssignInstruction*>(inst)){
            cout<<operandToString(assign->result)<<" = "<<operandToString(assign->value)<<'\n';
        }

        else if(BinaryInstruction* binary=dynamic_cast<BinaryInstruction*>(inst)){
            cout<<operandToString(binary->result)<<" = "<<
            operandToString(binary->left)<<" "<<getOperatorSymbol(binary->op)<<" "
            <<operandToString(binary->right)<<'\n';
        }

        else if(UnaryInstruction* unary=dynamic_cast<UnaryInstruction*>(inst)){
            cout<<operandToString(unary->result)<<" = "<<
            getOperatorSymbol(unary->op)<<operandToString(unary->value)<<'\n';
        }

        else if(LabelInstruction* Label=dynamic_cast<LabelInstruction*>(inst)){
            cout<<Label->label<<":\n";
        }

        else if(JumpInstruction* jump=dynamic_cast<JumpInstruction*>(inst)){
            cout<<"GOTO "<<jump->target<<'\n';
        }

        else if(ConditionalJumpInstruction* condJump=dynamic_cast<ConditionalJumpInstruction*>(inst)){
            cout<<"IF "<<operandToString(condJump->condition)<<" GOTO "
            <<condJump->target<<'\n';
        }

        else if(ParameterInstruction* para=dynamic_cast<ParameterInstruction*>(inst)){
            cout<<"PARAM "<<operandToString(para->parameter)<<'\n';
        }

        else if(FunctionCallInstruction* funcCall=dynamic_cast<FunctionCallInstruction*>(inst)){
            cout<<operandToString(funcCall->result)<<" = CALL "<<
            funcCall->name<<" "<<funcCall->argumentCount<<'\n';
        }

        else if(ReturnInstruction* Return=dynamic_cast<ReturnInstruction*>(inst)){
            cout<<"RETURN "<<operandToString(Return->value)<<'\n';
        }

        else if(FunctionInstruction* func=dynamic_cast<FunctionInstruction*>(inst)){
            cout<<"FUNCTION "<<func->name<<'\n';
        }

        else if(EndFunctionInstruction* endFunc=dynamic_cast<EndFunctionInstruction*>(inst)){
            cout<<"END_FUNCTION "<<endFunc->name<<'\n';
        }
    }

}