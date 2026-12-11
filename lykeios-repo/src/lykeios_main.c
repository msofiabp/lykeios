#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <ctype.h>
#include <time.h>

/* =========================================================================
 * ESTRUTURAS DE DADOS (STRUCTS & TYPEDEFS)
 * ========================================================================= */

struct ITENS
{
    int frasco_vida;
    int frasco_vida_max;
    int frasco_stam;
    int frasco_stam_max;
    int bala_prata;
    int wolfsbane;
};

typedef struct
{
    char nome[50];
    int valor;
    int qtd;
    int qtd_max;
    int cost;
} INVENTORY;

typedef struct MONSTRO_
{
    char nome[30];
    float hp;
    int hp_max;
    int dmg;
    int coins;
    int exp;
} MONSTRO;

typedef struct
{
    char nome[50];
    int dmg;
} ARMA;

typedef struct
{
    char nome[50];
    int def;
} MANTO;

typedef struct
{
    char nome[50];
    int dmg;
} PISTOLA;

typedef struct
{
    char nome[50];
    int dmg;
    int stam_cost;
} ATAQUE;

struct BEARER
{
    char nome[50];
    int hp;
    int hp_max;
    int stam;
    int stam_max;
    int dmg;
    float atk;
    int nivel;
    int exp;
    int exp_max;
    int coins;
    ARMA arma_equipada;
    MANTO manto_equipado;
    PISTOLA pistola_equipada;
};

struct CENAS
{
    int igreja;
    int loja;
    int bar;
};

/* =========================================================================
 * PROTÓTIPOS DE FUNÇÕES
 * ========================================================================= */

/* Telas e Menus */
void title_screen(struct BEARER *player);
void menu_inicial(struct BEARER *player);
void carregar_jogo(struct BEARER *player);
void creditos();
void menu_gameplay(struct BEARER *player, INVENTORY *inventario, int *abates, int *profundidade);
void gameplay_box();
void title_bosque();

/* Narrativa e Cenas */
void intro(struct BEARER *player, char texto[1001]);
void intro_end(char texto[1001]);
void lottie_1(struct BEARER *player, struct ITENS *item_menu, char texto[1001]);
void vila_1(struct BEARER *player, struct CENAS *cena, char texto[1001]);
void cena_igreja1(struct BEARER *player, struct CENAS *cena, char texto[1001]);
void cena_loja1(struct BEARER *player, struct CENAS *cena, char texto[1001]);
void cena_bar1(struct BEARER *player, struct CENAS *cena, char texto[1001]);
void dialogo(char texto[1001]);

/* Combate, Masmorra e Progressão */
void tutorial(struct BEARER *player, struct MONSTRO_ *bestiario, struct ITENS *item_menu,
              struct BEARER *player_backup, struct MONSTRO_ *bestiario_backup, struct ITENS *itens_backup);
void masmorra(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario,
              ATAQUE *ataques, char texto[1001], int *qtd_monstros);
void profundidade_1(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario,
                    ATAQUE *ataques, char texto[1001], int *abates, int *profundidade, int *qtd_monstros);
void bearer_ataques(struct BEARER *player, struct MONSTRO_ *bestiario_01, ATAQUE *ataques,
                    int *ataque, int *randomnizer, int *chamada, int *turnos, INVENTORY *inventario);
void bestiario_ataques(struct BEARER *player, struct MONSTRO_ *bestiario_01, int *turnos, int *randomnizer);
void bestiario_defendido(struct BEARER *player, struct MONSTRO_ *bestiario_01, int *turnos, int *randomnizer);
void ataque_fera(struct BEARER *player, struct MONSTRO_ *monstro, int *turnos);
void ataque_defendido(struct BEARER *player, struct MONSTRO_ *monstro, int *turnos);
void hp_check(struct BEARER *player);
void item(struct ITENS *item_menu, struct BEARER *player, struct MONSTRO_ *monstro, int *turnos);
void lvlup(struct BEARER *player, int qtd_exp, struct ITENS *item_menu);
void lvlup_01(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario, int *randomnizer);
void retry(struct BEARER *player, struct MONSTRO_ *bestiario, struct ITENS *item_menu, int *turnos,
           struct BEARER *player_backup, struct MONSTRO_ *bestiario_backup, struct ITENS *itens_backup);

/* Cenários ASCII e Controle de Console */
void cenario_cabana();
void cenario_vila();
void cenario_igreja();
void cenario_bar();
void cenario_loja();
void cenario_bosque();
void gotoxy(int x, int y);
void limpar();
void limpar_cenario();

/* =========================================================================
 * FUNÇÃO PRINCIPAL (MAIN)
 * ========================================================================= */

int main()
{
    struct ITENS item_menu;
    item_menu.frasco_vida = 5;
    item_menu.frasco_vida_max = 5;
    item_menu.frasco_stam = 5;
    item_menu.frasco_stam_max = 5;
    item_menu.bala_prata = 1;
    item_menu.wolfsbane = 10;

    INVENTORY inventario[] =
    {
        {"Frasco Vital", 20, 5, 5, 1},
        {"Frasco de Vigor", 10, 5, 5, 1},
        {"Bala de Prata", 25, 1, 5, 1}
    };

    ARMA armas[] =
    {
        {"Espada Simples", 0},
        {"Martelo de Ferro Fundido", 5},
        {"Foice de Aço", 10},
        {"Machado de Titânio", 15},
        {"Espada de Prata", 20}
    };

    MANTO mantos[] =
    {
        {"Manto Simples", 0}
    };

    PISTOLA pistolas[] =
    {
        {"Pistola Simples", 0}
    };

    ATAQUE ataques[] =
    {
        {"Ataque Simples", 15, 2},
        {"Golpe Forte", 20, 3},
        {"Corte Fatal", 30, 5}
    };

    struct BEARER player;
    player.hp = 50;
    player.hp_max = 50;
    player.stam = 10;
    player.stam_max = 10;
    player.atk = 1;
    player.dmg = 10;
    player.nivel = 1;
    player.exp = 0;
    player.exp_max = 15;
    player.coins = 0;
    player.arma_equipada = armas[0];
    player.manto_equipado = mantos[0];
    player.pistola_equipada = pistolas[0];

    MONSTRO bestiario[] =
    {
        {"A Besta", 70, 70, 15, 0, 0}
    };

    MONSTRO bestiario_01[] =
    {
        {"Lobo-filhote", 100, 100, 20, 15, 10},
        {"Corvo Faminto", 50, 50, 20, 15, 10}
    };

    int qtd_monstros = sizeof(bestiario_01) / sizeof(bestiario_01[0]);

    struct BEARER player_backup = player;
    struct MONSTRO_ bestiario_backup = *bestiario;
    struct ITENS itens_backup = item_menu;

    struct CENAS cena;
    cena.igreja = 0;
    cena.loja = 0;
    cena.bar = 0;

    srand(time(NULL));

    char texto[1001];

    // title_screen(&player);
    // intro(&player, texto);
    // tutorial(&player, &bestiario[0], &item_menu, &player_backup, &bestiario_backup, &itens_backup);
    // intro_end(texto);
    // lottie_1(&player, &item_menu, texto);
    // vila_1(&player, &cena, texto);

    masmorra(&player, bestiario_01, inventario, ataques, texto, &qtd_monstros);

    return 0;
}

/* =========================================================================
 * SISTEMA DE DIÁLOGO E COMBATE DO TUTORIAL
 * ========================================================================= */

void dialogo(char texto[1001])
{
    for (int i = 0; texto[i] != '\0'; i++)
    {
        printf("%c", texto[i]);
        fflush(stdout);
        Sleep(30);
    }

    getchar();
}

void ataque_fera(struct BEARER *player, struct MONSTRO_ *bestiario, int *turnos)
{
    if (*turnos == 2)
    {
        printf("%s se prepara para um ataque feroz.\n\n", bestiario->nome);
        (*turnos)++;
        getchar();
    }
    else if (*turnos == 3)
    {
        player->hp -= (bestiario->dmg + 5);
        hp_check(player);
        (*turnos) = 0;

        printf("%s desfere um ataque crítico em sua direção. Você tem %d de HP\n\n",
               bestiario->nome, player->hp);
        getchar();
    }
    else
    {
        player->hp -= bestiario->dmg;
        hp_check(player);

        printf("%s desfere um ataque feroz em sua direção. Você tem %d de HP\n\n",
               bestiario->nome, player->hp);
        (*turnos)++;
        getchar();
    }
}

void ataque_defendido(struct BEARER *player, struct MONSTRO_ *bestiario, int *turnos)
{
    if (*turnos == 2)
    {
        printf("%s se prepara para um ataque feroz.\n\n", bestiario->nome);
        (*turnos)++;
        getchar();
    }
    else if (*turnos == 3)
    {
        player->hp -= ((bestiario->dmg + 5) / 4);
        hp_check(player);
        (*turnos) = 0;

        printf("%s desfere um ataque crítico em sua direção. Você tem %d de HP\n\n",
               bestiario->nome, player->hp);
        getchar();
    }
    else
    {
        player->hp -= (bestiario->dmg / 3);
        hp_check(player);

        printf("%s desfere um ataque feroz em sua direção. Você tem %d de HP\n\n",
               bestiario->nome, player->hp);
        (*turnos)++;
        getchar();
    }
}

void hp_check(struct BEARER *player)
{
    if (player->hp < 0)
    {
        player->hp = 0;
    }
}

void item(struct ITENS *item_menu, struct BEARER *player, struct MONSTRO_ *bestiario, int *turnos)
{
    int itens;

    scanf("%d", &itens);
    switch (itens)
    {
        case 1:
            if (item_menu->frasco_vida == 0)
            {
                printf("Você nao possui frascos de vida.\n");
                getchar();
                getchar();
                break;
            }
            else
            {
                printf("Você utilizou um frasco vital. Você recuperou 20 de HP.\n");
                player->hp += 20;

                if (player->hp > player->hp_max)
                {
                    player->hp = player->hp_max;
                }

                printf("HP atual: %d\n", player->hp);
                item_menu->frasco_vida--;
                getchar();
                getchar();
            }

            ataque_fera(player, bestiario, turnos);
            break;

        case 2:
            if (item_menu->frasco_stam == 0)
            {
                printf("Você nao possui frascos de stamina.\n");
                getchar();
                getchar();
                break;
            }
            else
            {
                printf("Você utilizou um frasco de vigor. Voce recuperou 5 de stamina.\n");
                player->stam += 5;

                if (player->stam > player->stam_max)
                {
                    player->stam = player->stam_max;
                }

                printf("Stamina atual: %d\n", player->stam);
                item_menu->frasco_stam--;
                getchar();
                getchar();
            }

            ataque_fera(player, bestiario, turnos);
            break;

        case 3:
            if (item_menu->bala_prata == 0)
            {
                printf("Você nao possui balas de prata.\n");
                getchar();
                getchar();
                break;
            }
            else
            {
                printf("Você utilizou uma \033[34mBALA DE PRATA\033[0m. Você desfere um golpe crítico na besta.\n");
                getchar();
                getchar();

                bestiario->hp -= 25;
                item_menu->bala_prata--;

                if (bestiario->hp <= 0)
                {
                    printf("\033[31mPRESA ABATIDA. VOCÊ FARMOU AURA.\033[0m\n\n");
                    Sleep(2000);
                    lvlup(player, 15, item_menu);
                    Sleep(3000);
                    system("cls");
                    break;
                }

                ataque_fera(player, bestiario, turnos);
                break;
            }
    }
}

void lvlup(struct BEARER *player, int qtd_exp, struct ITENS *item_menu)
{
    player->exp += qtd_exp;

    while (player->exp >= player->exp_max)
    {
        player->exp -= player->exp_max;
        player->exp_max *= 2;
        player->nivel += 1;

        player->hp_max += 10;
        player->stam_max += 5;
        player->dmg += 2;
        player->atk += 0.5;

        item_menu->frasco_vida_max += 1;
        item_menu->frasco_stam_max += 1;

        printf("\033[33mVocê subiu de nível! Agora você está no nível %d.\n\n\033[0m", player->nivel);
    }
}

void lvlup_01(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario, int *randomnizer)
{
    player->exp += bestiario_01[(*randomnizer)].exp;

    while (player->exp >= player->exp_max)
    {
        player->exp -= player->exp_max;
        player->exp_max *= 2;
        player->nivel += 1;

        player->hp_max += 10;
        player->stam_max += 5;
        player->dmg += 2;
        player->atk += 0.5;

        for (int i = 0; i <= 2; i++)
        {
            inventario[i].qtd_max += 1;
        }

        printf("\033[33mVocê subiu de nível! Agora você está no nível %d.\n\n\033[0m", player->nivel);
    }
}

void retry(struct BEARER *player, struct MONSTRO_ *bestiario, struct ITENS *item_menu, int *turnos,
           struct BEARER *player_backup, struct MONSTRO_ *bestiario_backup, struct ITENS *itens_backup)
{
    *player = *player_backup;
    *bestiario = *bestiario_backup;
    *item_menu = *itens_backup;
    (*turnos) = 0;
}

/* =========================================================================
 * CENÁRIOS EM ARTE ASCII
 * ========================================================================= */

void cenario_cabana()
{
    printf("╔════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║   \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    / \\    /   ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════════╝\n");
    printf("  ╔══════╗                                                     ╔════════╗                         \n");
    printf("  ║ XII  ║                                                     ║==|==|==║     +--------+          \n");
    printf("  ║◄ ○ ► ║                                          .          ║##|##|##║     ║  ║  ║  ║          \n");
    printf("  ║  VI  ║      ()___                              /#\\         ║==|==|==║     ║--+--+--║         \n");
    printf("  ╠══════╣    ()//__/)═════════════════()        __║_║__       ║##|##|##║     ║  ║  ║  ║       ║  \n");
    printf("  ║  ||  ║    ║║(___)//#/_/#/_/#/_/#()/║║       ║_o_║_o_║      ║==|==|==║     +--------+  _____║  \n");
    printf("  ║  ||  ║    ║║----|#| |#|_|#|_|#|_║║ ║║       ║___o___║      ║##|##|##║                /_____║  \n");
    printf("  ║ (██) ║    ║║____|_|#|_|#|_|#|_|#║║/║║       ║___o___║      ║==|==|==║                ║     ║  \n");
    printf("  ║══════║    ║║    |#|_|#|_|#|_|#|_║║           ║║   ║║       ║════════║                ║     ║  \n");
    printf("                                                                                                  \n");
    printf("══════════════════════════════════════════════════════════════════════════════════════════════════\n\n\n");
}

void cenario_vila()
{
    limpar_cenario();
    gotoxy(0, 0);
    printf("══════════════════════════════════════════════════════════════════════════════════════════════\n");
    printf("                                                                                        \n");
    printf("           / \\                 (   )  ( )                                                  \n");
    printf("          /   \\                  |     |                                                   \n");
    printf("         /_XII_\\              ══╦╩╦══  |                    /~~ ~~\\           /\\             \n");
    printf("         ║ I  I║                ║ ║   ╔╩╗                  /~~   ~~\\         /  \\            \n");
    printf("         ║_VI__║    ══╦══       ║ ║  ║   ║       _||_      {  0    }        /____\\           \n");
    printf("         ║ ||  ║      ║         ║ ║ ║ ╬ ╬ ║      \\  /       \\   0 /         ║ [] ║           \n");
    printf("         ║     ║      ║         ║ ║║       ║      ||         \\_║_/          ║    ║    ══╦══  \n");
    printf("        ╔╩═════╩╗     ║         ╠══════════╣      ||           ║            ║ [] ║      ║    \n");
    printf("        ║ ╔═══╗ ║    (║)        ║ ╬ ║ ╔═╗ ╬║      ||           ║            ║    ║     (║)   \n");
    printf("        ║ ║   ║ ║     ║         ║   ║ ║ ║  ║    __||__         ║            ║ ╔╗ ║      ║    \n");
    printf("╔═══════╩═╩═══╩═╩═════╩═════════╩═══╩═╩═╩══╩════╩════╩═════════╩════════════╩═╩╩═╩══════╩════╗\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════╝\n\n\n");
}

void cenario_igreja()
{
    printf("╔════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║          /║\\                _   _                ,─-─.                _   _            /║\\     ║\n");
    printf("║         / ║ \\              | | | |              /  ┼  \\              | | | |          / ║ \\    ║\n");
    printf("║        /==‡==\\           ══╧╧═══╧╧══           ║  _|_  ║           ══╧╧═══╧╧══       /==‡==\\   ║\n");
    printf("║       │ [═╬═] │             | ┼ |              ║   |   ║              | ┼ |          │[═╬═]│   ║\n");
    printf("║       │   ║   │        _═══╩═════╩═══_         ║  (║)  ║         _═══╩═════╩═══_     │  ║  │   ║\n");
    printf("║       │___║___│       [_______________]     _.-┴───┴───┴-._     [_______________]    │__║__│   ║\n");
    printf("║    ===╩═══╩═══╩===    │  |_| |_| |_|  │    |_______________|    │  |_| |_| |_|  │   ═╩══╩══╩═  ║\n");
    printf("║                       │_______________│    │   _       _   │    │_______________│              ║\n");
    printf("║  ______     ______    [===============]    │  |_|     |_|  │    [===============]    ______    ║\n");
    printf("║  │  ═╦═│    │  ═╦═│         | | |          │               │          | | |          │  ═╦═│   ║\n");
    printf("║  └───╨─┘    └───╨─┘         | | |          |_______________|          | | |          └───╨─┘   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n\n");

    getchar();
}

void cenario_bar()
{
    printf("╔═══════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║    _                                  _               _                                   _   ║\n");
    printf("║   (║)                                (║)             (║)                                 (║)  ║\n");
    printf("║   ═╬═                                ═╬═             ═╬═                                 ═╬═  ║\n");
    printf("║         _═══_          _═══_                                     _═══_          _═══_         ║\n");
    printf("║        [_____]        [_____]                                   [_____]        [_____]        ║\n");
    printf("║       │ ┼ │ ┼ │      │ ┼ │ ┼ │     ══╧╧═══╧╧═════╧╧═══╧╧══     │ ┼ │ ┼ │      │ ┼ │ ┼ │       ║\n");
    printf("║       │_║_│_║_│      │_║_│_║_│       │  |_|  |_|  |_|  │       │_║_│_║_│      │_║_│_║_│       ║\n");
    printf("║      ═╩═╩═══╩═╩═    ═╩═╩═══╩═╩═      │_________________│      ═╩═╩═══╩═╩═    ═╩═╩═══╩═╩═      ║\n");
    printf("║                                                                                               ║\n");
    printf("║      [===|_|=====================|_|=====================|_|=====================|_|===]      ║\n");
    printf("║                  │  _   _  │             │  _   _  │              │  _   _  │                 ║\n");
    printf("║                  │ | | | | │             │ | | | | │              │ | | | | │                 ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════════════════════╝\n");
}

void cenario_loja()
{
    printf("╔═══════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║      _                                        _        ▄▄▄▄▄__________       ▄▄▄▄▄__________      ║\n");
    printf("║     (║)      ╔═════════════════════════╗     (║)      [___═══#_______]─►    [___═══#_______]─►    ║\n");
    printf("║     ═╬═      ║    ▄▄▄▄▄__________      ║     ═╬═                                                  ║\n");
    printf("║     /│\\      ║   [___═══#_______]─►    ║             ╔════════════════════════════════════════╗   ║\n");
    printf("║     ─┼─      ║                         ║      ▲      ║    ▲         ▲        __▲__      †     ║   ║\n");
    printf("║      │       ║     ╔═════════════╗     ║     [║]     ║    ║        /│\\      /  ║  \\     ║     ║   ║\n");
    printf("║     _│_      ║     ║ |_| |_| |_| ║     ║      ║      ║    ║       ──┼──    (   ║   )   _#_    ║   ║\n");
    printf("║     ║║║      ╠═════╩═════════════╩═════╣      ║      ║  ══╬══       │       \\__║__/    ═╬═    ║   ║\n");
    printf("║     ███      ║ ══╦═════════════════╦══ ║-----_║_-----║    ║        _│_         ║        ║     ║   ║\n");
    printf("║              ║   ║ ╔═════════════╗ ║   ║             ║    ║       (║║║)        ║        ▼     ║   ║\n");
    printf("║              ║   ║ ╚═════════════╝ ║   ║             ║    ▼        ███         ▼              ║   ║\n");
    printf("║              ║   ╚═════════════════╝   ║             ╚════════════════════════════════════════╝   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════════════════════════╝\n");
}

void cenario_bosque()
{
    gotoxy(0, 0);
    printf("════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════\n");
    printf("              ░░▒▒▓▓████▓▓▒▒░░                     ░░▒▒▓▓████▓▓▒▒░░                         ░░▒▒▓▓████▓▓▒▒░░                          ░░▒▒▓▓████▓▓▒▒░░  \n");
    printf("        ▲            ▲          ░░   ( )            ▲            ▲          /\\         ░░     ( )        ▲            ▲            ░░           ▲    \n");
    printf("       /║\\          /▓\\        ▒▒░░ (   )          /║\\          /▓\\        /▓▓\\       ▒▒░░   (   )      /║\\          /▓\\          ▒▒░░         /║\\\n");
    printf("      /▓▓▓\\        /▓▓▓\\      ▒▒▒▒░░  ║           /▓▓▓\\        /▓▓▓\\      /▓▓▓▓\\     ▒▒▒▒░░    ║       /▓▓▓\\        /▓▓▓\\        ▒▒▒▒░░       /▓▓▓\\\n");
    printf("     /▓▓▓▓▓\\      /▒▒▒▒▒\\      ♣ ♣    ║          /▓▓▓▓▓\\      /▒▒▒▒▒\\    /▓▓▓▓▓▓\\     ♣ ♣      ║      /▓▓▓▓▓\\      /▒▒▒▒▒\\        ♣ ♣        /▓▓▓▓▓\\\n");
    printf("    /▒▒▒▒▒▒▒\\    /░░░░░░░\\    ♣♣♣♣♣   ║         /▒▒▒▒▒▒▒\\    /░░░░░░░\\  /▓▓▓▓▓▓▓▓\\   ♣♣♣♣♣     ║     /▒▒▒▒▒▒▒\\    /░░░░░░░\\      ♣♣♣♣♣      /▒▒▒▒▒▒▒\\\n");
    printf("   /░░░░░░░░░\\    ║ ╬ ╬ ║    ♣♣♣♣♣♣♣  ║        /░░░░░░░░░\\    ║ ╬ ╬ ║   ║  ╬  ╬  ║  ♣♣♣♣♣♣♣    ║    /░░░░░░░░░\\    ║ ╬ ╬ ║      ♣♣♣♣♣♣♣    /░░░░░░░░░\\\n");
    printf("       ║║          ║ ║ ║      ║║║║║   ║            ║║          ║ ║ ║    ║  ║  ║  ║   ║║║║║     ║        ║║          ║ ║ ║        ║║║║║         ║║       \n");
    printf("       ║║          ║ ║ ║      ║║║║║   ║            ║║          ║ ║ ║    ║  ║  ║  ║   ║║║║║     ║        ║║          ║ ║ ║        ║║║║║         ║║       \n");
    printf("═══════╩╩══════════╬═╬═╬══════╬╬╬╬╬═══╩════════════╩╩══════════╬═╬═╬════╬══╬══╬══╬═══╬╬╬╬╬═════╩════════╩╩══════════╬═╬═╬════════╬╬╬╬╬═════════╩╩═══════\n");
    printf("▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒\n");
}

void title_bosque()
{
    printf("                          ╔════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("                          ║      ███████        ███████████     ███████     █████████     ██████   █████  ███████████████  ║\n");
    printf("                          ║    ███░░░░░███     ░░███░░░░░███  ███░░░░░███  ███░░░░░███  ███░░░░███░░███  ░░███░░███░░░░░█  ║\n");
    printf("                          ║   ███     ░░███     ░███    ░███ ███     ░░███░███    ░░░  ███    ░░███░███   ░███ ░███  █ ░   ║\n");
    printf("                          ║  ░███      ░███     ░██████████ ░███      ░███░░█████████ ░███     ░███░███   ░███ ░██████     ║\n");
    printf("                          ║  ░███      ░███     ░███░░░░░███░███      ░███ ░░░░░░░░███░███   ██░███░███   ░███ ░███░░█     ║\n");
    printf("                          ║  ░░███     ███      ░███    ░███░░███     ███  ███    ░███░░███ ░░████ ░███   ░███ ░███ ░   █  ║\n");
    printf("                          ║   ░░░███████░       ███████████  ░░░███████░  ░░█████████  ░░░██████░██░░████████  ██████████  ║\n");
    printf("                          ║     ░░░░░░░        ░░░░░░░░░░░     ░░░░░░░     ░░░░░░░░░     ░░░░░░ ░░  ░░░░░░░░  ░░░░░░░░░░   ║\n");
    printf("                          ╚════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n\n\n\n\n");

    printf("                                                           Pressione ENTER para continuar.\n\n");
    getchar();
}

/* =========================================================================
 * HUD E INTERFACE DE COMBATE DA MASMORRA
 * ========================================================================= */

void menu_gameplay(struct BEARER *player, INVENTORY *inventario, int *abates, int *profundidade)
{
    printf("╔══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                HP:  [   /   ]    ║      Balas de Prata:  [    ]    ║               Coroas: [    ]    ║       Arma:                                   ║\n");
    printf("║              STAM:  [   /   ]    ║      Frascos vitais:  [    ]    ║           Profundeza: [    ]    ║      Manto:                                   ║\n");
    printf("║               EXP:  [   /   ]    ║    Frascos de vigor:  [    ]    ║    Inimigos abatidos: [    ]    ║    Pistola:                                   ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");

    gotoxy(24, 13); printf("%d", player->hp);
    gotoxy(27, 13); printf("%d", player->hp_max);
    gotoxy(24, 14); printf("%d", player->stam);
    gotoxy(27, 14); printf("%d", player->stam_max);
    gotoxy(24, 15); printf("%d", player->exp);
    gotoxy(27, 15); printf("%d", player->exp_max);

    gotoxy(61, 13); printf("%d", inventario[2].qtd);
    gotoxy(61, 14); printf("%d", inventario[0].qtd);
    gotoxy(61, 15); printf("%d", inventario[1].qtd);

    gotoxy(95, 13); printf("%d", player->coins);
    gotoxy(95, 14); printf("0%d", *profundidade);
    gotoxy(95, 15); printf("%d", *abates);

    gotoxy(117, 13); printf("%s", player->arma_equipada.nome);
    gotoxy(117, 14); printf("%s", player->manto_equipado.nome);
    gotoxy(117, 15); printf("%s\n", player->pistola_equipada.nome);

    gameplay_box();
}

void gameplay_box()
{
    gotoxy(0, 16);
    printf("║══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════║\n");
    printf("║░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░█▀█░░▄▀▄░█░█░█▀▀░░█░█░█▀█░█▀▀░█▀▀░░█▀▄░█▀▀░█▀▀░█▀▀░▀▀█░█▀█░░█▀▀░█▀█░▀▀█░█▀▀░█▀▄░▀▀█░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░║\n");
    printf("║░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░█░█░░█\\█░█░█░█▀▀░░▀▄▀░█░█░█░░░█▀▀░░█░█░█▀▀░▀▀█░█▀▀░░░█░█▀█░░█▀▀░█▀█░▄▀░░█▀▀░█▀▄░░▀░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░║\n");
    printf("║░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░▀▀▀░░░▀\\░▀▀▀░▀▀▀░░░▀░░▀▀▀░▀▀▀░▀▀▀░░▀▀░░▀▀▀░▀▀▀░▀▀▀░▀▀░░▀░▀░░▀░░░▀░▀░▀▀▀░▀▀▀░▀░▀░░▀░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("║                                                                                                                                                      ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");
}

void bearer_ataques(struct BEARER *player, struct MONSTRO_ *bestiario_01, ATAQUE *ataques, int *ataque,
                    int *randomnizer, int *chamada, int *turnos, INVENTORY *inventario)
{
    if (player->stam >= ataques[(*ataque - 1)].stam_cost)
    {
        gotoxy(0, 26);
        printf("║                                                             Você deferiu um %s!\n\n", ataques[(*ataque - 1)].nome);

        player->stam -= ataques[(*ataque - 1)].stam_cost;
        bestiario_01[(*randomnizer)].hp -= player->arma_equipada.dmg + (ataques[(*ataque - 1)].dmg * player->atk);

        if (bestiario_01[(*randomnizer)].hp <= 0)
        {
            getchar();
            gotoxy(0, 28);
            printf("║                                                              Você derrotou %s!\n\n", bestiario_01[(*randomnizer)].nome);
            printf("║                                                           Você obteve %d coroas e %d de EXP!\n\n",
                   bestiario_01[(*randomnizer)].coins, bestiario_01[(*randomnizer)].exp);

            player->coins += bestiario_01[(*randomnizer)].coins;
            player->exp += bestiario_01[(*randomnizer)].exp;

            gotoxy(54, 32);
            lvlup_01(player, bestiario_01, inventario, randomnizer);

            bestiario_01[(*randomnizer)].hp = bestiario_01[(*randomnizer)].hp_max;
            (*chamada) = 0;
        }
        else
        {
            bestiario_ataques(player, bestiario_01, turnos, randomnizer);
        }
    }
    else
    {
        gotoxy(0, 26);
        printf("║                                                          Você não possui stamina o bastante!");
    }

    getchar();
}

void bestiario_ataques(struct BEARER *player, struct MONSTRO_ *bestiario_01, int *turnos, int *randomnizer)
{
    if (*turnos == 2)
    {
        printf("║                                                    %s se prepara para um ataque feroz.\n\n",
               bestiario_01[(*randomnizer)].nome);
        (*turnos)++;
    }
    else if (*turnos == 3)
    {
        player->hp -= (bestiario_01[(*randomnizer)].dmg + 5);
        hp_check(player);
        (*turnos) = 0;

        printf("║                                                %s desfere um ataque crítico em sua direção.\n\n",
               bestiario_01[(*randomnizer)].nome);
    }
    else
    {
        player->hp -= bestiario_01[(*randomnizer)].dmg;
        hp_check(player);

        printf("║                                                 %s desfere um ataque feroz em sua direção.\n\n",
               bestiario_01[(*randomnizer)].nome);
        (*turnos)++;
    }
}

void bestiario_defendido(struct BEARER *player, struct MONSTRO_ *bestiario_01, int *turnos, int *randomnizer)
{
    if (*turnos == 2)
    {
        printf("║                                                    %s se prepara para um ataque feroz.\n\n",
               bestiario_01[(*randomnizer)].nome);
        (*turnos)++;
        getchar();
    }
    else if (*turnos == 3)
    {
        player->hp -= ((bestiario_01[(*randomnizer)].dmg + 5) / 4);
        hp_check(player);
        (*turnos) = 0;

        printf("║                                                %s desfere um ataque crítico em sua direção.",
               bestiario_01[(*randomnizer)].nome);
        getchar();
    }
    else
    {
        player->hp -= (bestiario_01[(*randomnizer)].dmg / 3);
        hp_check(player);

        printf("║                                                 %s desfere um ataque feroz em sua direção.",
               bestiario_01[(*randomnizer)].nome);
        (*turnos)++;
        getchar();
    }
}

/* =========================================================================
 * CONTROLE DE CURSOR E LIMPEZA DE TELA
 * ========================================================================= */

void gotoxy(int x, int y)
{
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void limpar()
{
    gotoxy(0, 16);
    for (int i = 0; i < 22; i++)
    {
        printf("                                                                                                                        \n");
    }
}

void limpar_cenario()
{
    gotoxy(0, 0);
    for (int i = 0; i < 18; i++)
    {
        printf("                                                                                                                                   \n");
    }
}

/* =========================================================================
 * TELAS INICIAIS E MENUS DO JOGO
 * ========================================================================= */

void title_screen(struct BEARER *player)
{
    Sleep(500);

    printf("                               ╔════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("                               ║   █████       █████ █████ █████   ████ ██████████ █████    ███████     █████████   ║\n");
    printf("                               ║  ░░███       ░░███ ░░███ ░░███   ███░ ░░███░░░░░█░░███   ███░░░░░███  ███░░░░░███  ║\n");
    printf("                               ║   ░███        ░░███ ███   ░███  ███    ░███  █ ░  ░███  ███     ░░███░███    ░░░   ║\n");
    printf("                               ║   ░███         ░░█████    ░███████     ░██████    ░███ ░███      ░███░░█████████   ║\n");
    printf("                               ║   ░███          ░░███     ░███░░███    ░███░░█    ░███ ░███      ░███ ░░░░░░░░███  ║\n");
    printf("                               ║   ░███      █    ░███     ░███ ░░███   ░███ ░   █ ░███ ░░███     ███  ███    ░███  ║\n");
    printf("                               ║   ███████████    █████    █████ ░░████ ██████████ █████ ░░░███████░  ░░█████████   ║\n");
    printf("                               ║  ░░░░░░░░░░░    ░░░░░    ░░░░░   ░░░░ ░░░░░░░░░░ ░░░░░    ░░░░░░░     ░░░░░░░░░    ║\n");
    printf("                               ╚════════════════════════════════════════════════════════════════════════════════════╝\n\n\n\n\n\n");

    Sleep(1500);
    printf("                                \"Profundamente nesse espreitar da escuridão, tempo fiquei ali, perguntando, temendo,\n");
    printf("                          duvidando, sonhando sonhos que nenhum mortal jamais se atreveu a sonhar antes.\" - Edgar Allan Poe\n\n\n");
    Sleep(3000);
    printf("\n\n\n");
    printf("                                                           Pressione ENTER para continuar\n\n");
    getchar();
    menu_inicial(player);
}

void menu_inicial(struct BEARER *player)
{
    int menu;

    gotoxy(0, 29);
    for (int i = 0; i < 8; i++)
    {
        printf("                                                                                                                                 \n");
    }

    gotoxy(0, 12);
    printf("                                                                                                                                 \n");
    printf("                                                                                                                                 \n");
    printf("                                ╔══════════════════════════════════════════════════════════════════════════════════╗             \n");
    printf("                                ║                                                                                  ║             \n");
    printf("                                ║   [1] Novo Jogo                                                                  ║             \n");
    printf("                                ║                                                                                  ║             \n");
    printf("                                ║   [2] Carregar Jogo                                                              ║             \n");
    printf("                                ║                                                                                  ║             \n");
    printf("                                ║   [3] Creditos                                                                   ║             \n");
    printf("                                ║                                                                                  ║             \n");
    printf("                                ║   [0] Sair                                                                       ║             \n");
    printf("                                ║                                                                                  ║             \n");
    printf("                                ╚══════════════════════════════════════════════════════════════════════════════════╝             \n");
    printf("                                                                                                                                 \n");
    printf("                                                                                                                                 \n");
    printf("                                                                                                                                 \n");
    printf("                                                                                                                                 \n");
    gotoxy(0, 29);
    printf("                                                                Escolha uma opcao: ");

    scanf("%d", &menu);
    getchar();

    switch (menu)
    {
        case 1:
            system("cls");
            return;

        case 2:
            carregar_jogo(player);
            getchar();
            menu_inicial(player);
            break;

        case 3:
            creditos();
            getchar();
            menu_inicial(player);
            break;

        case 0:
            system("cls");
            title_screen(player);
            break;
    }
}

void carregar_jogo(struct BEARER *player)
{
    gotoxy(0, 12);
    printf("                                ╔══════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("                                ║                                                                                  ║\n");
    printf("                                ║                                   CARREGAR JOGO                                  ║\n");
    printf("                                ║                                                                                  ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║                                 selecione um save                                ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║     SLOT     ║    PERSONAGEM     ║     NÍVEL    ║     TEMPO      ║     DATA      ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║      ...     ║        ...        ║     ...      ║      ...       ║     ...       ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║      ...     ║        ...        ║     ...      ║      ...       ║     ...       ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║      ...     ║        ...        ║     ...      ║      ...       ║     ...       ║\n");
    printf("                                ╚══════════════════════════════════════════════════════════════════════════════════╝\n");
    printf("                                ╔══════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("                                ║                                  DETALHES DO SAVE                                ║\n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║\n");
    printf("                                ║ Personagem: ...                         ║  Arma:                                 ║\n");
    printf("                                ║ Nivel:      ...                         ║  Manto:                                ║\n");
    printf("                                ║ HP:         [ ? / ? ]                   ║  Coroas: --                            ║\n");
    printf("                                ║ XP:         [ ? ]                       ║  Localização: --                       ║\n");
    printf("                                ╚══════════════════════════════════════════════════════════════════════════════════╝\n\n\n");
    printf("                                                            Pressione ENTER para voltar");
}

void creditos()
{
    gotoxy(0, 14);
    printf("                                ╔══════════════════════════════════════════════════════════════════════════════════╗            \n");
    printf("                                ║                                                                                  ║            \n");
    printf("                                ║                                C R É D I T O S                                   ║            \n");
    printf("                                ║                                                                                  ║            \n");
    printf("                                ║══════════════════════════════════════════════════════════════════════════════════║            \n");
    printf("                                ║                                                                                  ║            \n");
    printf("                                ║                        PROGRAMAÇÃO, DESIGN E NARRATIVA:                          ║            \n");
    printf("                                ║                                                                                  ║            \n");
    printf("                                ║                            Daniela Santiago Santos.                              ║            \n");
    printf("                                ║                          Maria Sofia Batista Pereira.                            ║            \n");
    printf("                                ║                         Mariana Aparecida Neves Pavani.                          ║            \n");
    printf("                                ║                                                                                  ║            \n");
    printf("                                ╚══════════════════════════════════════════════════════════════════════════════════╝            \n");
    printf("                                                                                                                                \n");
    printf("                                                                                                                                \n");
    printf("                                                                                                                                \n");
    printf("                                                                                                                                \n");
    gotoxy(0, 31);
    printf("                                                            Pressione ENTER para voltar");
}

/* =========================================================================
 * NARRATIVA, TUTORIAL E EXPLORAÇÃO DA VILA
 * ========================================================================= */

void intro(struct BEARER *player, char texto[1001])
{
    printf("\"Esse é o início da sua jornada.\"\n");
    getchar();

    printf("Escolha seu nome: ");
    if (fgets(player->nome, 50, stdin) != NULL)
    {
        player->nome[strcspn(player->nome, "\n")] = '\0';
    }

    printf("\nSilêncio. Escuridão. Seus sentidos não conseguem captar nada a sua volta além de um vento frio que faz seu"
           " corpo estremecer.\n");
    getchar();

    strcpy(texto, "Onde você está? Como acabou aqui?\n");
    dialogo(texto);

    printf("Você tenta se levantar às cegas. Seu corpo está fraco, você sente que suas pernas estão prestes a vacilar, suas mãos"
           " buscam por algo em que se apoiar.");
    getchar();

    printf("\nApós encontrar o que buscava, sua respiração se normaliza enquanto você se apoia contra uma arvore para descansar.\n");
    getchar();

    strcpy(texto, "Alguns segundos se passam, e então você abre os olhos.\n");
    dialogo(texto);

    strcpy(texto, "Sua visão está turva, mas ainda assim... você consegue a ver.");
    dialogo(texto);

    printf("\nSob a luz pálida do luar, você observa olhos famintos brilharem na escuridão.\n");
    getchar();

    strcpy(texto, "\033[31mLentamente... a fera se aproxima.\033[0m\n");
    dialogo(texto);

    strcpy(texto, "\033[31mReunindo suas últimas forças, você agarra a sua espada... e a batalha"
                  " se inicia.\033[0m");
    dialogo(texto);
    system("cls");
}

void tutorial(struct BEARER *player, struct MONSTRO_ *bestiario, struct ITENS *item_menu,
              struct BEARER *player_backup, struct MONSTRO_ *bestiario_backup, struct ITENS *itens_backup)
{
    int turnos = 0, batalha;

    while (player->hp > 0 && bestiario->hp > 0)
    {
        system("cls");
        printf("O QUE VOCE DESEJA FAZER?\n\n[1] ATACAR     [2] DEFENDER     [3] USAR ITEM\n\n");

        scanf("%d", &batalha);
        switch (batalha)
        {
            case 1:
                printf("Você defere um ataque a fera.\n\n");

                bestiario->hp -= player->dmg + (player->atk * 2);
                getchar();

                if (bestiario->hp <= 0)
                {
                    printf("\033[31mPRESA ABATIDA. VOCÊ FARMOU AURA.\033[0m\n\n");
                    Sleep(2000);
                    lvlup(player, 15, item_menu);
                    Sleep(3000);
                    system("cls");
                    break;
                }

                ataque_fera(player, bestiario, &turnos);

                if (player->hp <= 0)
                {
                    printf("\033[31mVOCÊ SUCUMBIU. TENTE NOVAMENTE.\033[0m");
                    retry(player, bestiario, item_menu, &turnos, player_backup, bestiario_backup, itens_backup);
                    getchar();
                    system("cls");
                }
                break;

            case 2:
                printf("Você mantém a sua guarda.\n\n");

                ataque_defendido(player, bestiario, &turnos);
                getchar();

                if (player->hp <= 0)
                {
                    printf("\033[31mVOCÊ SUCUMBIU. TENTE NOVAMENTE.\033[0m");
                    retry(player, bestiario, item_menu, &turnos, player_backup, bestiario_backup, itens_backup);
                    getchar();
                    system("cls");
                }
                break;

            case 3:
                printf("Você possui \033[33m%d frascos de vida, %d frascos de stamina, %d balas de"
                       " prata\033[0m. O que voce deseja usar?\n",
                       item_menu->frasco_vida,
                       item_menu->frasco_stam,
                       item_menu->bala_prata);

                printf("[1] Frasco vital     [2] frasco de vigor      [3] Bala de prata\n\n");

                item(item_menu, player, bestiario, &turnos);

                if (player->hp <= 0)
                {
                    printf("\033[31mVOCÊ SUCUMBIU. TENTE NOVAMENTE.\033[0m");
                    retry(player, bestiario, item_menu, &turnos, player_backup, bestiario_backup, itens_backup);
                    getchar();
                    system("cls");
                }
                break;
        }
    }
}

void intro_end(char texto[1001])
{
    strcpy(texto, "Com muito esforço, você consegue se livrar da fera, mas o embate te leva ao limite.\n");
    dialogo(texto);

    strcpy(texto, "Ao cair de joelhos na terra fria e úmida, suas mãos vão de encontro a um ponto específico no seu"
                  " próprio estômago,\nna tentativa fútil de sanar a ardência que lhe atormenta.\n");
    dialogo(texto);

    strcpy(texto, "Você olha para baixo...\n");
    dialogo(texto);

    strcpy(texto, "\033[31mSuas mãos estão ensanguentadas.\033[0m\n");
    dialogo(texto);

    strcpy(texto, "O fardo que você carrega enfim lhe trouxe a sua ruína.\n");
    dialogo(texto);

    strcpy(texto, "Em questão de segundos, você sente seu rosto se chocar contra a fina camada de neve no"
                  " chão.\n");
    dialogo(texto);

    strcpy(texto, "E por fim, sob a luz pálida do luar, em uma noite tão fria quanto muitas outras que vieram"
                  " antes,\nsua consciência se esvai.");
    dialogo(texto);
    system("cls");
}

void lottie_1(struct BEARER *player, struct ITENS *item_menu, char texto[1001])
{
    strcpy(texto, "...................... A quem pertence esta voz?\n");
    dialogo(texto);

    strcpy(texto, "Sussuros indistintos cortam através das trevas para chegar aos seus ouvidos. Você não sabe porque,"
                  " mas o som distante lhe traz\numa estranha sensação de conforto.\n");
    dialogo(texto);

    strcpy(texto, "A chama da curiosidade se acende em seu peito, trazendo consigo o despertar da mente.\n");
    dialogo(texto);

    printf("???: ");
    strcpy(texto, "Não se apresse para levantar, levei bastante tempo para estancar seu sangramento.\n");
    dialogo(texto);

    printf("???: ");
    strcpy(texto, "Você não corre perigo aqui, então abaixe esta mão nervosa. Você não conseguiria empunhar espada"
                  " alguma neste estado mesmo que a encontrasse.\n");
    dialogo(texto);

    strcpy(texto, "Seus olhos se ajustam a claridade que iradia da lamparina na mesa de cabeceira. E enquanto busca"
                  " por algo que lhe dê indícios de onde você está,\nvocê a vê sentada em uma cadeira próxima a janela.\n");
    dialogo(texto);
    system("cls");

    cenario_cabana();

    Sleep(2000);

    printf("\033[33m%s:\033[0m quem é você?\n", player->nome);
    getchar();

    printf("???: ");
    strcpy(texto, "Meu nome é Charlotte. Mas pode me chamar de Lottie.\n");
    dialogo(texto);

    printf("\033[35mLottie:\033[0m ");
    strcpy(texto, "Te achei na floresta enquanto buscava por... bem, não é da sua conta. Mas já que lhe ajudei,\nacho"
                  " que você poderia me contar o que fazia naquele lugar e o que aconteceu com você.\n");
    dialogo(texto);

    printf("\033[33m%s:\033[0m Não há tempo para isso. Devo voltar e terminar o meu trabalho.\n", player->nome);
    getchar();

    printf("\033[35mLottie:\033[0m ");
    strcpy(texto, "E que trabalho é esse, afinal?..... Esquece, sei que não vai me contar.\n");
    dialogo(texto);

    strcpy(texto, "Existe algo além de curiosidade e impertinência nas perguntas de Lottie. Você percebe isso\npelo olhar"
                  " no rosto dela enquanto aguarda suas respostas.\n");
    dialogo(texto);

    strcpy(texto, "Receio? Expectativa?.. Esperança?\n");
    dialogo(texto);

    strcpy(texto, "O que quer que seja, não é a sua prioridade no momento. Seu real propósito lhe aguarda em "
                  "escuridões\nmais profundas do que essa.\n");
    dialogo(texto);

    limpar();

    gotoxy(0, 16);
    strcpy(texto, "Percebendo que não conseguirá nada vindo de você, ela finalmente suspira e se levanta.\n");
    dialogo(texto);

    printf("\033[35mLottie:\033[0m ");
    strcpy(texto, "Tudo bem, não me conte. Mas... aceite isto como um gesto de boa fé. E se cuide lá fora...\nÉ"
                  " perigoso durante essa época do mês.\n");
    dialogo(texto);

    strcpy(texto, "Ela lhe devolve sua espada, e junto dela estão alguns frascos vitais e... uma bala de prata?\n");
    dialogo(texto);

    item_menu->frasco_vida = item_menu->frasco_vida_max;
    item_menu->bala_prata += 1;

    printf("\033[33m%s:\033[0m Espera.. vo-\n\n", player->nome);
    Sleep(1000);

    printf("\033[35mLottie:\033[0m ");
    strcpy(texto, "Não há tempo para isso. Vá, você tem um trabalho a fazer.\n");
    dialogo(texto);

    strcpy(texto, "Enquanto ela sorri por conta da sua confusão, você enfim se levanta e se despede.\n");
    dialogo(texto);

    strcpy(texto, "Você olha para ela uma última vez antes de sair da cabana, e no fundo você se pergunta se a"
                  " verá novamente...");
    dialogo(texto);
    system("cls");
}

void vila_1(struct BEARER *player, struct CENAS *cena, char texto[1001])
{
    int lugares, cenas_1 = 0;

    strcpy(texto, "Após sair da cabana de Lottie, você vaga sem rumo pela noite fria enquanto sua mente percorre todas"
                  " as dúvidas que agora lhe assolam.\n");
    dialogo(texto);

    strcpy(texto, "Quem é ela? Como ela lhe encontrou? Como ela sabe sobre o seu \"trabalho\"?\n");
    dialogo(texto);

    strcpy(texto, "Esses pensamentos lhe consomem de tal forma que você mal percebe seus arredores, apenas o badalar do"
                  " sino de uma igreja próxima\né capaz de lhe arrancar de seus devaneios.");
    dialogo(texto);

    system("cls");
    Sleep(1000);
    cenario_vila();
    getchar();

    gotoxy(0, 16);
    strcpy(texto, "Você olha em volta, e percebe que seu divagar lhe trouxe até uma pequena vila.\n");
    dialogo(texto);

    strcpy(texto, "À sua volta estão algumas construções antigas de aparência decadente, o aspecto simples e abandonado\n"
                  "do lugar afasta a sensação de deslocamento que lhe acompanha na maioria dos lugares.\n");
    dialogo(texto);

    strcpy(texto, "Nesta hora da noite, as luzes das casas se encontram apagadas, mas alguns lugares ainda parecem acordados.\n");
    dialogo(texto);

    limpar();

    while (cenas_1 < 3)
    {
        gotoxy(0, 0);
        cenario_vila();
        gotoxy(0, 16);

        printf("AONDE VOCÊ QUER IR AGORA?\n\n");
        Sleep(500);

        printf("[1] IGREJA.\n");
        printf("[2] LOJA.\n");
        printf("[3] BAR.\n\n");

        scanf("%d", &lugares);
        getchar();

        switch (lugares)
        {
            case 1:
                if (cena->igreja == 1)
                {
                    printf("Você já visitou a igreja. Volte mais tarde.");
                    getchar();
                    limpar();
                }
                else
                {
                    system("cls");
                    cenario_igreja();
                    cena_igreja1(player, cena, texto);
                    limpar();
                    cenas_1 += 1;
                }
                break;

            case 2:
                if (cena->loja == 1)
                {
                    printf("Você já visitou a loja. Volte mais tarde.");
                    getchar();
                    limpar();
                }
                else
                {
                    system("cls");
                    cenario_loja();
                    cena_loja1(player, cena, texto);
                    limpar();
                    cenas_1 += 1;
                }
                break;

            case 3:
                if (cena->bar == 1)
                {
                    printf("Você já visitou o bar. Volte mais tarde.");
                    getchar();
                    limpar();
                }
                else
                {
                    system("cls");
                    cenario_bar();
                    cena_bar1(player, cena, texto);
                    limpar();
                    cenas_1 += 1;
                }
                break;
        }
    }

    system("cls");
    cenario_vila();

    strcpy(texto, "Ao sair do local, você olha em volta e logo percebe que não há mais para onde ir, senão em direção\n"
                  "ao seu destino.\n");
    dialogo(texto);

    strcpy(texto, "Mais uma vez, o familiar peso de sua responsabilidade se instala em seu peito.\n");
    dialogo(texto);

    strcpy(texto, "Você respira fundo.\n");
    dialogo(texto);

    strcpy(texto, "É hora de seguir em frente.\n");
    dialogo(texto);

    system("cls");
    Sleep(1000);
}

void cena_igreja1(struct BEARER *player, struct CENAS *cena, char texto[1001])
{
    gotoxy(0, 16);

    strcpy(texto, "Com passos lentos e cautelosos, você entra na velha estrutura. Algo sobre estar em uma igreja faz\nseu coração"
                  " martelar em seu peito. Sentimentos antigos rastejam para fora de onde foram enterrados.\n");
    dialogo(texto);

    strcpy(texto, "Receio. Medo. Vergonha.\n");
    dialogo(texto);

    strcpy(texto, "Altares empoeirados, velas apagadas, vitrais quebrados e crucifixos caídos tornam o ambiente ao seu\nredor"
                  " tão opressor quanto as memórias que você guarda de-\n");
    dialogo(texto);

    printf("TUM!\n");
    getchar();

    strcpy(texto, "Um barulho misterioso tira você de seus devaneios. Você volta ao mesmo estado de alerta em que se\nencontrava"
                  " mais cedo. Como você não percebeu que não estava só?\n");
    dialogo(texto);

    strcpy(texto, "Você retoma seus passos, dessa vez com mais urgência, e caminha em direção à fonte do ruído.\n");
    dialogo(texto);

    strcpy(texto, "Ao se aproximar de um piano desgastado, você nota alguns papéis espalhados pelo chão ao lado de um\natril caído."
                  " Você está prestes a se perguntar o que poderia tê-los derrubado, mas então você a ouve.\n");
    dialogo(texto);

    printf("???: ");
    strcpy(texto, "Por favor, fique longe.\n");
    dialogo(texto);

    limpar();

    gotoxy(0, 16);
    strcpy(texto, "Uma voz infantil ressoa pela igreja, rompendo o silêncio que a habitava. Você olha na direção da\nvoz e vê uma"
                  " menina que aparenta ter não mais que sete anos. Ela está tremendo. O que faz sozinha\naqui a esta hora?\n");
    dialogo(texto);

    printf("\033[33m%s:\033[0m Não se preocupe, não vou te machucar. Eu prometo. Olha, meu nome é %s. Me diga o seu\ne eu lhe ajudarei a voltar"
           " para casa.\n", player->nome, player->nome);
    getchar();

    printf("???: ");
    strcpy(texto, "... M-Meu nome é Emilie.\n");
    dialogo(texto);

    printf("\033[33m%s:\033[0m Tudo bem, Emilie. Conseguiria explicar para mim onde você mora? Irei te ajudar a retornar\nem segurança.\n",
           player->nome);
    getchar();

    printf("\033[36mEmilie: \033[0m");
    strcpy(texto, "Não posso voltar para casa. Não tem ninguém lá. Tenho que esperar o papai voltar.\n");
    dialogo(texto);

    printf("\033[33m%s:\033[0m Seu pai lhe deixou aqui sozinha? Você sabe onde ele foi?\n", player->nome);
    getchar();

    printf("\033[36mEmilie: \033[0m");
    strcpy(texto, "Ele foi procurar a mamãe. Ele disse que eu ficaria segura aqui na igreja e que voltaria\npara me buscar assim que"
                  " ele a encontrasse.\n");
    dialogo(texto);

    strcpy(texto, "As palavras de Emilie lhe trazem um mau pressentimento. Não é a primeira vez que você se depara\ncom casos assim."
                  " Você torce pelo melhor, apesar de saber como essas histórias geralmente terminam.");
    dialogo(texto);

    limpar();

    gotoxy(0, 16);
    strcpy(texto, "Você suspira e se aproxima dela lentamente enquanto pensa no que dizer. Palavra alguma parece\nser o bastante."
                  " Não há nada neste velho idioma que possa tornar qualquer parte disso aceitável.\n");
    dialogo(texto);

    printf("\033[33m%s:\033[0m Vamos fazer uma promessa. Eu procuro pelos seus pais hoje à noite, mas, se eu não os encontrar,\n"
           "você vem comigo para um lugar mais seguro do que este. O que acha? Prometo dar o meu melhor\npara encontrá-los.\n", player->nome);
    getchar();

    strcpy(texto, "Ela hesita por alguns instantes mas, por fim, parece confiar em você.\n");
    dialogo(texto);

    printf("\033[36mEmilie:\033[0m");
    strcpy(texto, " E-Eu prometo.\n");
    dialogo(texto);

    strcpy(texto, "Não há muita convicção nas palavras de Emilie, mas não há muito mais que você possa esperar dela\nno momento."
                  " Sabendo disso, você a assegura mais uma vez de que retornará, e abandona a igreja antes\nque as lembranças ali escondidas"
                  " possam lhe perseguir para o lado de fora.\n");
    dialogo(texto);

    cena->igreja += 1;
}

void cena_loja1(struct BEARER *player, struct CENAS *cena, char texto[1001])
{
    /* Cena em desenvolvimento */
}

void cena_bar1(struct BEARER *player, struct CENAS *cena, char texto[1001])
{
    /* Cena em desenvolvimento */
}

/* =========================================================================
 * LOOP PRINCIPAL DA MASMORRA (EXPLORAÇÃO E COMBATE)
 * ========================================================================= */

void masmorra(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario,
              ATAQUE *ataques, char texto[1001], int *qtd_monstros)
{
    int abates = 0, profundidade = 1;

    title_bosque();
    system("cls");

    cenario_bosque();
    getchar();

    gotoxy(0, 14);
    strcpy(texto, "Você caminha em direção ao seu destino, e a batalha se inicia mais uma vez.");
    dialogo(texto);

    limpar();

    profundidade_1(player, bestiario_01, inventario, ataques, texto, &abates, &profundidade, qtd_monstros);
}

void profundidade_1(struct BEARER *player, struct MONSTRO_ *bestiario_01, INVENTORY *inventario,
                    ATAQUE *ataques, char texto[1001], int *abates, int *profundidade, int *qtd_monstros)
{
    int batalha = 0, ataque = 0, itens = 0, randomnizer, chamada = 0, turnos = 0;

    while (player->hp > 0)
    {
        gotoxy(0, 12);
        menu_gameplay(player, inventario, abates, profundidade);

        if (chamada == 0)
        {
            randomnizer = rand() % (*qtd_monstros);
            gotoxy(1, 22);
            printf("                                                              %s apareceu!", bestiario_01[randomnizer].nome);
            chamada += 1;
            getchar();
        }

        gotoxy(0, 22);
        printf("║                                           [1] ATACAR              [2] DEFENDER              [3] USAR ITEM                                            ║\n");

        gotoxy(75, 24);
        scanf("%d", &batalha);
        getchar();

        gotoxy(74, 24);
        printf("     ");

        switch (batalha)
        {
            case 1:
                gotoxy(0, 22);
                printf("║                                                                                                                                                      ║");

                gotoxy(0, 22);
                printf("║                                     [1] ATAQUE SIMPLES              [2] GOLPE FORTE              [3] CORTE FATAL                                     ║\n\n");
                printf("║                                                                 Selecione um ataque: ");

                scanf("%d", &ataque);
                getchar();

                if (ataque >= 1 && ataque <= 3)
                {
                    bearer_ataques(player, bestiario_01, ataques, &ataque, &randomnizer, &chamada, &turnos, inventario);
                }
                break;

            case 2:
                gotoxy(0, 24);
                printf("║                                                             Você mantém a sua guarda!\n\n");
                bestiario_defendido(player, bestiario_01, &turnos, &randomnizer);
                break;

            case 3:
                gotoxy(0, 22);
                printf("║                                  [1] FRASCO VITAL              [2] FRASCO DE VIGOR              [3] BALA DE PRATA                                    ║\n");

                gotoxy(75, 24);
                scanf("%d", &itens);
                getchar();

                gotoxy(74, 24);
                printf("     ");

                switch (itens)
                {
                    case 1:
                        if (inventario[itens - 1].qtd >= 1)
                        {
                            inventario[itens - 1].qtd -= inventario[itens - 1].cost;
                            player->hp += inventario[itens - 1].valor;

                            if (player->hp > player->hp_max)
                            {
                                player->hp = player->hp_max;
                            }

                            gotoxy(0, 24);
                            printf("║                                                    Você recuperou %d de HP!", inventario[itens - 1].valor);

                            bestiario_ataques(player, bestiario_01, &turnos, &randomnizer);
                        }
                        else
                        {
                            gotoxy(0, 24);
                            printf("║                                                 Você não possui nenhum %s", inventario[itens - 1].nome);
                        }
                        break;

                    case 2:
                        if (inventario[itens - 1].qtd >= 1)
                        {
                            inventario[itens - 1].qtd -= inventario[itens - 1].cost;
                            player->stam += inventario[itens - 1].valor;

                            if (player->stam > player->stam_max)
                            {
                                player->stam = player->stam_max;
                            }

                            gotoxy(0, 24);
                            printf("║                                                   Você recuperou %d de Stamina!", inventario[itens - 1].valor);

                            bestiario_ataques(player, bestiario_01, &turnos, &randomnizer);
                        }
                        else
                        {
                            gotoxy(0, 24);
                            printf("║                                                 Você não possui nenhum %s", inventario[itens - 1].nome);
                        }
                        break;
                }
                break;
        }
    }
}
