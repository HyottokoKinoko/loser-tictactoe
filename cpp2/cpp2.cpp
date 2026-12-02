#include <SDL3/SDL.h>
#include <iostream>

void generateField(int field[3][3]) {
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            field[y][x] = 0;
        }
    }
}

SDL_FRect drawCell(float cellSize, float outlineSize, float x, float y) {
    SDL_FRect cell = {
        x * cellSize + outlineSize,
        y * cellSize + outlineSize,
        cellSize - (outlineSize * 2.0f),
        cellSize - (outlineSize * 2.0f)
    };

    return(cell);
}

bool findHorizontal(int field[3][3], int side) {
    for (int y = 0; y < 3; ++y) {
        int match = 0;

        for (int x = 0; x < 3; ++x) {
            if (field[y][x] == side) {
                match++;
            }
        }

        if (match == 3) {
            return true;
        }
    }

    return false;
}

bool findVertical(int field[3][3], int side) {
    for (int x = 0; x < 3; ++x) {
        int match = 0;

        for (int y = 0; y < 3; ++y) {
            if (field[y][x] == side) {
                match++;
            }
        }

        if (match == 3) {
            return true;
        }
    }

    return false;
}

bool findDiagonal(int field[3][3], int side) {
    bool mainDiag = (field[0][0] == side && field[1][1] == side && field[2][2] == side);

    bool antiDiag = (field[0][2] == side && field[1][1] == side && field[2][0] == side);

    return mainDiag || antiDiag;
}

bool checkFilled(int field[3][3]) {
    int filled = 0;

    for (int x = 0; x < 3; ++x) {
        for (int y = 0; y < 3; ++y) {
            if (field[y][x] != 0) {
                filled++;
            }
        }
    }

    if (filled == 9) {
        return true;
    }
    else {
        return false;
    }
}

bool checkWin(int field[3][3], int side) {
    return findHorizontal(field, side) ||
        findVertical(field, side) ||
        findDiagonal(field, side);
}

void resetGame(int field[3][3], bool& gameover, bool& playerwin, bool& tie, bool& turn) {
    generateField(field);
    gameover = false;
    playerwin = false;
    tie = false;
    turn = true;
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Ошибка SDL_Init: %s", SDL_GetError());
        return 1;
    }
    SDL_Renderer* renderer = nullptr;
    SDL_Window* window = nullptr;

    if (!SDL_CreateWindowAndRenderer("Tic-Tac-Toe", 300, 500, 0, &window, &renderer)) {
        SDL_Quit();
        return 1;
    }

    int field[3][3];
    generateField(field);

    const float cellSize = 100.0f;
    SDL_Surface* surface1 = SDL_LoadBMP("cross.bmp");
    SDL_Texture* texture1 = SDL_CreateTextureFromSurface(renderer, surface1);

    SDL_Surface* surface2 = SDL_LoadBMP("circle.bmp");
    SDL_Texture* texture2 = SDL_CreateTextureFromSurface(renderer, surface2);

    SDL_Surface* surface3 = SDL_LoadBMP("player_turn.bmp");
    SDL_Texture* texture3 = SDL_CreateTextureFromSurface(renderer, surface3);

    SDL_Surface* surface4 = SDL_LoadBMP("bot_turn.bmp");
    SDL_Texture* texture4 = SDL_CreateTextureFromSurface(renderer, surface4);

    SDL_Surface* surface5 = SDL_LoadBMP("lose_text.bmp");
    SDL_Texture* texture5 = SDL_CreateTextureFromSurface(renderer, surface5);

    SDL_Surface* surface6 = SDL_LoadBMP("win_text.bmp");
    SDL_Texture* texture6 = SDL_CreateTextureFromSurface(renderer, surface6);

    SDL_Surface* surface7 = SDL_LoadBMP("tie.bmp");
    SDL_Texture* texture7 = SDL_CreateTextureFromSurface(renderer, surface7);

    bool turn = true;
    bool gameover = false;
    bool playerwin = false;
    bool tie = false;

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
                SDL_FPoint mousePoint = { event.button.x, event.button.y };

                for (int y = 0; y < 3; ++y) {
                    for (int x = 0; x < 3; ++x) {
                        SDL_FRect cell = drawCell(cellSize, 2.0f, x, y + 1.0f);

                        if (gameover != true) {
                            if (SDL_PointInRectFloat(&mousePoint, &cell) && field[y][x] == 0) {
                                if (turn == true) {
                                    field[y][x] = 1;
                                    turn = false;
                                }
                                else {
                                    field[y][x] = 2;
                                    turn = true;
                                }
                            }
                        }

                        SDL_FRect reset = {
                            0.0f * cellSize + 2.0f,
                            4.0f * cellSize + 2.0f,
                            300.0f - (2.0f * 2.0f),
                            100.0f - (2.0f * 2.0f)
                        };

                        if (SDL_PointInRectFloat(&mousePoint, &reset)) {
                            resetGame(field, gameover, playerwin, tie, turn);
                        }

                        if (checkWin(field, 1)) {
                            gameover = true;
                            playerwin = true;
                        }
                        else if (checkWin(field, 2)) {
                            gameover = true;
                            playerwin = false;
                        }
                        else if (checkFilled(field)) {
                            gameover = true;
                            tie = true;
                        }
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        SDL_FRect reset = {
        0.0f * cellSize + 2.0f,
        4.0f * cellSize + 2.0f,
        300.0f - (2.0f * 2.0f),
        100.0f - (2.0f * 2.0f)
        };

        SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
        SDL_RenderFillRect(renderer, &reset);

        SDL_FRect upper_text = {
        0.30f * cellSize + 2.0f,
        -0.15f * cellSize + 2.0f,
        256.0f - (2.0f * 2.0f),
        128.0f - (2.0f * 2.0f)
        };

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &upper_text);

        if (turn == true && gameover == false) {
            SDL_RenderFillRect(renderer, &upper_text);
            SDL_RenderTexture(renderer, texture3, nullptr, &upper_text);
        }
        else if (turn == false && gameover == false) {
            SDL_RenderFillRect(renderer, &upper_text);
            SDL_RenderTexture(renderer, texture4, nullptr, &upper_text);
        }
        else if (gameover == true && playerwin == false && tie == false) {
            SDL_RenderFillRect(renderer, &upper_text);
            SDL_RenderTexture(renderer, texture5, nullptr, &upper_text);
        }
        else if (gameover == true && playerwin == true && tie == false) {
            SDL_RenderFillRect(renderer, &upper_text);
            SDL_RenderTexture(renderer, texture6, nullptr, &upper_text);
        }
        else if (gameover == true && tie == true) {
            SDL_RenderFillRect(renderer, &upper_text);
            SDL_RenderTexture(renderer, texture7, nullptr, &upper_text);
        }

        for (int y = 0; y < 3; ++y) {
            for (int x = 0; x < 3; ++x) {
                SDL_FRect cell = drawCell(cellSize, 2.0f, x, y + 1.0f);
                SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
                SDL_RenderFillRect(renderer, &cell);

                if (field[y][x] == 1) {
                    
                    if (texture1 == nullptr) {
                        return 0;
                    }

                    SDL_RenderTexture(renderer, texture1, nullptr, &cell);
                }
                else if (field[y][x] == 2) {
                    
                    if (texture2 == nullptr) {
                        return 0;
                    }

                    SDL_RenderTexture(renderer, texture2, nullptr, &cell);
                }
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}