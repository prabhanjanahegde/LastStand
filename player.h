#include "config.h"
#include <SDL2/SDL.h>

typedef struct player{
        int hp;

        int x;
        int y;
	int ofX;
	int ofY;

	int hp;
	int dmg;

        int stepSize;
        int dir;

        int dimension;
	int plySizeX;
	int plySizeY;

        SDL_Texture* txtr;
        SDL_Texture* wheelTxtr;

} player;

player* initPlayer();
SDL_Texture* createPlayerTexture(SDL_Renderer* renderer, int id);
void playerMovement(player* ply, const Uint8* keyboard);
