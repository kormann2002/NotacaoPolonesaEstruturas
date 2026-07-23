#include <iostream>
#include <string>
#include <cctype>
#include <map>
#include <cmath>
#include "PilhaEstatica.hpp"
//#include "PilhaEncadeada.hpp"
//#include "FilaEstatica.hpp"
//#include "FilaEncadeada.hpp"
#include "FilaCircular.hpp"

using namespace std;

bool ehOperador(char c){
    if(c == '+' || c == '-' || c == '*' || c == '/' || c == '^') return true;
    return false;
}

bool ehAbertura(char c){
    if(c == '(' || c == '[' || c == '{') return true;
    return false;
}

bool ehFechamento(char c){
    if(c == ')' || c == ']' || c == '}') return true;
    return false;
}

int prioridade(char op){
    if(op == '^') return 3;
    if(op == '*' || op == '/') return 2;
    if(op == '+' || op == '-') return 1;
    return 0;
}

bool combina(char abre, char fecha){
    if(abre == '(' && fecha == ')') return true;
    if(abre == '[' && fecha == ']') return true;
    if(abre == '{' && fecha == '}') return true;
    return false;
}

bool validarExpressao(string expressao){
    Pilha<char> validador;
    inicializar(validador);

    bool ultimoFoiOperando = false;
    bool temOperando = false;
    bool ultimoFoiFechamento = false;

    for (int i = 0; i < expressao.length(); i++){
        char c = expressao[i];
        if(isspace(c)) continue;

        if(isdigit(c)){
            if(ultimoFoiOperando && !ultimoFoiFechamento){
                cout << "Erro, operando em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = true;
            temOperando = true;
            ultimoFoiFechamento = false;

        }else if(isalpha(c)){
            ultimoFoiOperando = true;
            temOperando = true;
            ultimoFoiFechamento = false;
        }else if(ehOperador(c)){
            if (!ultimoFoiOperando){
                cout << "Erro, operador '" << c << "' em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = false;
            ultimoFoiFechamento = false;

        }else if(ehAbertura(c)){
            push(validador, c);
            ultimoFoiOperando = false;
            ultimoFoiFechamento = false;

        }else if(ehFechamento(c)){
            char abre;
            if(vazia(validador) || !pop(validador, abre) || !combina(abre, c) || !ultimoFoiOperando){
                cout << "Erro, fechamento '" << c << "' em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = true;
            ultimoFoiFechamento = true;

        }else{
            cout << "Erro, caractere '" << c << "' invalido" << endl;
            liberar(validador);
            return false;
        }
    }

    if(!vazia(validador)){
        cout << "Erro, existem parenteses, colchetes ou chaves que nao foram fechados" << endl;
        liberar(validador);
        return false;
    }

    if(!temOperando){
        cout << "Erro, a expressao nao contem operandos" << endl;
        return false;
    }

    if(!ultimoFoiOperando){
        cout << "Erro, a expressao nao pode terminar com um operador" << endl;
        return false;
    }

    return true;
}

//==================================================================================

void inserirMultiplicacao(Fila<char> &f){
    if(vazia(f)) return;
    
    char atual, prox;
    Fila<char> nova;
    inicializar(nova);

    dequeue(f, atual);

    while( !vazia(f) ){
        dequeue(f, prox);
        queue(nova, atual);

        bool cond1 = (isalnum(atual) || atual == ')' || atual == ']' || atual == '}');
        bool cond2 = (isalnum(prox) || prox == '(' || prox == '[' || prox == '{');

        if(cond1 && cond2){
            queue(nova, '*');
        }

        atual = prox;
    }
    queue(nova, atual);

    inicializar(f);

    while( !vazia(nova) ){
        dequeue(nova, atual);
        queue(f, atual);
    }
}

void converterNotacao(Fila<char> entrada, Fila<char> &saida){
    Pilha<char> operadores;
    inicializar(operadores);
    inicializar(saida);

    char c, topoPilha;

    while( !vazia(entrada) ){
        dequeue(entrada, c);

        if( isalnum(c) ){
            queue(saida, c);
        } else if( ehAbertura(c) ){
            push(operadores, c);
        } else if( ehFechamento(c) ){
            if(!vazia(operadores)){
                top(operadores, topoPilha);
                while( !vazia(operadores) && !ehAbertura(topoPilha) ){
                    pop(operadores, topoPilha);
                    queue(saida, topoPilha);
                    if(!vazia(operadores))
                        top(operadores, topoPilha);
                }
                pop(operadores, topoPilha);
            }
        } else if( ehOperador(c) ){
            while( !vazia(operadores) ){
                top(operadores, topoPilha);
                if( ehOperador(topoPilha) && prioridade(topoPilha) >= prioridade(c) ){
                    pop(operadores, topoPilha);
                    queue(saida, topoPilha);
                } else {
                    break;
                }
            }
            push(operadores, c);
        }
    }

    while( !vazia(operadores) ){
        pop(operadores, c);
        queue(saida, c);
    }
}
