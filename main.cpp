#include <iostream>
//#include <list>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>

using namespace std;

int main() {
	
	bool running_game = true;
	
	float speed = 5;
	
	bool move_up = false;
	bool move_down = false;
	bool move_left = false;
	bool move_right = false;
	
	// init
	SDL_Init(SDL_INIT_TIMER | SDL_INIT_VIDEO);
    
		SDL_Window * window = SDL_CreateWindow("first order",
			SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 960, 960, 0);
		SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, 0);
	
	IMG_Init(IMG_INIT_PNG);
	
	//
	
	SDL_Texture *player_normal = NULL;
	
	player_normal = IMG_LoadTexture(renderer, "assets/images/Soldat_romain_1.png");
	
	
	
	SDL_Rect playerPos;
	
	playerPos.x = 416.0;
	playerPos.y = 416.0;
	playerPos.h = 64.0;
	playerPos.w = 64.0;
	
	int fps = 60;
	int desiredDelta = 1000 / fps;
	
	while (running_game) {
		
		int startLoop = SDL_GetTicks();
		
		int sec1 = SDL_GetTicks();
		//
		if (move_up) {
			playerPos.y -= speed;// NO
		}
		if (move_down) {
		    playerPos.y += speed;// NO
		}
		if (move_left) {
		    playerPos.x -= speed;// NO
		}
		if (move_right) {
		    playerPos.x += speed;// NO
		}
		//
		// renderer
		SDL_RenderClear(renderer);
		
		SDL_SetRenderDrawColor(renderer, 85, 250, 0, 255);
		SDL_RenderCopy(renderer, player_normal, NULL, &playerPos);
		SDL_RenderPresent(renderer);
		
		SDL_Event Event;
		while (SDL_PollEvent(&Event)) {
		    if (Event.type == SDL_QUIT) {
				
				SDL_DestroyTexture(player_normal);
				
				SDL_DestroyRenderer(renderer);
				SDL_DestroyWindow(window);
				IMG_Quit();
				TTF_Quit();
				Mix_Quit();
				SDL_Quit();
				running_game = false;
				exit(0);
		    
		    }
		    
		    if (Event.type == SDL_KEYDOWN) {
				// player 1
				if (Event.key.keysym.sym == SDLK_UP) {
					move_up = true;
				}
				if (Event.key.keysym.sym == SDLK_DOWN) {
				    move_down = true;
				}
				if (Event.key.keysym.sym == SDLK_LEFT) {
				    move_left = true;
				}
				if (Event.key.keysym.sym == SDLK_RIGHT) {
				    move_right = true;
				}
		    }
		    if (Event.type == SDL_KEYUP) {
		        if (Event.key.keysym.sym == SDLK_UP) {
		            move_up = false;
		        }
		        else if (Event.key.keysym.sym == SDLK_DOWN) {
		            move_down = false;
		        }
		        else if (Event.key.keysym.sym == SDLK_LEFT) {
		            move_left = false;
		        }
		        else if (Event.key.keysym.sym == SDLK_RIGHT) {
		            move_right = false;
				}
			}
		}
		int delta = SDL_GetTicks() - startLoop;
		if (delta < desiredDelta) {
			SDL_Delay(desiredDelta - delta);
		}
	}
}



