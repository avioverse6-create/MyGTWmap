#include "raylib.h"
#include "raymath.h"
#include <cmath>

static constexpr float WORLD_SIZE = 20000.0f;
static constexpr float MOVE_SPEED = 65.0f;
static constexpr float LOOK_SENSITIVITY = 0.0045f;

static Vector2 ClampStick(Vector2 p, Vector2 center, float radius) {
    Vector2 d = Vector2Subtract(p, center);
    float len = Vector2Length(d);
    if (len > radius && len > 0.0f) d = Vector2Scale(d, radius / len);
    return Vector2Scale(d, 1.0f / radius);
}

static void DrawMoveStick(Vector2 center, Vector2 value) {
    DrawCircleV(center,  60, Fade(BLACK, 0.20f));
    DrawCircleLines((int)center.x, (int)center.y, 60, Fade(RAYWHITE, 0.30f));
    DrawCircleV(Vector2Add(center, Vector2Scale(value, 31)), 27, Fade(RAYWHITE, 0.72f));
}

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "MyGTWmap");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    Camera3D camera{};
    camera.position = {0, 35, 80};
    camera.target = {0, 0, 0};
    camera.up = {0, 1, 0};
    camera.fovy = 65;
    camera.projection = CAMERA_PERSPECTIVE;

    Mesh mesh = GenMeshPlane(WORLD_SIZE, WORLD_SIZE, 1, 1);
    for (int i = 0; i < mesh.vertexCount * 2; ++i) mesh.texcoords[i] *= 1800.0f;
    UploadMesh(&mesh, false);
    Model ground = LoadModelFromMesh(mesh);

    // Android packages assets at the asset root; desktop CMake keeps them in assets/.
    Texture2D grass{};
    bool hasGrass = false;
    const char* texturePaths[] = {"grasstype4.png", "assets/grasstype4.png"};
    for (const char* path : texturePaths) {
        if (FileExists(path)) {
            grass = LoadTexture(path);
            if (grass.id != 0) {
                SetTextureWrap(grass, TEXTURE_WRAP_REPEAT);
                SetTextureFilter(grass, TEXTURE_FILTER_BILINEAR);
                ground.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = grass;
                hasGrass = true;
                break;
            }
        }
    }

    float yaw = 0.0f;
    float pitch = -0.28f;
    Vector2 move{0, 0};
    int moveTouch = -1;
    int lookTouch = -1;
    Vector2 previousLook{0, 0};
    Vector2 moveCenter{100, 0};

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        const int sw = GetScreenWidth();
        const int sh = GetScreenHeight();
        moveCenter = {100.0f, (float)sh - 112.0f};
        move = {0, 0};
        Vector2 lookDelta{0, 0};
        bool ascend = IsKeyDown(KEY_E) || IsKeyDown(KEY_SPACE);
        bool descend = IsKeyDown(KEY_Q);
        const bool sprint = IsKeyDown(KEY_LEFT_SHIFT);

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) move.y -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) move.y += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) move.x -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1;

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            Vector2 md = GetMouseDelta();
            lookDelta = {md.x * LOOK_SENSITIVITY, md.y * LOOK_SENSITIVITY};
        }

        bool foundMove = false;
        bool foundLook = false;
        for (int i = 0; i < GetTouchPointCount(); ++i) {
            const int id = GetTouchPointId(i);
            const Vector2 p = GetTouchPosition(i);

            if (id == moveTouch) {
                foundMove = true;
                move = ClampStick(p, moveCenter, 60.0f);
            } else if (id == lookTouch) {
                foundLook = true;
                lookDelta.x += (p.x - previousLook.x) * LOOK_SENSITIVITY;
                lookDelta.y += (p.y - previousLook.y) * LOOK_SENSITIVITY;
                previousLook = p;
            } else if (moveTouch == -1 && p.x < sw * 0.46f && p.y > sh * 0.48f) {
                moveTouch = id;
                foundMove = true;
                move = ClampStick(p, moveCenter, 60.0f);
            } else if (lookTouch == -1 && p.x >= sw * 0.46f) {
                lookTouch = id;
                previousLook = p;
                foundLook = true;
            }
        }
        if (!foundMove) moveTouch = -1;
        if (!foundLook) lookTouch = -1;

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 p = GetMousePosition();
            if (p.x < sw * 0.46f && p.y > sh * 0.48f)
                move = ClampStick(p, moveCenter, 60.0f);
            else if (p.x >= sw * 0.46f) {
                Vector2 md = GetMouseDelta();
                lookDelta.x += md.x * LOOK_SENSITIVITY;
                lookDelta.y += md.y * LOOK_SENSITIVITY;
            }
        }

        yaw += lookDelta.x;
        pitch = Clamp(pitch + lookDelta.y, -1.35f, 1.35f);

        Vector3 forward{sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch)};
        Vector3 flatForward{sinf(yaw), 0.0f, -cosf(yaw)};
        Vector3 right{cosf(yaw), 0.0f, sinf(yaw)};
        const float speed = MOVE_SPEED * (sprint ? 2.5f : 1.0f);
        Vector3 velocity = Vector3Add(
            Vector3Scale(flatForward, -move.y * speed),
            Vector3Scale(right, move.x * speed)
        );
        camera.position = Vector3Add(camera.position, Vector3Scale(velocity, dt));
        if (ascend) camera.position.y += speed * dt;
        if (descend) camera.position.y -= speed * dt;
        camera.position.y = Clamp(camera.position.y + GetMouseWheelMove() * 12.0f, 3.0f, 2500.0f);
        camera.target = Vector3Add(camera.position, Vector3Scale(forward, 100.0f));

        BeginDrawing();
        ClearBackground({112, 169, 205, 255});
        BeginMode3D(camera);
            DrawModel(ground, {0, 0, 0}, 1.0f, WHITE);
        EndMode3D();

        // Minimal mobile movement control; no debug labels or developer HUD.
        if (moveTouch != -1 || (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && GetMouseX() < sw * 0.46f))
            DrawMoveStick(moveCenter, move);

        EndDrawing();
    }

    if (hasGrass) UnloadTexture(grass);
    UnloadModel(ground);
    CloseWindow();
    return 0;
}
