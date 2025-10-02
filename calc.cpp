#include <iostream>
#include <string>
#include <stack> //Esta biblioteca fornece a estrutura de dados Pilha
#include <vector> //Esta biblioteca fornece a estrutura de dados Vetor
#include <cctype> //Esta biblioteca fornece funções para classificação de caracteres.

using namespace std;

// Estrutura para representar um nó da árvore binária
// Cada nó pode ser um operador ou um número
struct No {
    string valor;  // armazena o operador ou número como string
    No* esquerda;  // ponteiro para filho esquerdo
    No* direita;   // ponteiro para filho direito
    
    No(string val) {
        valor = val;
        esquerda = NULL;
        direita = NULL;
    }
};

// Função para verificar se o token é um operador
bool ehOperador(string token) {
    return token == "+" || token == "-" || token == "*" || token == "/";
}

// Função para verificar se o token é um número
// Precisa verificar se todos os caracteres são dígitos (ou sinal de menos no início)
bool ehNumero(string token) {
    if (token.empty()) return false;
    
    // Verifica se o primeiro caractere é dígito ou sinal de menos
    int inicio = 0;
    if (token[0] == '-') {
        if (token.length() == 1) return false; // apenas "-" não é número
        inicio = 1;
    }
    
    // Verifica se o resto são todos dígitos
    for (int i = inicio; i < token.length(); i++) {
        if (!isdigit(token[i])) return false;
    }
    return true;
}

// Função recursiva para calcular o resultado da expressão
// Percorre a árvore de forma pós-ordem (esquerda, direita, raiz)
int calcular(No* no) {
    if (no == NULL) return 0;
    
    // Se é um número, converte string para int e retorna
    if (ehNumero(no->valor)) {
        return stoi(no->valor);
    }
    
    // Se é operador, calcula os filhos primeiro (recursão)
    int valorEsquerda = calcular(no->esquerda);
    int valorDireita = calcular(no->direita);
    
    // Aplica a operação baseada no operador
    if (no->valor == "+") return valorEsquerda + valorDireita;
    if (no->valor == "-") return valorEsquerda - valorDireita;
    if (no->valor == "*") return valorEsquerda * valorDireita;
    if (no->valor == "/") return valorEsquerda / valorDireita;
    
    return 0;
}

int main(int argc, char* argv[]) {
    // Verifica se tem argumentos suficientes
    if (argc < 2) {
        return 1;
    }
    
    // Converte argumentos da linha de comando em tokens
    vector<string> tokens;
    for (int i = 1; i < argc; i++) {
        tokens.push_back(string(argv[i]));
    }
    
    // Pilha para construir a árvore (estratégia principal)
    stack<No*> pilha;
    
    // Processa cada token da esquerda para direita
    for (int i = 0; i < tokens.size(); i++) {
        string token = tokens[i];
        
        // Se é número: cria nó folha e adiciona na pilha
        if (ehNumero(token)) {
            No* novo = new No(token);
            pilha.push(novo);
        }
        // Se é operador: pega 2 nós da pilha, cria nó pai, adiciona na pilha
        else if (ehOperador(token)) {
            // Verifica se tem operandos suficientes
            if (pilha.size() < 2) {
                return 1;
            }
            
            // Pega os dois últimos nós da pilha (ordem importante!)
            No* direita = pilha.top();
            pilha.pop();
            No* esquerda = pilha.top();
            pilha.pop();
            
            // Cria nó pai com o operador
            No* novo = new No(token);
            novo->esquerda = esquerda;   // filho esquerdo
            novo->direita = direita;     // filho direito
            
            // Adiciona o novo nó na pilha
            pilha.push(novo);
        }
    }
    
    // Se sobrou exatamente 1 nó na pilha, é a raiz da árvore
    if (pilha.size() == 1) {
        No* raiz = pilha.top();
        int resultado = calcular(raiz);
        cout << resultado << endl;
    } 
    else {
        return 1;
    }
    

}