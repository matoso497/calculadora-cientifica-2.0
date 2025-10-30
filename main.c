#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define HISTORICO_MAX 100

// === Struct para guardar operações ===
typedef struct {
    char tipo[30];
    double a, b;
    double resultado;
    int id;
} Operacao;

// === Variáveis globais ===
Operacao historico[HISTORICO_MAX];
int contador = 0;

// ============================================================
// Funções básicas
// ============================================================

double soma(double a, double b) { return a + b; }
double subtracao(double a, double b) { return a - b; }
double multiplicacao(double a, double b) { return a * b; }

double divisao(double a, double b) {
    if (b == 0) {
        printf("Erro: divisão por zero!\n");
        return 0;
    }
    return a / b;
}

// ============================================================
// Funções matemáticas adicionais
// ============================================================

double potencia(double a, double b) { return pow(a, b); }

double raiz(double a) {
    if (a < 0) {
        printf("Erro: raiz de número negativo!\n");
        return 0;
    }
    return sqrt(a);
}

int fatorial(int n) {
    if (n < 0) {
        printf("Erro: número negativo!\n");
        return -1;
    }
    int fat = 1;
    for (int i = 2; i <= n; i++) fat *= i;
    return fat;
}

double media(double v[], int n) {
    double s = 0;
    for (int i = 0; i < n; i++) s += v[i];
    return s / n;
}

double mediana(double v[], int n) {
    double temp;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }

    if (n % 2 == 0)
        return (v[n / 2 - 1] + v[n / 2]) / 2;
    else
        return v[n / 2];
}

double desvioPadrao(double v[], int n) {
    double m = media(v, n), soma = 0;
    for (int i = 0; i < n; i++) soma += pow(v[i] - m, 2);
    return sqrt(soma / n);
}

double maximo(double v[], int n) {
    double max = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] > max) max = v[i];
    return max;
}

double minimo(double v[], int n) {
    double min = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] < min) min = v[i];
    return min;
}

int mdc(int a, int b) {
    if (b == 0) return a;
    return mdc(b, a % b);
}

int mmc(int a, int b) {
    return (a * b) / mdc(a, b);
}

double logaritmo(double a) {
    if (a <= 0) {
        printf("Erro: log de número não positivo!\n");
        return 0;
    }
    return log10(a);
}

double seno(double a) { return sin(a); }
double cosseno(double a) { return cos(a); }
double tangente(double a) { return tan(a); }

double modulo(double a) { return fabs(a); }
double exponencial(double a) { return exp(a); }
double grausParaRadianos(double g) { return g * M_PI / 180; }
double radianosParaGraus(double r) { return r * 180 / M_PI; }

int ehPrimo(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i <= sqrt(n); i++)
        if (n % i == 0) return 0;
    return 1;
}

// ============================================================
// Funções de matrizes e equações
// ============================================================

void somaMatriz2x2() {
    double A[2][2], B[2][2], C[2][2];
    printf("Digite matriz A (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%lf", &A[i][j]);

    printf("Digite matriz B (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%lf", &B[i][j]);

    printf("Resultado:\n");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            C[i][j] = A[i][j] + B[i][j];
            printf("%.2lf ", C[i][j]);
        }
        printf("\n");
    }
}

void multMatriz2x2() {
    double A[2][2], B[2][2], C[2][2];
    printf("Digite matriz A (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%lf", &A[i][j]);

    printf("Digite matriz B (2x2):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            scanf("%lf", &B[i][j]);

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            C[i][j] = 0;
            for (int k = 0; k < 2; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    printf("Resultado:\n");
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++)
            printf("%.2lf ", C[i][j]);
        printf("\n");
    }
}

void equacaoSegundoGrau() {
    double a, b, c, delta;
    printf("Digite a, b e c: ");
    scanf("%lf %lf %lf", &a, &b, &c);
    delta = b * b - 4 * a * c;
    if (delta < 0)
        printf("Sem raízes reais.\n");
    else {
        double x1 = (-b + sqrt(delta)) / (2 * a);
        double x2 = (-b - sqrt(delta)) / (2 * a);
        printf("x1 = %.2lf | x2 = %.2lf\n", x1, x2);
    }
}

// ============================================================
// Histórico
// ============================================================

void adicionarHistorico(char tipo[], double a, double b, double resultado) {
    if (contador < HISTORICO_MAX) {
        historico[contador].id = contador + 1;
        strcpy(historico[contador].tipo, tipo);
        historico[contador].a = a;
        historico[contador].b = b;
        historico[contador].resultado = resultado;
        contador++;
    }
}

void mostrarHistorico() {
    if (contador == 0)
        printf("Nenhum histórico!\n");
    else {
        printf("\n===== HISTÓRICO =====\n");
        for (int i = 0; i < contador; i++)
            printf("%d) %s -> %.2lf e %.2lf = %.2lf\n",
                   historico[i].id, historico[i].tipo,
                   historico[i].a, historico[i].b,
                   historico[i].resultado);
        printf("=====================\n");
    }
}

// ============================================================
// MENU PRINCIPAL
// ============================================================

void menu() {
    int opc;
    double a, b;

    do {
        printf("\n=== CALCULADORA AVANÇADA ===\n");
        printf("1.Soma | 2.Subtração | 3.Multiplicação | 4.Divisão\n");
        printf("5.Potência | 6.Raiz | 7.Fatorial | 8.Média | 9.Mediana\n");
        printf("10.Desvio | 11.Máx/Mín | 12.MMC/MDC | 13.Log10\n");
        printf("14.Trigonometria | 15.Soma Matriz | 16.Mult Matriz\n");
        printf("17.Primo | 18.Módulo | 19.Exp | 20.Graus/Rad\n");
        printf("21.Equação 2º grau | 22.Histórico\n");
        printf("0.Sair\nEscolha: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1: printf("A e B: "); scanf("%lf %lf", &a, &b);
                adicionarHistorico("Soma", a, b, soma(a,b));
                printf("Resultado: %.2lf\n", soma(a,b)); break;

            case 2: printf("A e B: "); scanf("%lf %lf", &a, &b);
                adicionarHistorico("Sub", a, b, subtracao(a,b));
                printf("Resultado: %.2lf\n", subtracao(a,b)); break;

            case 3: printf("A e B: "); scanf("%lf %lf", &a, &b);
                adicionarHistorico("Mult", a, b, multiplicacao(a,b));
                printf("Resultado: %.2lf\n", multiplicacao(a,b)); break;

            case 4: printf("A e B: "); scanf("%lf %lf", &a, &b);
                adicionarHistorico("Div", a, b, divisao(a,b));
                printf("Resultado: %.2lf\n", divisao(a,b)); break;

            case 5: printf("Base e expoente: "); scanf("%lf %lf", &a, &b);
                printf("Resultado: %.2lf\n", potencia(a,b)); break;

            case 6: printf("Número: "); scanf("%lf", &a);
                printf("Raiz = %.2lf\n", raiz(a)); break;

            case 7: { int n; printf("Número: "); scanf("%d", &n);
                printf("Fatorial = %d\n", fatorial(n)); break; }

            case 8: { int n; printf("Qtd: "); scanf("%d", &n);
                double v[50]; for (int i=0;i<n;i++) scanf("%lf",&v[i]);
                printf("Média = %.2lf\n", media(v,n)); break; }

            case 9: { int n; printf("Qtd: "); scanf("%d", &n);
                double v[50]; for (int i=0;i<n;i++) scanf("%lf",&v[i]);
                printf("Mediana = %.2lf\n", mediana(v,n)); break; }

            case 10: { int n; printf("Qtd: "); scanf("%d", &n);
                double v[50]; for (int i=0;i<n;i++) scanf("%lf",&v[i]);
                printf("Desvio = %.2lf\n", desvioPadrao(v,n)); break; }

            case 11: { int n; printf("Qtd: "); scanf("%d", &n);
                double v[50]; for (int i=0;i<n;i++) scanf("%lf",&v[i]);
                printf("Máx = %.2lf | Mín = %.2lf\n", maximo(v,n), minimo(v,n)); break; }

            case 12: { int x,y; printf("A e B: "); scanf("%d %d",&x,&y);
                printf("MDC=%d | MMC=%d\n", mdc(x,y), mmc(x,y)); break; }

            case 13: printf("Número: "); scanf("%lf",&a);
                printf("Log10 = %.2lf\n", logaritmo(a)); break;

            case 14: printf("Ângulo(rad): "); scanf("%lf",&a);
                printf("Seno=%.2lf | Cosseno=%.2lf | Tangente=%.2lf\n",
                       seno(a), cosseno(a), tangente(a)); break;

            case 15: somaMatriz2x2(); break;
            case 16: multMatriz2x2(); break;

            case 17: { int n; printf("Número: "); scanf("%d",&n);
                if (ehPrimo(n)) printf("É primo!\n"); else printf("Não é primo!\n"); break; }

            case 18: printf("Número: "); scanf("%lf",&a);
                printf("Módulo = %.2lf\n", modulo(a)); break;

            case 19: printf("Número: "); scanf("%lf",&a);
                printf("Exponencial = %.2lf\n", exponencial(a)); break;

            case 20: { int tipo; printf("1-G->R | 2-R->G: "); scanf("%d",&tipo);
                printf("Valor: "); scanf("%lf",&a);
                if (tipo==1) printf("Rad = %.2lf\n", grausParaRadianos(a));
                else printf("Graus = %.2lf\n", radianosParaGraus(a)); break; }

            case 21: equacaoSegundoGrau(); break;
            case 22: mostrarHistorico(); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opc != 0);
}

// ============================================================
// Função principal
// ============================================================

int main() {
    menu();
    return 0;
}
