#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <time.h>
#include <stdlib.h>

#include "config.h"
#include "player.h"
#include "ent.h"

int main(void){

        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
                printf("SDL_Init failed: %s\n", SDL_GetError());
                return 1;
        }

	//VALUE SETUP

        //create player
        player* ply= initPlayer();
	ply->x= (WINSIZEX/2);
	ply->y= (WINSIZEY/2);

        //time keeeping
        Uint32 nowM;
        Uint32 nowA;
        Uint32 lastM = 0;
        Uint32 lastA = 0;
        const Uint32 movDelay = 100;
        const Uint32 atkDelay = 100;


	//SDL SETUP

        //init window
        SDL_Window *window=SDL_CreateWindow(
                "Spin",
                SDL_WINDOWPOS_CENTERED,
                SDL_WINDOWPOS_CENTERED,
                WINSIZEX,
                WINSIZEY,
                0
        );
        if (window == NULL) {
                 printf("Window failed: %s\n", SDL_GetError());
                 return 1;
        }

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

	//spawn/init ents (randomized)
	srand(time(NULL));
	ent entTable[ENTMAX];

	for(int i= 0; i<ENTMAX; i++){
		int seed= rand();
		int side= seed % 4;
		//t/b
		if(side%2==0){
			entTable[i].x= seed%WINSIZEX;
			entTable[i].y= 0+(side/2)*WINSIZEY;
		}
		//l/r
		else {
                        entTable[i].y= seed%WINSIZEY;
                        entTable[i].x= 0+((side-1)/2)*WINSIZEX;
		}
                entTable[i].dir= (side>1)? side-2: side+2;
		int type= seed%ENTTYPECOUNT;
                entTable[i].hp= typeTable[type].hp;
                entTable[i].type= type;
	}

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
		wheel.x= (WINSIZEX/2)-WHEELRADIUS+ ply->ofX;
		wheel.y= (WINSIZEY/2)-WHEELRADIUS+ ply->ofY;
		wheel.w= 2*WHEELRADIUS;
		wheel.h= 2*WHEELRADIUS;

		//player box
                SDL_Rect pBox= {0, 0, 0, 0};
                pBox.x= (WINSIZEX-PLYSIZEX)/2;
                pBox.y= (WINSIZEY-PLYSIZEY)/2;
                pBox.w= PLYSIZEX;
                pBox.h= PLYSIZEY;

		//entity box
		 SDL_Rect eBox= {0, 0, 0, 0};

                //render player
		 SDL_RenderCopy(
                 	renderer,
                        ply->txtr,
                        NULL,
                        &pBox
                 );

		//render ents
		for(int i= 0; i<ENTMAX; i++){
                	eBox.w= typeTable[entTable[i].type].w;
                	eBox.h= typeTable[entTable[i].type].h;
                        eBox.x= entTable[i].x-(eBox.w/2);
                        eBox.y= entTable[i].y-(eBox.h/2);

			int dx = entTable[i].x - ply->x;
			int dy = entTable[i].y - ply->y;

			//update dir
			if(abs(dx) > abs(dy)){
				entTable[i].dir = (dx > 0) ? 3 : 1;
			}
			else{
				entTable[i].dir = (dy > 0) ? 0 : 2;
			}

			SDL_RenderCopy(
                        	renderer,
				typeTable[entTable[i].type].txtrList[entTable[i].dir],
                        	NULL,
                        	&eBox
                 	);
		}

                //render wheel
                 SDL_RenderCopy(
                        renderer,
                        ply->wheelTxtr,
                        NULL,
                        &wheel
                 );


		int mId;
		//player movement
                if (nowM- lastM >= movDelay) {
                        if (keyboard[SDL_SCANCODE_W] ||
                                keyboard[SDL_SCANCODE_A] ||
                                keyboard[SDL_SCANCODE_S] ||
                                keyboard[SDL_SCANCODE_D]) {
				mId= playerMovement(ply, keyboard);
                                lastM = nowM;
                        } else {
                		//return wheel to origin
                		if(ply->ofX>0){ply->ofX--;}
                		else if(ply->ofX<0){ply->ofX++;}
                		if(ply->ofY>0){ply->ofY--;}
                		else if(ply->ofY<0){ply->ofY++;}
			}
			if((mId%2==0) || (mId%5==0)){
                                if(ply->ofX>0){ply->ofX--;}
                                else if(ply->ofX<0){ply->ofX++;}
			}
			if((mId%3==0) || (mId%7==0)){
                                if(ply->ofY>0){ply->ofY--;}
                                else if(ply->ofY<0){ply->ofY++;}
			}
                }

                // DMG+MOV
                if (nowA- lastA >= atkDelay) {
			for(int i= 0; i<ENTMAX; i++){

				//reflect player movement
				if(mId%2==0){entTable[i].y+=ply->stepSize;}
				if(mId%3==0){entTable[i].x+=ply->stepSize;}
				if(mId%5==0){entTable[i].y-=ply->stepSize;}
				if(mId%7==0){entTable[i].x-=ply->stepSize;}
				//reset movement

                                if((entTable[i].hp<=0) || (entTable[i].x>WINSIZEX) || (entTable[i].x<0) || (entTable[i].y>WINSIZEY) || (entTable[i].y<0)){
                                	//spawn replacement ent
                                        int seed= rand();
                                        int side= seed % 4;
                                        //t/b
                                        if(side%2==0){
                                       		entTable[i].x= seed%WINSIZEX;
                                        	entTable[i].y= 0+(side/2)*WINSIZEY;
                                        }
                                        //l/r
                                        else {
                                        	entTable[i].y= seed%WINSIZEY;
                                                entTable[i].x= 0+((side-1)/2)*WINSIZEX;
                                        }
                                        entTable[i].dir= (side>1)? side-2: side+2;
                                        int type= seed%ENTTYPECOUNT;
                                        entTable[i].hp= typeTable[type].hp;
                                        entTable[i].type= type;
                                 }

				//first check
				int dx= ply->x-entTable[i].x;
				int dy= ply->y-entTable[i].y;
				int distSq= dy*dy+dx*dx;

				//should move
				if(distSq>(WHEELRADIUS*WHEELRADIUS)){
					//move x
					if(dx!=0){entTable[i].x+= (dx > 0) ? typeTable[entTable[i].type].stepSize : -typeTable[entTable[i].type].stepSize;}
					// move y
                                        if(dy!=0){entTable[i].y+= (dy > 0) ? typeTable[entTable[i].type].stepSize : -typeTable[entTable[i].type].stepSize;}

                                }
				dx= ply->x-entTable[i].x;
                                dy= ply->y-entTable[i].y;
                                distSq= dy*dy+dx*dx;
				//in bound
				if(distSq<=(WHEELRADIUS*WHEELRADIUS)){
					ply->stepSize= (PLYSTEP/2);
					//TODO:dmg check
					entTable[i].hp-=ply->dmg;
					//dead check
					if(entTable[i].hp<=0){
						//spawn replacement ent
		                		int seed= rand();
                				int side= seed % 4;
                				//t/b
                				if(side%2==0){
                        				entTable[i].x= seed%WINSIZEX;
                        				entTable[i].y= 0+(side/2)*WINSIZEY;
                				}
                				//l/r
                				else {
                        				entTable[i].y= seed%WINSIZEY;
                        				entTable[i].x= 0+((side-1)/2)*WINSIZEX;
                				}
                				entTable[i].dir= (side>1)? side-2: side;
                				int type= seed%ENTTYPECOUNT;
                				entTable[i].hp= typeTable[type].hp;
                				entTable[i].type= type;
					}
				} else {
					ply->stepSize= PLYSTEP;
				}
			}
			mId= 1;
			lastA= nowA;
                }

                //render
                SDL_RenderPresent(renderer);
        }

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
}
