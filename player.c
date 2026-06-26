#include <stdlib.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>

#include "config.h"
#include "header.h"

player* initPlayer(SDL_Renderer* renderer){
        player* ply= (player* )malloc(sizeof(player));

        ply->x= 0;
        ply->y= 0;
	ply->ofX= 0;
	ply->ofY= 0;
	ply->tX= 0;
	ply->tY= 0;

	ply->hp= PLYHPMAX;
	ply->dmg= 25;

        ply->dir= 4;
        ply->stepSize= PLYSTEP;

	ply->dimension= 2*WHEELRADIUS;
	ply->plySizeX= PLYSIZEX;
	ply->plySizeY= PLYSIZEY;
	ply->wheelState= 0;

        for(int i= 0; i<ENTTXTRCOUNT; i++){
        	ply->txtr[i]= createPlayerTexture(renderer,i);
        }

        for(int i= 0; i<WHEELSTATE; i++){
                ply->wheelTxtr[i]= createPlayerTexture(renderer,4+i);
        }

        return ply;
}


SDL_Texture* createPlayerTexture( SDL_Renderer *renderer, int id){

        SDL_Surface* surface = NULL;

        //ply
        if(id==0){surface = IMG_Load("txtr/PLY0.png");}
        else if(id==1){surface = IMG_Load("txtr/PLY1.png");}
        else if(id==2){surface = IMG_Load("txtr/PLY2.png");}
        else if(id==3){surface = IMG_Load("txtr/PLY3.png");}


        //wheel 0
        else if(id==4){surface = IMG_Load("txtr/WHEEL00.png");}
        else if(id==5){surface = IMG_Load("txtr/WHEEL01.png");}

        //wheel 1
        else if(id==6){surface = IMG_Load("txtr/WHEEL10.png");}
        else if(id==7){surface = IMG_Load("txtr/WHEEL11.png");}

        //wheel 2
        else if(id==8){surface = IMG_Load("txtr/WHEEL20.png");}
        else if(id==9){surface = IMG_Load("txtr/WHEEL21.png");}

        //wheel 3
        else if(id==10){surface = IMG_Load("txtr/WHEEL30.png");}
        else if(id==11){surface = IMG_Load("txtr/WHEEL31.png");}

        //wheel 4
        else if(id==12){surface = IMG_Load("txtr/WHEEL40.png");}
        else if(id==13){surface = IMG_Load("txtr/WHEEL41.png");}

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

int playerMovement(player* ply, const Uint8* keyboard){
	int id= 1;
	if(keyboard[SDL_SCANCODE_W]){
		if(ply->ofY>NOFFSETLIMIT){ply->ofY-=OFFSETSTEP;}
		id*=2;
		ply->dir= 0;
		ply->tY-=ply->stepSize;
	}
        else if(keyboard[SDL_SCANCODE_S]){
                if(ply->ofY<OFFSETLIMIT){ply->ofY+=OFFSETSTEP;}
		id*=5;
                ply->dir= 2;
		ply->tY+=ply->stepSize;
        }
        else if(keyboard[SDL_SCANCODE_A]){
                if(ply->ofX>NOFFSETLIMIT){ply->ofX-=OFFSETSTEP;}
		id*=3;
                ply->dir= 1;
		ply->tX-=ply->stepSize;
        }
        else if(keyboard[SDL_SCANCODE_D]){
                if(ply->ofX<OFFSETLIMIT){ply->ofX+=OFFSETSTEP;}
		id*=7;
                ply->dir= 3;
		ply->tX+=ply->stepSize;
	}
	return id;
}
