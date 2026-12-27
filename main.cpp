#include<bits/stdc++.h>
#include "Parser/parser.h"
#include "Interpreter/interpreter.h"
#include "Semantic/semanticAnalyzer.h"
#include "IRGenerator/irGenerator.h"

using namespace std;

int main(){
    //Lexer
    Lexer lexer(
        "int fact(int n){"
            "if(n<=1){"
                "return 1;"
            "}"
            "return n*fact(n-1);"
        "}"
        "int main(){"
            "int a=20;"
            "int b=30;"
            "int c;"
            "c=a+b;"
            "return c+fact(3);"
        "}"
    );

    //Parser
    Parser parser(lexer);
    AST* root=parser.parse();
    cout<<"Parsed successfully!!\n";

    //Semantic Analyzer
    SemanticAnalyzer semanticanalyzer;
    semanticanalyzer.analyze(root);
    cout<<"Program semantically verified!!\n";

    // IR Code Generation and Representation
    IRGenerator irGenerator(&semanticanalyzer.functionTable);
    IRProgram* irProgram=irGenerator.generate(root);
    cout<<"Intermediate Representation Generation successfully completed!!\n";
    cout<<"\n\n\n----------IR Representation---------\n\n\n";
    irProgram->print();

    //Interpreter
    Interpreter interpreter;
    int result=interpreter.interpret(root);
    cout<<"Evaluated successfully!!\n";
    cout<<"Result: "<<result<<'\n';
    
    return 0;
}

// g++ main.cpp Lexer/lexer.cpp Parser/parser.cpp Semantic/scope.cpp Semantic/functionTable.cpp Semantic/semanticAnalyzer.cpp Intermediate/irProgram.cpp IRGenerator/irGenerator.cpp Interpreter/callFrame.cpp  Interpreter/runtimeFunctionTable.cpp Interpreter/interpreter.cpp -o compiler