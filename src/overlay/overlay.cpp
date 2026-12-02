/*
    overlay.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

// vibecoded using Sonnet 5.5

#include "overlay/overlay.hpp"

#include <raylib.h>
#include <rlgl.h>
#include <unistd.h>

#include <cstdio>
#include <vector>

#include "lua/environment/drawing.hpp"
#include "overlay/ui.hpp"
#include "overlay/x11util.hpp"

namespace spiral::overlay {

int window_width = 800;
int window_height = 600;

void init() {
    // TODO: properly wait for game window (for early inject times)

    if (!x11util::init()) {
        puts("[spiral] failed to find X11 window. quitting...");
        init_state = Failed;
        return;
    }

    SetTraceLogLevel(LOG_WARNING);

    SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED |
                   FLAG_WINDOW_TOPMOST | FLAG_WINDOW_MOUSE_PASSTHROUGH);
    InitWindow(window_width, window_height, "spiral_overlay");

    ui::init();

    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    init_state = Succeeded;

    bool show_menu = true;
    bool passthrough = false;
    while (true) {
        // TODO: close vortex window when overlay is requested to close
        // if (WindowShouldClose()) {
        //     CLOSE VORTEX WINDOW
        //     break;
        // }

        if (closed)
            break;

        if (!passthrough)
            passthrough = x11util::allowPassthrough();

        x11util::GameWindow game_window = x11util::findGameWindow();
        if (game_window.ok) {
            SetWindowPosition(game_window.x, game_window.y);
            if (GetScreenWidth() != game_window.w ||
                GetScreenHeight() != game_window.h) {
                SetWindowSize(game_window.w, game_window.h);
                window_width = game_window.w;
                window_height = game_window.h;
            }
        }

        x11util::MouseState mouse = x11util::getMouseState();
        int mx = mouse.x - game_window.x;
        int my = mouse.y - game_window.y;

        {
            static bool last_insert = false;
            bool insert = x11util::isKeyDown(XK_Insert);
            if (insert && !last_insert)
                show_menu = !show_menu;
            last_insert = insert;
        }

        BeginDrawing();
        ClearBackground(BLANK);

        ui::newFrame(show_menu);

        {
            char text[256];
            snprintf(text, 256, "spiral by techhog - %d fps", GetFPS());
            int size = 18;

            int measured = MeasureText(text, size);
            int posx = window_width - measured - 5;
            int posy = window_height - size - 5;

            DrawText(text, posx, posy, 20, (Color){255, 255, 255, 130});
            DrawText(text, posx + 3, posy + 3, 20, (Color){0, 0, 0, 130});
        }

        {
            static std::vector<environment::drawing::RenderJob> job_queue;
            environment::drawing::swapJobQueue(job_queue);

            for (const auto &job : job_queue) {
                switch (job.tag) {
                    case environment::drawing::RenderJob::Line:
                        DrawLineEx(Vector2{static_cast<float>(job.line.x1),
                                           static_cast<float>(job.line.y1)},
                                   Vector2{static_cast<float>(job.line.x2),
                                           static_cast<float>(job.line.y2)},
                                   job.line.thickness, RED);
                        break;
                }
            }

            job_queue.clear();
        }

        ui::render();

        EndDrawing();
    }
}

void cleanup() {
    if (closed)
        return;
    closed = true;

    if (init_state != Succeeded)
        return;

    CloseWindow();
    ui::cleanup();
    x11util::cleanup();
}

void raylibFlush() {
    rlDrawRenderBatchActive();
}
void raylibResyncBlend() {
    rlSetBlendMode(RL_BLEND_ALPHA);
}

}  // namespace spiral::overlay
