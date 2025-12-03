#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <stdio.h>
#include "structs.h"

#define COR_FUNDO al_map_rgb(255, 255, 255)      // Branco
#define COR_CARTA al_map_rgb(240, 240, 240)      // Cinza claro
#define COR_BORDA al_map_rgb(0, 0, 0)            // Preto
#define COR_ATAQUE al_map_rgb(200, 50, 50)       // Vermelho
#define COR_DEFESA al_map_rgb(50, 50, 200)       // Azul
#define COR_VIDA_FUNDO al_map_rgb(100, 100, 100) // Cinza escuro
#define COR_VIDA_CHEIA al_map_rgb(50, 200, 50)   // Verde


/* ==================================FUNÇÃO AUXILIAR ===================================*/
const char* GetNomeTipo(TipoCarta tipo) {  // Troca o tipo numérico dos efeitos para um string
    switch(tipo) {
        case ATAQUE: return "ATK";
        case DEFESA: return "DEF";
        case ESPECIAL: return "ESP";
        default: return "?";
    }
}

void DesenharHUD(GameState* gs, ALLEGRO_FONT* fonte) {
    int screenHeight = 600; // Altura padrão assumida
    int screenWidth = 800;  // Largura padrão assumida
    
    // COORDENADAS DO ÍCONE DO JOGADOR
    int xPlayer = 50;
    int yPlayer = screenHeight - 150;

    // Desenha o jogador (quadrago escrito heroi)
    al_draw_filled_rectangle(xPlayer, yPlayer, xPlayer + 50, yPlayer + 50, al_map_rgb(0, 0, 255));
    al_draw_text(fonte, COR_BORDA, xPlayer, yPlayer - 20, 0, "HEROI");

    // Cria barra de vida
    float pctVida = (float)gs->hp_jogador / 100.0f; 
    // 1. Fundo da barra (Cinza) - Tamanho fixo
    al_draw_filled_rectangle(xPlayer + 60, yPlayer, xPlayer + 260, yPlayer + 20, COR_VIDA_FUNDO);
    
    // 2. Vida atual (Verde) - Tamanho variável
    al_draw_filled_rectangle(xPlayer + 60, yPlayer, xPlayer + 60 + (200 * pctVida), yPlayer + 20, COR_VIDA_CHEIA);

    // Texto numérico que mostra a vida do personagem
    char textoVida[20];
    sprintf(textoVida, "%d/100", gs->hp_jogador);
    al_draw_text(fonte, al_map_rgb(255,255,255), xPlayer + 120, yPlayer + 2, 0, textoVida);

    //Loop dos inimigos (enquanto o inimigo estiver vivo, imprime ele na tela)
    for(int i = 0; i < 2; i++) {
        if(gs->inimigos[i].vivo) {
            int xEnemy = screenWidth - 150 - (i * 150);
            int yEnemy = screenHeight - 200;
            
            // Avatar Inimigo
            ALLEGRO_COLOR corIni = (gs->inimigos[i].tipo == 2) ? al_map_rgb(150,0,0) : al_map_rgb(255,100,0);
            al_draw_filled_rectangle(xEnemy, yEnemy, xEnemy + 50, yEnemy + 80, corIni);
            
            // Texto HP Inimigo
            char txtHpIni[10];
            sprintf(txtHpIni, "HP: %d", gs->inimigos[i].hp_atual);
            al_draw_text(fonte, COR_BORDA, xEnemy, yEnemy - 20, 0, txtHpIni);
        }
    }
}

void DesenharCartas(GameState* gs, ALLEGRO_FONT* fonte) {
    // Dimensões das cartas
    int startX = 200; 
    int startY = 450;
    int espacamento = 110; 

    //Cria as cordenadas de cada carta
    for (int i = 0; i < gs->qtd_mao; i++) {
        int posX = startX + (i * espacamento);
        int posY = startY;

        // Fundo da Carta
        al_draw_filled_rectangle(posX, posY, posX + 100, posY + 140, COR_CARTA);
        al_draw_rectangle(posX, posY, posX + 100, posY + 140, COR_BORDA, 2);
        
        // Nome/Tipo
        al_draw_text(fonte, COR_BORDA, posX + 10, posY + 10, 0, GetNomeTipo(gs->mao[i].tipo));
        
        // Custo (Bolinha azul no canto)
        al_draw_filled_circle(posX + 15, posY + 15, 10, al_map_rgb(100, 100, 255));
        char txtCusto[5];
        sprintf(txtCusto, "%d", gs->mao[i].custo);
        al_draw_text(fonte, al_map_rgb(255,255,255), posX + 12, posY + 8, 0, txtCusto);
        
        // Valor (Grande no meio)
        if(gs->mao[i].valor > 0) {
            char txtValor[5];
            sprintf(txtValor, "%d", gs->mao[i].valor);
            ALLEGRO_COLOR corVal = (gs->mao[i].tipo == ATAQUE) ? COR_ATAQUE : COR_DEFESA;
            al_draw_text(fonte, corVal, posX + 40, posY + 60, 0, txtValor);
        }
    }
}