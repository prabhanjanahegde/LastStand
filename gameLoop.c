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
	SDL_SetRenderDrawColor(game->renderer, 128, 128, 128, 128);
	SDL_RenderClear(game->renderer);

	//time keeping
	const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
	Uint32 nowM = SDL_GetTicks();
	Uint32 nowA= SDL_GetTicks();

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

	//render
	render(game);

        #ifdef __EMSCRIPTEN__
        if(!game->running){
                emscripten_cancel_main_loop();
        	return;
	}
	#endif
}
