#include "raylib.h"

<<<<<<< HEAD
int main(void)
{
  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "Camera");
  
  //Define Camera
  Camera3D camera = {0};
  camera.position = (Vector3){10.0f, 10.0f, 10.0f};
  camera.target = (Vector3){0.0f, 0.0f, 0.0f};
  camera.up = (Vector3){0.0f, 1.0f, 0.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;

  Vector3 cubePosition = {0.0f, 0.0f, 0.0f};

  DisableCursor(); //Limit cursor to relative movement outside the window

  SetTargetFPS(60);

  //Main Game loop
  while(!WindowShouldClose())
  {
    UpdateCamera(&camera, CAMERA_FREE);

    if(IsKeyPressed(KEY_Z)) camera.target = (Vector3){0.0f, 0.0f, 0.0f};

    //Draw 
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(camera);
    DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
    DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);

    DrawGrid(10, 1.0f);
    EndMode3D();
    EndDrawing();
  }

  CloseWindow();

  return 0;
=======
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [models] example - cubicmap rendering");

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 16.0f, 14.0f, 16.0f };     // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };          // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };              // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                    // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;                 // Camera projection type

	Vector3 cubePosition = {0.0f, 0.0f, 0.0f};
	
    // Image imCubicmap = LoadImage("/home/V/Game/forest.png"); // Load cubicmap image (RAM)
    // 32x16 map: black = floor, white = cube
    Image imCubicmap = GenImageColor(32, 16, BLACK);
    ImageDrawRectangle(&imCubicmap, 0, 0, 32, 1, WHITE);    // top wall
    ImageDrawRectangle(&imCubicmap, 0, 15, 32, 1, WHITE);   // bottom wall
    ImageDrawRectangle(&imCubicmap, 0, 0, 1, 16, WHITE);    // left wall
    ImageDrawRectangle(&imCubicmap, 31, 0, 1, 16, WHITE);   // right wall
    ImageDrawRectangle(&imCubicmap, 8, 4, 4, 4, WHITE);     // block
    ImageDrawRectangle(&imCubicmap, 20, 9, 6, 2, WHITE);    // another block
    Texture2D texCubicmap = LoadTextureFromImage(imCubicmap); // Convert image to texture to display (VRAM)

    Mesh mesh = GenMeshCubicmap(imCubicmap, (Vector3){ 1.0f, 1.0f, 1.0f });
    Model model = LoadModelFromMesh(mesh);

    // NOTE: By default each cube is mapped to one part of texture atlas
    Texture2D texAtlas = LoadTexture("/home/V/Game/textures/ground.png");    // Load map exture
    model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texAtlas;    // Set map diffuse texture

    Vector3 mapPosition = { -16.0f, 0.0f, -8.0f };          // Set model position

    UnloadImage(imCubicmap);     // Unload cubesmap image from RAM, already uploaded to VRAM

    bool pause = false;     // Pause camera orbital rotation (and zoom)

	DisableCursor();
	
    SetTargetFPS(60);                   // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())        // Detect window close button or ESC key
    {
    	UpdateCamera(&camera, CAMERA_FREE);
        // Update
        //----------------------------------------------------------------------------------
        if (IsKeyPressed(KEY_P)) pause = !pause;

        if (!pause) UpdateCamera(&camera, CAMERA_ORBITAL);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                DrawModel(model, mapPosition, 1.0f, WHITE);
                DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);

				DrawGrid(100, 1.0f);
				
            EndMode3D();

            DrawTextureEx(texCubicmap, (Vector2){ screenWidth - texCubicmap.width*4.0f - 20, 20.0f }, 0.0f, 4.0f, WHITE);
            DrawRectangleLines(screenWidth - texCubicmap.width*4 - 20, 20, texCubicmap.width*4, texCubicmap.height*4, GREEN);

            DrawText("cubicmap image used to", 658, 90, 10, GRAY);
            DrawText("generate map 3d model", 658, 104, 10, GRAY);

            DrawFPS(10, 10);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    UnloadTexture(texCubicmap);    // Unload cubicmap texture
    UnloadTexture(texAtlas);     // Unload map texture
    UnloadModel(model);         // Unload map model

    CloseWindow();              // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
>>>>>>> master
}
