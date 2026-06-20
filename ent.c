#include "config.h"
#include <SDL2/SDL.h>
#include <stdlib.h>
#include "ent.h"

ent* initEnt(int typeI, int hpI, int dmgT){
        ent* e= (ent* )malloc(sizeof(ent));

        e->x= 0;
        e->y= 0;
        e->dir= 0;

	e->hp= hpI;
	e->dmg= dmgI;
	e->type= typeI;

        return e;
}

//ent type table
entType* genTypeTable(SDL_Renderer* renderer){
	entType* table= (ent*)calloc(ENTTYPECOUNT,sizeof(ent));
        //[TYPE 0]
        table[0] = (entType){
                .hp= 50,
		.dmg= 5,
                .h = PLYSIZEY,
                .w = PLYSIZEW,
		.stepSize= 2,
		.txtr= createEntTexture(renderer, 0)
        };
	return table;
}


SDL_Texture* createEntTexture( SDL_Renderer *renderer, int id){

        SDL_Surface* surface = NULL;
        //type 0
        if(id==0){surface = IMG_Load("txtr/ENT1.png");}

        //invalid
        else {
                SDL_Log("Unknown texture id: %d", id);
                return NULL;
        }

        if (!surface) {
                SDL_Log("IMG_Load failed: %s", IMG_GetError());
                return NULL;
        }

        SDL_Texture* plyTxtr= SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        if (!plyTxtr) {
                SDL_Log("SDL_CreateTextureFromSurface failed: %s",
                SDL_GetError());
        }
        return plyTxtr;
}
