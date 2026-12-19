#include "raylib.h"
#include "resource_dir.h"
#include "player.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <iostream>

int main(void) {
    // Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
    SearchAndSetResourceDir("resources");

    InitWindow(800, 450, "raylib - custom rectangle shader");

    // Load fragment shader (pass 0 for default vertex shader)
    Shader shader = LoadShader(0, "shaders/rect_shader.frag");
    TraceLog(LOG_INFO, "Current working directory: %s", GetWorkingDirectory());

    // Get uniform locations
    int rectLoc = GetShaderLocation(shader, "uRect");
    int timeLoc = GetShaderLocation(shader, "uTime");

    Rectangle rec = { 250, 125, 200, 200 };
    float rectData[4] = { rec.x, rec.y, rec.width, rec.height };
    SetShaderValue(shader, rectLoc, rectData, SHADER_UNIFORM_VEC4);

	float cameraRot = 0.0f;
    Camera2D camera = { 0 };
    camera.target = Vector2(400, 225);
    camera.offset = Vector2(800 / 2.0f, 450 / 2.0f);
    camera.zoom = 1.0f;

	Player player;

    SetTargetFPS(60);

	bool showMessageBox = false;

    while (!WindowShouldClose()) {
        float time = (float)GetTime();
        SetShaderValue(shader, timeLoc, &time, SHADER_UNIFORM_FLOAT);

		//cameraRot = time * 20.0f; // Rotate camera over time
		//camera.rotation = cameraRot;


        BeginDrawing();
        ClearBackground(RAYWHITE);

		BeginMode2D(camera);

#if _DEBUG
        if (GuiButton(Rectangle{ 24, 24, 120, 30 }, "#191#Show Message")) showMessageBox = true;

        if (showMessageBox)
        {
            int btnActive = -1;
            GuiMessageBox(Rectangle{ 85, 70, 250, 100 },
                "#191#Message Box", "Hi! This is a message!", "Nice;Cool", &btnActive);

            //if (btnActive >= 0) showMessageBox = false;
        }
#endif
        // Activate custom shader
        BeginShaderMode(shader);
        DrawRectangleRec(rec, WHITE);
        EndShaderMode();

        player.Update();
        
        EndMode2D();
        EndDrawing();


    }

    UnloadShader(shader);
    CloseWindow();
    return 0;
}
