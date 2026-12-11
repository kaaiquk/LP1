#include <stdio.h>
#include <string.h>

int main (){
    int catg, tempo, dia, hora;
    float km, bandeirada, porkm, pormin, tarifa, base, acrescimo=0, desconto;
    char cupom, *nome;

    //leitura e validação
    printf("Categoria: ");
    printf("\n1 - Econômico, 2 - Conforto, 3 - Moto\n");
    scanf("%d", &catg);
    if (catg <= 0 || catg >= 4){
        printf("\nCategoria inválida!");
        return 0;
    } 
    printf("\nDistância (em km): ");
    scanf("%f", &km);
    if (km < 0){
        printf("\nDistância não é positiva.");
        return 0;
    } else if (catg == 3 && km > 20){
        printf("\nCorrida não disponivel para moto.");
        return 0;
    }
    printf("\nTempo da corrida (em minutos): ");
    scanf("%d", &tempo);
    if (tempo < 0){
        printf("\nTempo não é positivo.");
        return 0;
    } 
    printf("\nDia: ");
    printf("\n1 - Domingo, 2 - Segunda, 3 - Terça, 4 - Quarta, 5 - Quinta, 6 - Sexta, 7 - Sábado\n");
    scanf("%d", &dia);
    if (dia < 1 || dia > 7){
        printf("\nDia inválido.");
        return 0;
    }
    printf("\nHora de inicio: ");
    scanf("%d", &hora);
    if (hora < 0 || hora > 23){
        printf("\Hora inválida.");
        return 0;
    }
    printf("\nPossui cupom? (S/N): ");
    scanf(" %c", &cupom);

    //seleção da tarifa
    switch (catg){
        case 1: 
            nome = "Econômico";
            bandeirada = 4;
            porkm = 1.4;
            pormin = 0.25;
            tarifa = 8;
            break;
        case 2: 
            nome = "Conforto";
            bandeirada = 6;
            porkm = 2.1;
            pormin = 0.4;
            tarifa = 12;
            break;
        case 3: 
            nome = "Moto";
            bandeirada = 2.5;
            porkm = 0.9;
            pormin = 0.15;
            tarifa = 5;
            break;
    }

    //valor base
    base = bandeirada + km * porkm + tempo * pormin;
    if (base < tarifa){
        base = tarifa;
    }
    //tarifa dinâmica
    if ((2 <= dia && dia<= 6) && ((6 <= hora && hora <= 8) || (17 <= hora && hora <= 19))){
        printf("\nHorário de pico: acréscimo de 30%");
        acrescimo = base * 0.3;
    } else if ((1 <= dia && dia <= 7) && (0 <= hora && hora <= 5)){
        printf("\nMadrugada: acréscimo de 20%");
        acrescimo = base * 0.2;
    }

    //cupom
    if (strcmp(cupom, "s")==0 || strcmp(cupom, "S")==0){
        if ((2 <= dia && dia<= 6) && ((6 <= hora && hora <= 8) || (17 <= hora && hora <= 19))){
            printf("\nCupom não aplicável em horário de pico.");
        } else {
            desconto = (base + acrescimo) * 0.1;
            if (desconto > 5){
                desconto = 5;
            }
        }
    }

    //resumo
    printf("\n");
    printf("\n========= RESUMO DA CORRIDA =========");
    printf("\nCategoria: %s", nome);
    if (km < 5){
        printf("\nDistância: %.1fkm (corrida curta)", km);
    } else if (5 <= km && km <= 15){
        printf("\nDistância: %.1fkm (corrida média)", km);
    } else if (km > 15){
        printf("\nDistância: %.1fkm (corrida longa)", km);
    }
    printf("\nTempo: %dh %dmin", tempo/60, tempo%60);
    printf("\nValor base: R$%.2f", base);
    printf("\nAcréscimo: R$%.2f", acrescimo);
    printf("\nDesconto: R$%.2f", desconto);
    printf("\nTOTAL: R$%.2f", (base + acrescimo)-desconto);

    return 0;
}