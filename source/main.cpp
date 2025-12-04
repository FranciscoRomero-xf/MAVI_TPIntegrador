#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"

int main(void)
{
    //CONFIG
    InitWindow(800, 600, "TP Integrador - MAVI");
	SetTargetFPS(60);
    float gravity = 1300.0f;
    float jumpForce = -470.0f;
    float velocityY = 0.0f;

	//Texturas
	Texture2D playerTexture = LoadTexture("resources/Character.png");
	Texture2D keyTexture = LoadTexture("resources/Key.png");
	Texture2D doorTexture = LoadTexture("resources/WoodenDoor.png");
	Texture2D lavaTexture = LoadTexture("resources/Lava.png");
	Texture2D buttonTexture = LoadTexture("resources/Button.png");
	Texture2D backgroundTexture = LoadTexture("resources/Background.png");

    //Rectangulos
	Rectangle floorRec = { 0.0f, 450.0f, 150.0f, 200.0f };
	Rectangle lavaRec = { 0.0f, 460.0f, 800.0f, 200.0f };
	Rectangle plataforma1Rec = { 200.0f, 370.0f, 100.0f, 20.0f };
    Rectangle plataforma2Rec = { 400.0f, 320.0f, 100.0f, 20.0f };
    Rectangle plataforma3Rec = { 550.0f, 250.0f, 100.0f, 20.0f };
    Rectangle plataforma4Rec = { 400.0f, 180.0f, 100.0f, 20.0f };
    Rectangle plataforma5Rec = { 250.0f, 130.0f, 20.0f, 20.0f };
    Rectangle plataforma6Rec = { 0.0f, 90.0f, 150.0f, 20.0f };
    Rectangle plataforma7Rec = { 580.0f, 110.0f, 220.0f, 20.0f };
	Rectangle sliderButton = { 700.0f, 500.0f, 50.0f, 50.0f };
    Rectangle slider = { 130.0f, 0.0f, 20.0f, 90.0f };
	Rectangle keyRec = { 10.0f, 10.0f, 30.0f, 30.0f };
	Rectangle exitDoorRec = { 750.0f, 50.0f, 40.0f, 60.0f };

	//Player
	Rectangle playerRec = { 5.0f, 420.0f, 48.0f, 46.0f };
	Vector2 playerPos = { playerRec.x, playerRec.y };
	bool isJumping = false;
	bool hasKey = false;

    while (!WindowShouldClose())
    {
        //LOGIC
		//movimiento horizontal
        float moveX{ 0.0f };
		float speed{ 200.0f };
		playerPos.x = playerRec.x;
		playerPos.y = playerRec.y;

        if (IsKeyDown(KEY_D))
        {
			moveX = speed * GetFrameTime();
        }
        if (IsKeyDown(KEY_A))
        {
            moveX = -speed * GetFrameTime();
        }
		playerRec.x += moveX;

        //colisión con obstáculo
        if (CheckCollisionRecs(playerRec, plataforma1Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma1Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma1Rec.x + plataforma1Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma2Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma2Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma2Rec.x + plataforma2Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma3Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma3Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma3Rec.x + plataforma3Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma4Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma4Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma4Rec.x + plataforma4Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma5Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma5Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma5Rec.x + plataforma5Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma6Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma6Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma6Rec.x + plataforma6Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma7Rec))
        {
            if (moveX > 0)
            {
                playerRec.x = plataforma7Rec.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = plataforma7Rec.x + plataforma7Rec.width;
            }
        }

        if (CheckCollisionRecs(playerRec, slider))
        {
            if (moveX > 0)
            {
                playerRec.x = slider.x - playerRec.width;
            }
            else if (moveX < 0)
            {
                playerRec.x = slider.x + slider.width;
            }
        }

		//movimiento vertical
        if (!isJumping && IsKeyPressed(KEY_SPACE))
        {
            velocityY = jumpForce;
			isJumping = true;
        }
        //gravedad
		velocityY += gravity * GetFrameTime();
		playerRec.y += velocityY * GetFrameTime();

		//colisión con el piso
        if (CheckCollisionRecs(playerRec, floorRec))
        {
            playerRec.y = floorRec.y - playerRec.height;
			velocityY = 0.0f;
			isJumping = false;
        }

        if (CheckCollisionRecs(playerRec, plataforma1Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma1Rec.y - playerRec.height;
                velocityY = 0.0f;
				isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma2Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma2Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma3Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma3Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma4Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma4Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma5Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma5Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma6Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma6Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

        if (CheckCollisionRecs(playerRec, plataforma7Rec))
        {
            if (velocityY > 0) // Falling
            {
                playerRec.y = plataforma7Rec.y - playerRec.height;
                velocityY = 0.0f;
                isJumping = false;
            }
        }

		//Reset de nivel al tocar lava
        if (CheckCollisionRecs(playerRec, lavaRec))
        {
            playerRec.x = 5.0f;
            playerRec.y = 420.0f;
			velocityY = 0.0f;
        }

		//Boton de puerta

        Vector2 mousePosition = GetMousePosition();
        if (CheckCollisionPointRec(mousePosition, sliderButton))
        {
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
            {
				slider.y -= 1.0f;
            }
        }

        if (slider.y < 0 && IsMouseButtonUp(MOUSE_LEFT_BUTTON))
        {
			slider.y += 1.0f;
        }

        //llave
        if (CheckCollisionRecs(playerRec, keyRec))
        {
            hasKey = true;
            keyRec.x = -100.0f;
        }

		//puerta de salida
        if (hasKey && CheckCollisionRecs(playerRec, exitDoorRec))
        {
            playerRec.x = 5.0f;
            playerRec.y = 420.0f;
            velocityY = 0.0f;
            hasKey = false;
            keyRec.x = 10.0f; // Volver a colocar la llave
		}

		//DRAW
        BeginDrawing();
		ClearBackground(DARKGRAY);
        DrawTexture(backgroundTexture, 0 ,0, WHITE);

		DrawTextureEx(lavaTexture, { 150.0f, lavaRec.y - 20.0f }, 0.0f, 1.0f, WHITE);
        DrawRectangle(floorRec.x, floorRec.y, floorRec.width, floorRec.height, DARKPURPLE);
		DrawRectangle(plataforma1Rec.x, plataforma1Rec.y, plataforma1Rec.width, plataforma1Rec.height, BLUE);
		DrawRectangle(plataforma2Rec.x, plataforma2Rec.y, plataforma2Rec.width, plataforma2Rec.height, BLUE);
		DrawRectangle(plataforma3Rec.x, plataforma3Rec.y, plataforma3Rec.width, plataforma3Rec.height, BLUE);
		DrawRectangle(plataforma4Rec.x, plataforma4Rec.y, plataforma4Rec.width, plataforma4Rec.height, BLUE);
		DrawRectangle(plataforma5Rec.x, plataforma5Rec.y, plataforma5Rec.width, plataforma5Rec.height, BLUE);
		DrawRectangle(plataforma6Rec.x, plataforma6Rec.y, plataforma6Rec.width, plataforma6Rec.height, BLUE);
		DrawRectangle(plataforma7Rec.x, plataforma7Rec.y, plataforma7Rec.width, plataforma7Rec.height, BLUE);
		DrawTextureEx(buttonTexture, { sliderButton.x, sliderButton.y }, 0.0f, 0.3f, WHITE);
		DrawRectangle(slider.x, slider.y, slider.width, slider.height, LIGHTGRAY);
		DrawTextureEx(keyTexture, { keyRec.x, keyRec.y }, 0.0f, 0.06f, WHITE);
		DrawTextureEx(doorTexture, { exitDoorRec.x, exitDoorRec.y }, 0.0f, 0.1f, WHITE);
        DrawTextureEx(playerTexture, playerPos, 0.0f, 0.15f, WHITE);

        EndDrawing();
    }
	UnloadTexture(playerTexture);
	UnloadTexture(keyTexture);
	UnloadTexture(doorTexture);
    CloseWindow();
    return 0;
}

