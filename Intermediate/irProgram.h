#ifndef IRPROGRAM_H
#define IRPROGRAM_H

#include<vector>
#include "irInstruction.h"
class IRProgram{
private:
    std::vector<IRInstruction*> instructions;
    std::string operandToString(IROperand* operand);
    std::string getOperatorSymbol(IROp op);
public:
    void addInstruction(IRInstruction* instruction);
    const std::vector<IRInstruction*>& getInstructions() const;
    ~IRProgram(){
        for(auto &inst:instructions){
            delete inst;
        }
    };

    void print();
};
#endif