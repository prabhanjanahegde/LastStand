#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>

#include "config.h"
#include "header.h"

void handleEvents(gameState* game){
	while(SDL_PollEvent(&game->event)){
		if(game->event.type==SDL_QUIT){game->running=0;}

		//exit on escape
		if(game->event.type==SDL_KEYDOWN){
			if(game->event.key.keysym.sym==SDLK_ESCAPE){
				//game->running=0;
				game->screenState= 1;
				game->ply->hp= PLYHPMAX;
			}
			//restart game
			if(game->event.key.keysym.sym==SDLK_RETURN){
				game->screenState= 0;
				game->ply->hp= PLYHPMAX;
				game->ply->tX= 0;
				game->ply->tY= 0;
				//spawn ents
        			for(int i= 0; i<ENTMAX; i++){spawnEnt(game, i);}
			}
		}
	}
}

void render(gameState* game){
	//wheel box
	SDL_Rect wheel= {0, 0, 0, 0};
	wheel.x= (WINSIZEX/2)-WHEELRADIUS+ game->ply->ofX;
	wheel.y= (WINSIZEY/2)-WHEELRADIUS+ game->ply->ofY;
	wheel.w= 2*WHEELRADIUS;
	wheel.h= 2*WHEELRADIUS;

	//player box
	SDL_Rect pBox= {0, 0, 0, 0};
	pBox.x= (WINSIZEX-PLYSIZEX)/2;
	pBox.y= ((WINSIZEY-PLYSIZEY)/2)+ 25;
	pBox.w= game->ply->plySizeX;
	pBox.h= game->ply->plySizeY;

	//entity box
	SDL_Rect eBox= {0, 0, 0, 0};

	//render player

	int pI= game->ply->dir;
	//check for out of bound
	if(pI==4){pI= 0;}
	SDL_RenderCopy(
		game->renderer,
		game->ply->txtr[pI],
		NULL,
		&pBox
	);

	//render ents
	for(int i= 0; i<ENTMAX; i++){
		eBox.w= game->typeTable[game->entTable[i].type].w;
		eBox.h= game->typeTable[game->entTable[i].type].h;
		eBox.x= game->entTable[i].x-(eBox.w/2);
		eBox.y= game->entTable[i].y-(eBox.h/2);

		int dx = game->entTable[i].x - game->ply->x;
		int dy = game->entTable[i].y - game->ply->y;

		//update dir
		if(abs(dx) > abs(dy)){
			game->entTable[i].dir = (dx > 0) ? 3 : 1;
		}
		else{
			game->entTable[i].dir = (dy > 0) ? 0 : 2;
		}

		SDL_RenderCopy(
			game->renderer,
			game->typeTable[game->entTable[i].type].txtrList[game->entTable[i].dir],
			NULL,
			&eBox
		);
	}

	//render wheel
	SDL_RenderCopy(
		game->renderer,
		game->ply->wheelTxtr[(game->ply->dir*ANMSTATE)+(game->ply->wheelState)],
		NULL,
		&wheel
	);

	//hp bar
	SDL_Rect hpBar = {9, 9, (2*PLYHPMAX)+2, 32};

	SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(game->renderer, &hpBar);
 	SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
        SDL_RenderDrawRect(game->renderer, &hpBar);

	//hp
       	SDL_Rect hpVal = {10, 10, (2*game->ply->hp), 30};

        SDL_SetRenderDrawColor(game->renderer, 192, 192, 192, 255);
        SDL_RenderFillRect(game->renderer, &hpVal);

	SDL_RenderPresent(game->renderer);
}

void renderPage(gameState* game, int id){
        //title  box
        SDL_Rect title= {100, 100,1000, 400};

        //render title
        SDL_RenderCopy(
                game->renderer,
                game->pageTxtr[id],
                NULL,
                &title
        );

        //txt  box
        SDL_Rect txt= {100, 550, 1000, 100};

        //render txt
        SDL_RenderCopy(
                game->renderer,
                game->pageTxtr[3],
                NULL,
                &txt
        );

        SDL_RenderPresent(game->renderer);
}


void genPageTxtr(gameState* game){
        SDL_Surface* surface = NULL;

	for(int i= 0; i<PAGETXTR; i++){
        	SDL_Surface* surface = NULL;
        	//page inst
        	if(i==0){surface = IMG_Load("txtr/PG0.png");}

        	//page dead
        	else if(i==1){surface = IMG_Load("txtr/PG1.png");}

        	//page win
        	else if(i==2){surface = IMG_Load("txtr/PG2.png");}

        	//page enter
        	else if(i==3){surface = IMG_Load("txtr/PG3.png");}

        	//invalid
        	else {
                	SDL_Log("Unknown texture id: %d", i);
        	}

        	if (!surface) {
                	SDL_Log("IMG_Load failed: %s", IMG_GetError());
        	}

        	SDL_Texture* pgTxtr= SDL_CreateTextureFromSurface(game->renderer, surface);
        	SDL_FreeSurface(surface);

        	if (!pgTxtr) {
                	SDL_Log("SDL_CreateTextureFromSurface failed: %s",
                	SDL_GetError());
        	}
		game->pageTxtr[i]= pgTxtr;
	}
}
