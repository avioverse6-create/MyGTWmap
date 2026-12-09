#include "raylib.h"
#include "raymath.h"
#include <cmath>

static constexpr float WORLD_SIZE = 20000.0f;
static constexpr float MOVE_SPEED = 90.0f;

static Vector2 ClampStick(Vector2 p, Vector2 center, float radius) {
    Vector2 d = Vector2Subtract(p, center);
    float len = Vector2Length(d);
    if (len > radius) d = Vector2Scale(d, radius / len);
    return Vector2Scale(d, 1.0f / radius);
}
static void DrawStick(Vector2 center, Vector2 value, const char* label) {
    DrawCircleV(center, 58, Fade(DARKGRAY, 0.48f));
    DrawCircleLines((int)center.x, (int)center.y, 58, Fade(RAYWHITE, 0.55f));
    DrawCircleV(Vector2Add(center, Vector2Scale(value, 31)), 25, Fade(RAYWHITE, 0.78f));
    DrawText(label, (int)center.x - 18, (int)center.y + 69, 13, RAYWHITE);
}
int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "MyGTWmap");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    Camera3D camera{};
    camera.position = {0, 35, 80}; camera.target = {0, 0, 0};
    camera.up = {0, 1, 0}; camera.fovy = 65; camera.projection = CAMERA_PERSPECTIVE;

    Mesh mesh = GenMeshPlane(WORLD_SIZE, WORLD_SIZE, 1, 1);
    for (int i = 0; i < mesh.vertexCount * 2; ++i) mesh.texcoords[i] *= 1800.0f;
    UploadMesh(&mesh, false);
    Model ground = LoadModelFromMesh(mesh);

    Texture2D grass{};
    bool hasGrass = false;
    if (FileExists("assets/grasstype4.png")) {
        grass = LoadTexture("assets/grasstype4.png");
        if (grass.id) {
            SetTextureWrap(grass, TEXTURE_WRAP_REPEAT);
            SetTextureFilter(grass, TEXTURE_FILTER_BILINEAR);
            ground.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = grass;
            hasGrass = true;
        }
    }

    float yaw = 0, pitch = -0.22f;
    Vector2 leftStick{0, 0}, rightStick{0, 0};
    int moveTouch = -1, lookTouch = -1;
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        int sw = GetScreenWidth(), sh = GetScreenHeight();
        Vector2 moveCenter{95, (float)sh - 112}, lookCenter{(float)sw - 100, (float)sh - 112};
        Vector2 move{0, 0}, look{0, 0};
        bool ascend = false, descend = false, sprint = IsKeyDown(KEY_LEFT_SHIFT);

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) move.y -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) move.y += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) move.x -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1;
        ascend = IsKeyDown(KEY_E) || IsKeyDown(KEY_SPACE);
        descend = IsKeyDown(KEY_Q);
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            Vector2 md = GetMouseDelta();
            look.x = md.x * 0.004f; look.y = md.y * 0.004f;
        }

        for (int i = 0; i < GetTouchPointCount(); ++i) {
            int id = GetTouchPointId(i);
            Vector2 p = GetTouchPosition(i);
            if (moveTouch == -1 && p.x < sw * 0.48f && p.y > sh * 0.48f) moveTouch = id;
            else if (lookTouch == -1 && p.x >= sw * 0.48f && p.y > sh * 0.30f) lookTouch = id;
            if (id == moveTouch) move = ClampStick(p, moveCenter, 58);
            if (id == lookTouch) {
                static Vector2 previous{};
                look.x += (p.x - previous.x) * 0.006f;
                look.y += (p.y - previous.y) * 0.006f;
                previous = p;
            }
        }
        if (GetTouchPointCount() == 0) { moveTouch = lookTouch = -1; leftStick = rightStick = {0, 0}; }
        else leftStick = move;

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 p = GetMousePosition();
            if (p.x < sw * 0.48f && p.y > sh * 0.48f) move = ClampStick(p, moveCenter, 58);
            else if (p.x > sw * 0.48f && p.y > sh * 0.30f) {
                Vector2 md = GetMouseDelta(); look.x += md.x * 0.006f; look.y += md.y * 0.006f;
            }
        }

        yaw += look.x;
        pitch = Clamp(pitch + look.y, -1.45f, 1.45f);
        Vector3 forward{sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch)};
        Vector3 right{cosf(yaw), 0, sinf(yaw)};
        float speed = MOVE_SPEED * (sprint ? 3.0f : 1.0f);
        Vector3 velocity = Vector3Add(Vector3Scale(forward, -move.y * speed), Vector3Scale(right, move.x * speed));
        camera.position = Vector3Add(camera.position, Vector3Scale(velocity, dt));
        if (ascend) camera.position.y += speed * dt;
        if (descend) camera.position.y -= speed * dt;
        camera.position.y = Clamp(camera.position.y + GetMouseWheelMove() * 12.0f, 2, 2500);
        camera.target = Vector3Add(camera.position, Vector3Scale(forward, 100));

        BeginDrawing();
        ClearBackground({112, 169, 205, 255});
        BeginMode3D(camera);
            DrawModel(ground, {0, 0, 0}, 1, {205, 255, 190, 255});
        EndMode3D();
        DrawRectangle(12, 12, 245, 58, Fade(BLACK, 0.42f));
        DrawText("MyGTWmap | C++ 3D terrain", 24, 21, 17, RAYWHITE);
        DrawText(TextFormat("X %.0f  Y %.0f  Z %.0f", camera.position.x, camera.position.y, camera.position.z), 24, 44, 12, RAYWHITE);
        DrawStick(moveCenter, leftStick, "MOVE"); DrawStick(lookCenter, rightStick, "LOOK");
        if (!hasGrass) {
            DrawRectangle(12, 78, 290, 28, Fade(BLACK, 0.45f));
            DrawText("Missing assets/grasstype4.png", 20, 86, 11, YELLOW);
        }
        EndDrawing();
    }
    if (hasGrass) UnloadTexture(grass);
    UnloadModel(ground);
    CloseWindow();
    return 0;
}