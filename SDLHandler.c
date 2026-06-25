#include <SDL2/SDL.h>
#include <stdlib.h>

#include "config.h"
#include "header.h"

void handleEvents(gameState* game){
	while(SDL_PollEvent(&game->event)){
		if(game->event.type==SDL_QUIT){game->running=0;}

		//exit on escape
		if(game->event.type==SDL_KEYDOWN){
			if(game->event.key.keysym.sym==SDLK_ESCAPE){game->running=0;}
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
	SDL_RenderPresent(game->renderer);
}
