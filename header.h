#ifndef HEADER_H
#define HEADER_H

#include <SDL2/SDL.h>
#include "config.h"

//structs
typedef struct{
        int x;
        int y;
        int ofX;
        int ofY;
	int tX;
	int tY;

        int hp;
        int dmg;

        int stepSize;
        int dir;

        int dimension;
        int plySizeX;
        int plySizeY;
	int wheelState;


        SDL_Texture* txtr[PLYTXTRCOUNT];
        SDL_Texture* wheelTxtr[WHEELSTATE];

} player;

typedef struct{
        int x;
        int y;
        int dir;

        int dmg;
        int hp;
        int type;
} ent;

typedef struct{
        int hp;
        int dmg;
        int h;
        int w;
        int stepSize;
	int reductStep;
        SDL_Texture* txtrList[ENTTXTRCOUNT];
} entType;

typedef struct {
        player* ply;

        SDL_Window* window;
        SDL_Renderer* renderer;

        ent entTable[ENTMAX];
        entType* typeTable;

        Uint32 lastM;
        Uint32 lastA;
        Uint32 lastC;

        int running;
        int mId;
        int contact;

	int screenState;
	SDL_Texture* pageTxtr[PAGETXTR];

        SDL_Event event;
} gameState;

//player.h
player* initPlayer(SDL_Renderer* renderer);
SDL_Texture* createPlayerTexture(SDL_Renderer* renderer, int id);
int playerMovement(player* ply, const Uint8* keyboard);

//ent.h
entType* genTypeTable(SDL_Renderer* renderer);
SDL_Texture* createEntTexture( SDL_Renderer *renderer, int id);
void spawnEnt(gameState* game, int i);
void entUpdate(gameState* game, int i);

//SDLHandler.h
void handleEvents(gameState* game);
void render(gameState* game);
void renderPage(gameState* game, int id);
void genPageTxtr(gameState* game);

//gameLoop.h
void gameLoop(void* arg);

#endif
