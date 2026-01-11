#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <memory.h>
#include "raylib.h"
#include "raymath.h"
#include "arena_utility.h"
#include "darray_utility.h"

bool update(float dt, Vector2* vp, Vector2 cs, Vector2 v_map_size, DArray* vec_map)
{
    Vector2 v_mouse = { (float)GetMouseX(), (float)GetMouseY() };
    Vector2 v_mouse_cell = { v_mouse.x / cs.x, v_mouse.y / cs.y };
    Vector2 v_cell = { (int)v_mouse_cell.x, (int)v_mouse_cell.y };  // round down

    // Paint with the right mouse button for solid tiles
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        DArray_Set_T(int, vec_map, (v_cell.y * v_map_size.x + v_cell.x), 1);
    }

    if (IsKeyDown(KEY_W)) vp->y -= 25.0f * dt;
    if (IsKeyDown(KEY_S)) vp->y += 25.0f * dt;
    if (IsKeyDown(KEY_A)) vp->x -= 25.0f * dt;
    if (IsKeyDown(KEY_D)) vp->x += 25.0f * dt;

    // --- DDA Algorithm ---

    // Form ray cast from player into the scene
    Vector2 v_ray_start = *vp;
    Vector2 v_ray_dir = Vector2Normalize(Vector2Subtract(v_mouse_cell, *vp));

    Vector2 v_ray_unit_step_size = 
    { 
        sqrtf(1 + (v_ray_dir.y / v_ray_dir.x) * (v_ray_dir.y / v_ray_dir.x)), 
        sqrtf(1 + (v_ray_dir.x / v_ray_dir.y) * v_ray_dir.x / v_ray_dir.y) 
    };

    Vector2 v_map_tile_check = { (int)v_ray_start.x, (int)v_ray_start.y };
    Vector2 v_ray_len_1D;   // a for columns, b for rows (both accumulated)

    Vector2 v_step;

    if (v_ray_dir.x < 0)
    {
        v_step.x = -1;
        v_ray_len_1D.x = (v_ray_start.x - (float)v_map_tile_check.x) * v_ray_unit_step_size.x;
    }
    else
    {
        v_step.x = 1;
        v_ray_len_1D.x = ((float)v_map_tile_check.x + 1 - v_ray_start.x) * v_ray_unit_step_size.x;
    }

    if (v_ray_dir.y < 0)
    {
        v_step.y = -1;
        v_ray_len_1D.y = (v_ray_start.y - (float)v_map_tile_check.y) * v_ray_unit_step_size.y;
    }
    else
    {
        v_step.y = 1;
        v_ray_len_1D.y = ((float)v_map_tile_check.y + 1 - v_ray_start.y) * v_ray_unit_step_size.y;
    }

    bool tile_found = false;
    float max_dist = 100.0f;
    float dist = 0.0f;
    while (!tile_found && dist < max_dist)
    {
        if (v_ray_len_1D.x < v_ray_len_1D.y)
        {
            v_map_tile_check.x += v_step.x;
            dist = v_ray_len_1D.x;
            v_ray_len_1D.x += v_ray_unit_step_size.x;
        }
        else
        {
            v_map_tile_check.y += v_step.y;
            dist = v_ray_len_1D.y;
            v_ray_len_1D.y += v_ray_unit_step_size.y;
        }

        if (v_map_tile_check.x >= 0 && v_map_tile_check.x < v_map_size.x && v_map_tile_check.y >=0 && v_map_tile_check.y < v_map_size.y)
        {
            int tile = DArray_Get_T(int, vec_map, (v_map_tile_check.y * v_map_size.x + v_map_tile_check.x));

            if (tile == 1)
            {
                tile_found = true;
            }
        }
    }

    Vector2 v_intersect;
    if (tile_found)
    {
        v_intersect = Vector2Add(v_ray_start, Vector2Multiply(v_ray_dir, (Vector2){dist, dist}));
    }

    // ---------------------

    ClearBackground(BLACK);

    BeginDrawing();

    // Draw the map
    for (int y = 0; y < v_map_size.y; ++y)
    {
        for (int x = 0; x < v_map_size.x; ++x)
        {
            int cell = DArray_Get_T(int, vec_map, (y * v_map_size.x + x));
            if (cell == 1)
            {
                DrawRectangle(x * cs.x, y * cs.y, cs.x, cs.y, BLUE);
            }

            // Draw Cell Border
            DrawRectangleLines(x * cs.x, y * cs.y, cs.x, cs.y, DARKGRAY);
        }
    }

    // Draw a ray between the player and mouse if the left mouse button is held
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        DrawLine(vp->x * cs.x, vp->y * cs.y, v_mouse.x, v_mouse.y, WHITE);

        if (tile_found)
        {
            DrawCircle(v_intersect.x * cs.x, v_intersect.y * cs.y, 4.0f, YELLOW);
        }
    }

    // Draw player
    DrawCircle(vp->x * cs.x, vp->y * cs.y, 4.0f, RED);

    // Draw mouse
    DrawCircle(v_mouse.x, v_mouse.y, 4.0f, GREEN);

    EndDrawing();
}

int main(void)
{
    printf("Hello World!\n");

    Vector2 v_player = { 0,0 };
    Vector2 v_map_size = { 64, 62 };
    Vector2 v_cell_size = { 16, 16 };

    InitWindow(v_map_size.x * v_cell_size.x, v_map_size.y * v_cell_size.y, "Raycaster");

    DArray vec_map = DArray_Create_T(int, v_map_size.x * v_map_size.y, NULL);

    // vec_map.size = v_map_size.x * v_map_size.y;
    // memset(vec_map.data, 0, vec_map.size * sizeof(int));
    for (int i = 0; i < v_map_size.x * v_map_size.y; ++i)
    {
        int zero = 0;
        DArray_Push_T(int, &vec_map, zero);
    }

    while(!WindowShouldClose())
    {
        update(GetFrameTime(), &v_player, v_cell_size, v_map_size, &vec_map);
    }

    CloseWindow();

    return 0;
}

