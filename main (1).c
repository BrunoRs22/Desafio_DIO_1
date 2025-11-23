#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef double (*CalculaTarifaFunc)(void*);

// Simulação da classe abstrata 'Conta'
typedef struct {
    char tipoConta[30];
    double saldo;
    CalculaTarifaFunc calculaTarifa; 
    void (*sacar)(void*, double);    
    void (*depositar)(void*, double); 
} Conta;

// Protótipos das funções 'métodos'
void Conta_depositar(void *self, double valor);
void Conta_sacar(void *self, double valor);

// Simulação da classe 'ContaPoupanca'
typedef struct {
    Conta super;
    
} ContaPoupanca;

double ContaPoupanca_calculaTarifa(void* self);
void ContaPoupanca_init(ContaPoupanca* c);

// Simulação da classe 'ContaInvestimento'
typedef struct {
    Conta super; 
    
} ContaInvestimento;

double ContaInvestimento_calculaTarifa(void* self);
void ContaInvestimento_init(ContaInvestimento* c);

// Implementação dos métodos genéricos da Conta
void Conta_depositar(void *self, double valor) {
    Conta* c = (Conta*)self;
    if (valor > 0) {
        c->saldo += valor;
        printf("Depósito de R$ %.2f realizado na conta %s.\n", valor, c->tipoConta);
    }
}

void Conta_sacar(void *self, double valor) {
    Conta* c = (Conta*)self;

    
    if (c->saldo < valor || valor <= 0) {
        printf("TENTATIVA DE SAQUE FALHOU! Saldo insuficiente na conta %s (R$ %.2f).\n", c->tipoConta, c->saldo);
        
        
        printf("--- LOG DE ERRO (Simulado em C) ---\n");
        printf("Falha de Saque: Saldo insuficiente em %s.\n", c->tipoConta);
        printf("----------------------------------\n");
       
        
        return; 
    }
    // Fim da Lógica de Segurança

    c->saldo -= valor;
    printf("Saque de R$ %.2f realizado na conta %s.\n", valor, c->tipoConta);
}

// Implementação dos métodos polimórficos
double ContaPoupanca_calculaTarifa(void* self) {
    
    return 5.0; // Tarifa da Poupança
}

double ContaInvestimento_calculaTarifa(void* self) {
 
    return 15.0; // Tarifa do Investimento
}

// Funções de inicialização (Construtores)
void ContaPoupanca_init(ContaPoupanca* c) {
    strcpy(c->super.tipoConta, "Poupança");
    c->super.saldo = 0.0;
    // Atribuição dos métodos (funções)
    c->super.calculaTarifa = ContaPoupanca_calculaTarifa;
    c->super.sacar = Conta_sacar;
    c->super.depositar = Conta_depositar;
}

void ContaInvestimento_init(ContaInvestimento* c) {
    strcpy(c->super.tipoConta, "Investimento");
    c->super.saldo = 0.0;
    // Atribuição dos métodos (funções)
    c->super.calculaTarifa = ContaInvestimento_calculaTarifa;
    c->super.sacar = Conta_sacar;
    c->super.depositar = Conta_depositar;
}

int main() {
    printf("--- Teste do Sistema Bancário (POO Simulado em C) ---\n\n");
    
    // 1. Criação e Inicialização das contas
    ContaPoupanca cp;
    ContaInvestimento ci;
    
    ContaPoupanca_init(&cp);
    ContaInvestimento_init(&ci);
    
    // 2. Depósitos iniciais
    cp.super.depositar(&cp, 500.0);
    ci.super.depositar(&ci, 1000.0);
    
    printf("\nSaldo Poupança: R$ %.2f\n", cp.super.saldo);
    printf("Saldo Investimento: R$ %.2f\n", ci.super.saldo);

    // 3. Teste de Saque BEM-SUCEDIDO
    printf("\n✅ Teste 1: Saque bem-sucedido (R$ 100 na Poupança)\n");
    cp.super.sacar(&cp, 100.0);
    printf("Saldo Poupança Atual: R$ %.2f\n", cp.super.saldo);

    // 4. Teste de Saque com FALHA (Simula a Ação Transversal)
    printf("\n❌ Teste 2: Saque com falha (R$ 1000 na Poupança - Saldo: R$ %.2f)\n", cp.super.saldo);
    cp.super.sacar(&cp, 1000.0); // Gatilho para o Log de Erro (o código transversal)
    
    // 5. Teste de Saque com FALHA em OUTRA CONTA (Prova da Transversalidade)
    printf("\n❌ Teste 3: Saque com falha (R$ 1500 no Investimento - Saldo: R$ %.2f)\n", ci.super.saldo);
    ci.super.sacar(&ci, 1500.0); // Gatilho para o Log de Erro

    // 6. Teste de Polimorfismo
    printf("\n--- Teste de Polimorfismo (Tarifas) ---\n");
    printf("Tarifa da Poupança: R$ %.2f\n", cp.super.calculaTarifa(&cp));
    printf("Tarifa do Investimento: R$ %.2f\n", ci.super.calculaTarifa(&ci));
    
    return 0;
}