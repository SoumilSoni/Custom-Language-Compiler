#ifndef IROPERATOR_H
#define IROPERATOR_H

enum class IROp{
    //Assignment
    ASSIGN,
    
    //Arithmetic
    ADD,
    SUB,
    MUL,
    DIV,

    //Unary
    POS,
    NEG,

    //Comparison
    EQUAL,
    NOT_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    //Logical
    AND,
    OR,
    NOT,

    //Control Flow
    LABEL,
    GOTO,
    IF_GOTO,

    //Functions
    FUNCTION,
    END_FUNCTION,
    PARAM,
    CALL,
    RETURN
};

#endif