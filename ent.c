#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>

#include "config.h"
#include "header.h"

//ent type table
entType* genTypeTable(SDL_Renderer* renderer){
	entType* table= (entType*)calloc(ENTTYPECOUNT,sizeof(entType));
        //[TYPE 0]
        table[0] = (entType){
                .hp= 50,
		.dmg= 5,
                .h = 100,
                .w = 100,
		.stepSize= 3,
                .reductStep= (PLYSTEP/4)
        };
	for(int i= 0; i<ENTTYPECOUNT; i++){
		for(int j= 0; j<ENTTXTRCOUNT; j++){
			table[i].txtrList[j]= createEntTexture(renderer,j);
		}
	}
	return table;
}


SDL_Texture* createEntTexture( SDL_Renderer *renderer, int id){

        SDL_Surface* surface = NULL;
        //type 0 0
        if(id==0){surface = IMG_Load("txtr/ENT10.png");}

        //type 0 1
        else if(id==1){surface = IMG_Load("txtr/ENT11.png");}

        //type 0 2
        else if(id==2){surface = IMG_Load("txtr/ENT12.png");}

        //type 0 3
        else if(id==3){surface = IMG_Load("txtr/ENT13.png");}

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

void spawnEnt(gameState* game, int i){
	int seed= rand();
    	int side= seed % 4;
    	//t/b
    	if(side%2==0){
        	game->entTable[i].x= seed%WINSIZEX;
        	game->entTable[i].y= 0+(side/2)*WINSIZEY;
    	}
    	//l/r
    	else {
                game->entTable[i].y= seed%WINSIZEY;
                game->entTable[i].x= 0+((side-1)/2)*WINSIZEX;
    	}
        game->entTable[i].dir= (side>1)? side-2: side+2;
    	int type= seed%ENTTYPECOUNT;
        game->entTable[i].hp= game->typeTable[type].hp;
        game->entTable[i].type= type;
}

void entUpdate(gameState* game, int i){
        //reflect player movement
        if(game->mId%2==0){game->entTable[i].y+=game->ply->stepSize;}
        if(game->mId%3==0){game->entTable[i].x+=game->ply->stepSize;}
        if(game->mId%5==0){game->entTable[i].y-=game->ply->stepSize;}
        if(game->mId%7==0){game->entTable[i].x-=game->ply->stepSize;}

        //out of window bound
        if((game->entTable[i].hp<=0) || (game->entTable[i].x>WINSIZEX) || (game->entTable[i].x<0) || (game->entTable[i].y>WINSIZEY) || (game->entTable[i].y<0)){
                //spawn replacement ent
                spawnEnt(game, i);
        }

        //first check
        int dx= game->ply->x-game->entTable[i].x;
        int dy= game->ply->y-game->entTable[i].y;
        int distSq= dy*dy+dx*dx;

	//randomize
	int off= 0;
	if(rand()%3==0){off= -WHEELRADIUS;}
	else if(rand()%3==1){off= WHEELRADIUS;}

        //should move
        if(distSq>(WHEELRADIUS*WHEELRADIUS)){
                //move x
                if(dx!=0){game->entTable[i].x+= (dx > 0+off) ? game->typeTable[game->entTable[i].type].stepSize : -game->typeTable[game->entTable[i].type].stepSize;}
		// move y
                if(dy!=0){game->entTable[i].y+= (dy > 0+off) ? game->typeTable[game->entTable[i].type].stepSize : -game->typeTable[game->entTable[i].type].stepSize;}
        }

        //second check
        dx= game->ply->x-game->entTable[i].x;
        dy= game->ply->y-game->entTable[i].y;
        distSq= dy*dy+dx*dx;

        //in bound
        if(distSq<=(WHEELRADIUS*WHEELRADIUS)){
                //TODO: dmg update

		//update ent dir
                if(abs(dx) > abs(dy)){ game->entTable[i].dir = (dx > 0) ? 3 : 1;}
                else{ game->entTable[i].dir = (dy > 0) ? 2 : 0;}

		//check orientation

		int tmp= (game->entTable[i].dir<4) ? ((game->entTable[i].dir)+2)%4: game->entTable[i].dir;

		//update dir attack
		if(((tmp+3)%4== game->ply->dir) || (tmp== game->ply->dir) || ((tmp+1)%4== game->ply->dir)){
			game->entTable[i].hp-=game->ply->dmg;
	                //speed reduction on contact
                	if(game->ply->stepSize >= game->typeTable[game->entTable[i].type].reductStep){
                        	game->ply->stepSize= game->typeTable[game->entTable[i].type].reductStep;
                	}
	                game->contact= 1;

		}
		//ent to player dmg
		else {game->ply->hp-=game->typeTable[game->entTable[i].type].dmg;}

                //dead check
                if(game->entTable[i].hp<=0){
                        //spawn replacement ent
                        spawnEnt(game, i);
                }
        }
}
