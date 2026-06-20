#include <stdio.h>
#include <SDL2/SDL.h>
#include "config.h"
#include "player.h"

/*
0: empty
1: base structure
2: player
3: enemy
*/

int main(void){

        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
                printf("SDL_Init failed: %s\n", SDL_GetError());
                return 1;
        }

	//VALUE SETUP

        //create player
        player* ply= initPlayer();

	//init enemy table
	ent* entTable[ENTCOUNT];

        //time keeeping
        Uint32 nowM;
        Uint32 nowA;
        Uint32 lastM = 0;
        Uint32 lastA = 0;
        const Uint32 movDelay = 150;
        const Uint32 atkDelay = 500;


	//SDL SETUP

        //init window
        SDL_Window *window=SDL_CreateWindow(
                "Spin",
                SDL_WINDOWPOS_CENTERED,
                SDL_WINDOWPOS_CENTERED,
                1800,
                1000,
                0
        );
        if (window == NULL) {
                 printf("Window failed: %s\n", SDL_GetError());
                 return 1;
        }
        int winSizeX;
        int winSizeY;
        SDL_GetWindowSize(window, &winSizeX, &winSizeY);

        //init redener
        SDL_Renderer *renderer=SDL_CreateRenderer(
                window,
                -1,
                SDL_RENDERER_ACCELERATED
        );
        if (renderer == NULL) {
                printf("Renderer failed: %s\n", SDL_GetError());
                return 1;
        }

	//GAME LOADING

	//load texture
	ply->wheelTxtr= createPlayerTexture(renderer, 0);
	ply->txtr= createPlayerTexture(renderer, 1);

	//load ent type table
	entType* typeTable=  genTypeTable(renderer);

	//TODO: spawn/init ents (randomized)

        //init key intput
        int running=1;
        SDL_Event event;


        //MAINLOOP
        while(running){

                //handle events
                while(SDL_PollEvent(&event)){
                        if(event.type==SDL_QUIT)
                                running=0;

                        //exit on escape
                        if(event.type==SDL_KEYDOWN){
                                if(event.key.keysym.sym==SDLK_ESCAPE)
                                        running=0;
                        }
                }

                //clear or fill window
                SDL_SetRenderDrawColor(renderer, 128, 128, 128, 128);
                SDL_RenderClear(renderer);

                //time keeping
                const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
                Uint32 nowM = SDL_GetTicks();
                Uint32 nowA= SDL_GetTicks();

		//wheel box
		SDL_Rect wheel= {0, 0, 0, 0};
		wheel.x= (winSizeX/2)-WHEELRADIUS+ ply->ofX;
		wheel.y= (winSizeY/2)-WHEELRADIUS+ ply->ofY;
		wheel.w= 2*WHEELRADIUS;
		wheel.h= 2*WHEELRADIUS;

		//player box
                SDL_Rect pBox= {0, 0, 0, 0};
                pBox.x= (winSizeX-PLYSIZEX)/2;
                pBox.y= (winSizeY-PLYSIZEY)/2;
                pBox.w= PLYSIZEX;
                pBox.h= PLYSIZEY;

                //render player
		 SDL_RenderCopy(
                 	renderer,
                        ply->txtr,
                        NULL,
                        &pBox
                 );
		//render wheel
                 SDL_RenderCopy(
                        renderer,
                        ply->wheelTxtr,
                        NULL,
                        &wheel
                 );
		//TODO: render ents


		//player movement
                if (nowM- lastM >= movDelay) {
                        if (keyboard[SDL_SCANCODE_W] ||
                                keyboard[SDL_SCANCODE_A] ||
                                keyboard[SDL_SCANCODE_S] ||
                                keyboard[SDL_SCANCODE_D]) {
				playerMovement(ply, keyboard);
                                lastM = nowM;
                        } else {
                		//return wheel to origin
                		if(ply->ofX>0){ply->ofX--;}
                		else if(ply->ofX<0){ply->ofX++;}
                		if(ply->ofY>0){ply->ofY--;}
                		else if(ply->ofY<0){ply->ofY++;}
			}
                }

                //TODO: DMG
                if (nowA- lastA >= atkDelay) {
                }

                //render
                SDL_RenderPresent(renderer);
        }

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
}
