#include <iostream>
#include "Validador.hpp"

using namespace std;

void stringParaFila(string texto, Fila<char> &f, char variaveis[], int &numVars){
    inicializar(f);
    numVars = 0;

    for(int i = 0; i < texto.size(); i++){
        if(texto[i] != ' '){
            queue(f, texto[i]);
            if(isalpha(texto[i])){
                bool jaExiste = false;
                for(int j = 0; j < numVars; j++){
                    if(variaveis[j] == texto[i]){
                        jaExiste = true;
                        break;
                    }
                }
                if(!jaExiste){
                    variaveis[numVars] = texto[i];
                    numVars++;
                }
            }
        }
    }
    inserirMultiplicacao(f);
}

void mostrarFila(Fila<char> f){
    char c;
    Fila<char> temp;
    inicializar(temp);
    while( !vazia(f) ){
        dequeue(f, c);
        cout << c;
        queue(temp, c);
    }
    cout << endl;
    while( !vazia(temp) ){
        dequeue(temp, c);
        queue(f, c);
    }
}

// busca o valor da variável no array de valores
float valorVariavel(char c, char variaveis[], float valores[], int numVars){
    for(int i = 0; i < numVars; i++){
        if(variaveis[i] == c){
            return valores[i];
        }
    }
    return 0.0;
}

// pede ao usuário os valores de cada variável
void preencherValores(char variaveis[], float valores[], int numVars){
    for(int i = 0; i < numVars; i++){
        cout << "  Valor de " << variaveis[i] << ": ";
        cin >> valores[i];
    }
}

float CalcularExpressao(Fila<char> f, char variaveis[], float valores[], int numVars){
    Pilha<float> p;
    inicializar(p);
    char c;

    while( !vazia(f) ){
        dequeue(f, c);

        if( isalpha(c) ){
            float var = valorVariavel(c, variaveis, valores, numVars);
            push(p, var);
        }
        else if( isdigit(c) ){
            push(p, (float)(c - '0'));
        }
        else if( ehOperador(c) ){
            float b, a;
            pop(p, b);
            pop(p, a);

            float resultado = 0;
            if(c == '+') resultado = a + b;
            else if(c == '-') resultado = a - b;
            else if(c == '*') resultado = a * b;
            else if(c == '/'){
                if(b == 0){
                    cout << "Erro: divisao por zero!" << endl;
                    return 0;
                }
                resultado = a / b;
            }
            else if(c == '^') resultado = pow(a, b);

            push(p, resultado);
        }
    }

    float resultado;
    pop(p, resultado);
    return resultado;
}

int main(){
    string expressao;
    Fila<char> filaEntrada, filaSaida;
    char variaveis[26];
    float valores[26];
    int numVars = 0;

    cout << "Digite a expressao: ";
    getline(cin, expressao);

    if( validarExpressao(expressao) ){
        stringParaFila(expressao, filaEntrada, variaveis, numVars);
        converterNotacao(filaEntrada, filaSaida);

        cout << "Notacao polonesa reversa: ";
        mostrarFila(filaSaida);

        if(numVars > 0){
            preencherValores(variaveis, valores, numVars);
        }
        
        float resultado = CalcularExpressao(filaSaida, variaveis, valores, numVars);
        cout << "Resultado: " << resultado << endl;
    } else {
        cout << "Expressao invalida!!!" << endl;
    }

    return 0;
}