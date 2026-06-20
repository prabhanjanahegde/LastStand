#include "player.h"
#include <stdlib.h>
#include "config.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>

player* initPlayer(){
        player* ply= (player* )malloc(sizeof(player));

        ply->x= 0;
        ply->y= 0;
	ply->ofX= 0;
	ply->ofY= 0;

	ply->hp= 100;
	ply->dmg= 25;

        ply->dir= 0;
        ply->stepSize= 2;

	ply->dimension= 2*WHEELRADIUS;
	ply->plySizeX= PLYSIZEX;
	ply->plySizeY= PLYSIZEY;

        return ply;
}


SDL_Texture* createPlayerTexture( SDL_Renderer *renderer, int id){

        SDL_Surface* surface = NULL;
        //ply wheel
        if(id==0){surface = IMG_Load("txtr/PROT_PLY_WHEEL.png");}

        //ply
        else if(id==1){surface = IMG_Load("txtr/PLY.png");}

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

void playerMovement(player* ply, const Uint8* keyboard){
	if(keyboard[SDL_SCANCODE_W]){
		if(ply->ofY>NOFFSETLIMIT){ply->ofY-=OFFSETSTEP;}
		ply->y-=PLYSTEP;
	}
        if(keyboard[SDL_SCANCODE_S]){
                if(ply->ofY<OFFSETLIMIT){ply->ofY+=OFFSETSTEP;}
                ply->y+=PLYSTEP;
        }
        if(keyboard[SDL_SCANCODE_A]){
                if(ply->ofX>NOFFSETLIMIT){ply->ofX-=OFFSETSTEP;}
                ply->x-=PLYSTEP;
        }
        if(keyboard[SDL_SCANCODE_D]){
                if(ply->ofX<OFFSETLIMIT){ply->ofX+=OFFSETSTEP;}
                ply->y+=PLYSTEP;
        }
}
