#include "config.h"
#include <SDL2/SDL.h>

typedef struct entity{
	int x;
	int y;
	int dir;

	int dmg;
	int hp;
	int type;
} ent;

typedef struct entType{
	int hp;
	int dmg;
	int h;
	int w;
	int stepSize;
	SDL_Texture* txtrList[ENTTXTRCOUNT];
} entType;

entType* genTypeTable(SDL_Renderer* renderer);
SDL_Texture* createEntTexture( SDL_Renderer *renderer, int id);
