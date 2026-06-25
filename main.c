#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "config.h"
#include "header.h"

gameState game = {0};
int main(void){
    	SDL_Init(SDL_INIT_VIDEO);

	//window
    	game.window = SDL_CreateWindow(
        	"Spin",
        	SDL_WINDOWPOS_CENTERED,
        	SDL_WINDOWPOS_CENTERED,
        	WINSIZEX,
        	WINSIZEY,
        	0
    	);

	//render
    	game.renderer = SDL_CreateRenderer(
        	game.window,
        	-1,
		SDL_RENDERER_SOFTWARE
    	);


        game.ply = initPlayer(game.renderer);
        game.ply->x = WINSIZEX/2;
        game.ply->y = WINSIZEY/2;

	//load type
    	game.typeTable= genTypeTable(game.renderer);

    	game.mId = 1;
	game.contact= 0;
	game.running= 1;
	game.screenState= 1;

	srand(time(NULL));
	//spawn ents
	for(int i= 0; i<ENTMAX; i++){spawnEnt(&game, i);}

	#ifdef __EMSCRIPTEN__
	emscripten_set_main_loop_arg(
    		gameLoop,
    		&game,
    		0,
    		1
	);

	#else
	while(game.running){
    		gameLoop(&game);
	}

	#endif

	return 0;
}
