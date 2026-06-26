#include <SDL2/SDL.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "config.h"
#include "header.h"

void gameLoop(void* arg){
	gameState* game = (gameState*)arg;

	//handle events
	handleEvents(game);

	//clear or fill window
	SDL_SetRenderDrawColor(game->renderer, 114, 93, 76, 128);
	SDL_RenderClear(game->renderer);

	//time keeping
	const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
	Uint32 nowM = SDL_GetTicks();
	Uint32 nowA= nowM;
	Uint32 nowC= nowM;

	//player movement
	if (nowM- game->lastM >= MOVEDELAY) {
		if (keyboard[SDL_SCANCODE_W] ||
			keyboard[SDL_SCANCODE_A] ||
			keyboard[SDL_SCANCODE_S] ||
			keyboard[SDL_SCANCODE_D]) {
			game->mId= playerMovement(game->ply, keyboard);
			game->lastM = nowM;
		} else {
			//return wheel to origin
			if(game->ply->ofX>0){game->ply->ofX--;}
			else if(game->ply->ofX<0){game->ply->ofX++;}
			if(game->ply->ofY>0){game->ply->ofY--;}
			else if(game->ply->ofY<0){game->ply->ofY++;}
			game->ply->dir= 4;
		}
		if((game->mId%2==0) || (game->mId%5==0)){
			if(game->ply->ofX>0){game->ply->ofX--;}
			else if(game->ply->ofX<0){game->ply->ofX++;}
		}
		if((game->mId%3==0) || (game->mId%7==0)){
			if(game->ply->ofY>0){game->ply->ofY--;}
			else if(game->ply->ofY<0){game->ply->ofY++;}
		}
	}

	// DMG+MOV
	game->contact = 0;
	if (nowA- game->lastA >= ATKDELAY) {
		//update ent dmg+mov
		for(int i= 0; i<ENTMAX; i++){entUpdate(game, i);}
		game->mId= 1;
		game->lastA= nowA;
	}

	//reset if no contact
	if(game->contact==0){game->ply->stepSize= PLYSTEP;}

	//animation state update
        if (nowC- game->lastC >= ANMDELAY) {
                //update wheel state
                if(game->ply->wheelState==1){game->ply->wheelState= 0;}
                else{game->ply->wheelState= 1;}

		game->lastC= nowC;
        }

	//check dead?
	if(game->ply->hp<=0){
		game->screenState= 1;
	}

	//render
	//crossed

	if (((game->ply->tX * game->ply->tX) + (game->ply->tY * game->ply->tY)) >=(THRADIUS*THRADIUS)){
		game->screenState= 1;
		renderPage(game, 2);
	}
	else{
		//play
		if(game->screenState==0){render(game);}
		//start or dead
		else if(game->screenState==1){
			int id= 1;
			if(game->ply->hp==PLYHPMAX){id= 0;}
			renderPage(game, id);
		}
	}

        #ifdef __EMSCRIPTEN__
        if(!game->running){
                emscripten_cancel_main_loop();
        	return;
	}
	#endif
}
