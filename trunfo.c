#include <stdio.h>
#include <string.h>

// -------------------- ESTRUTURA DA CARTA --------------------
typedef struct {
    char estado[50];
    char codigo[10];
    char cidade[50];
    int populacao;
    float area;
    float pib;
    int pontosTuristicos;
} Carta;

// -------------------- FUNÇÃO PARA EXIBIR CARTA --------------------
void exibirCarta(Carta c) {
    printf("\n--- Carta %s ---\n", c.codigo);
    printf("Estado: %s\n", c.estado);
    printf("Cidade: %s\n", c.cidade);
    printf("População: %d\n", c.populacao);
    printf("Área: %.2f km²\n", c.area);
    printf("PIB: %.2f bilhões\n", c.pib);
    printf("Pontos Turísticos: %d\n", c.pontosTuristicos);
    printf("Densidade Populacional: %.2f hab/km²\n", (float)c.populacao / c.area);
}

// -------------------- NÍVEL NOVATO --------------------
void nivelNovato(Carta c1, Carta c2) {
    printf("\n🏅 Nível Novato - Comparação simples\n");

    // Comparação por população
    if (c1.populacao > c2.populacao) {
        printf("Carta vencedora: %s (maior população)\n", c1.cidade);
    } else if (c2.populacao > c1.populacao) {
        printf("Carta vencedora: %s (maior população)\n", c2.cidade);
    } else {
        printf("Empate! As cidades possuem a mesma população.\n");
    }
}

// -------------------- NÍVEL AVENTUREIRO --------------------
void nivelAventureiro(Carta c1, Carta c2) {
    int opcao;
    printf("\n🏅 Nível Aventureiro - Menu Interativo\n");
    printf("Escolha o atributo para comparação:\n");
    printf("1 - População\n2 - Área\n3 - PIB\n4 - Pontos Turísticos\n5 - Densidade Populacional\n");
    printf("Opção: ");
    scanf("%d", &opcao);

    switch (opcao) {
        case 1: // População
            if (c1.populacao > c2.populacao)
                printf("Vencedora: %s (maior população)\n", c1.cidade);
            else if (c2.populacao > c1.populacao)
                printf("Vencedora: %s (maior população)\n", c2.cidade);
            else
                printf("Empate em população.\n");
            break;

        case 2: // Área
            if (c1.area > c2.area)
                printf("Vencedora: %s (maior área)\n", c1.cidade);
            else if (c2.area > c1.area)
                printf("Vencedora: %s (maior área)\n", c2.cidade);
            else
                printf("Empate em área.\n");
            break;

        case 3: // PIB
            if (c1.pib > c2.pib)
                printf("Vencedora: %s (maior PIB)\n", c1.cidade);
            else if (c2.pib > c1.pib)
                printf("Vencedora: %s (maior PIB)\n", c2.cidade);
            else
                printf("Empate em PIB.\n");
            break;

        case 4: // Pontos turísticos
            if (c1.pontosTuristicos > c2.pontosTuristicos)
                printf("Vencedora: %s (mais pontos turísticos)\n", c1.cidade);
            else if (c2.pontosTuristicos > c1.pontosTuristicos)
                printf("Vencedora: %s (mais pontos turísticos)\n", c2.cidade);
            else
                printf("Empate em pontos turísticos.\n");
            break;

        case 5: { // Densidade
            float d1 = (float)c1.populacao / c1.area;
            float d2 = (float)c2.populacao / c2.area;
            if (d1 < d2)
                printf("Vencedora: %s (menor densidade populacional)\n", c1.cidade);
            else if (d2 < d1)
                printf("Vencedora: %s (menor densidade populacional)\n", c2.cidade);
            else
                printf("Empate em densidade.\n");
            break;
        }

        default:
            printf("Opção inválida.\n");
    }
}

// -------------------- NÍVEL MESTRE --------------------
void nivelMestre(Carta c1, Carta c2) {
    int opcao1, opcao2;
    printf("\n🥇 Nível Mestre - Comparação avançada\n");
    printf("Escolha o primeiro atributo:\n1-População  2-Área  3-PIB  4-Pontos Turísticos  5-Densidade\nOpção: ");
    scanf("%d", &opcao1);
    printf("Escolha o segundo atributo:\n1-População  2-Área  3-PIB  4-Pontos Turísticos  5-Densidade\nOpção: ");
    scanf("%d", &opcao2);

    // Função auxiliar para pegar valor do atributo
    auto float getValor(Carta c, int opcao) {
        switch (opcao) {
            case 1: return (float)c.populacao;
            case 2: return c.area;
            case 3: return c.pib;
            case 4: return (float)c.pontosTuristicos;
            case 5: return (float)c.populacao / c.area;
            default: return 0;
        }
    }

    float v1a = getValor(c1, opcao1);
    float v2a = getValor(c2, opcao1);
    float v1b = getValor(c1, opcao2);
    float v2b = getValor(c2, opcao2);

    // Lógica avançada: comparação encadeada + ternário
    int c1Venceu = 0, c2Venceu = 0;

    // Para densidade, menor vence
    if (opcao1 == 5) (v1a < v2a) ? c1Venceu++ : (v2a < v1a ? c2Venceu++ : 0);
    else             (v1a > v2a) ? c1Venceu++ : (v2a > v1a ? c2Venceu++ : 0);

    if (opcao2 == 5) (v1b < v2b) ? c1Venceu++ : (v2b < v1b ? c2Venceu++ : 0);
    else             (v1b > v2b) ? c1Venceu++ : (v2b > v1b ? c2Venceu++ : 0);

    if (c1Venceu > c2Venceu)
        printf("Vencedora: %s (venceu em %d dos 2 atributos)\n", c1.cidade, c1Venceu);
    else if (c2Venceu > c1Venceu)
        printf("Vencedora: %s (venceu em %d dos 2 atributos)\n", c2.cidade, c2Venceu);
    else
        printf("Empate! Cada carta venceu em um atributo.\n");
}

// -------------------- MAIN --------------------
int main() {
    Carta c1, c2;

    printf("Cadastro da Carta 1:\n");
    printf("Estado: "); scanf(" %[^\n]", c1.estado);
    printf("Código: "); scanf(" %[^\n]", c1.codigo);
    printf("Cidade: "); scanf(" %[^\n]", c1.cidade);
    printf("População: "); scanf("%d", &c1.populacao);
    printf("Área (km²): "); scanf("%f", &c1.area);
    printf("PIB (em bilhões): "); scanf("%f", &c1.pib);
    printf("Pontos turísticos: "); scanf("%d", &c1.pontosTuristicos);

    printf("\nCadastro da Carta 2:\n");
    printf("Estado: "); scanf(" %[^\n]", c2.estado);
    printf("Código: "); scanf(" %[^\n]", c2.codigo);
    printf("Cidade: "); scanf(" %[^\n]", c2.cidade);
    printf("População: "); scanf("%d", &c2.populacao);
    printf("Área (km²): "); scanf("%f", &c2.area);
    printf("PIB (em bilhões): "); scanf("%f", &c2.pib);
    printf("Pontos turísticos: "); scanf("%d", &c2.pontosTuristicos);

    // Exibir cartas cadastradas
    exibirCarta(c1);
    exibirCarta(c2);

    // Chamando os níveis
    nivelNovato(c1, c2);
    nivelAventureiro(c1, c2);
    nivelMestre(c1, c2);

    return 0;
}
