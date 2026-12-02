/*
    ui.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "core/jobs.hpp"
#include "overlay/overlay.hpp"
#include "overlay/x11util.hpp"
// clang-format off
#define stbrp_setup_heuristic         nk_stbrp_setup_heuristic
#define stbrp_setup_allow_out_of_mem  nk_stbrp_setup_allow_out_of_mem
#define stbrp_init_target             nk_stbrp_init_target
#define stbrp_pack_rects              nk_stbrp_pack_rects
// clang-format on

#include <GL/glew.h>

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_IMPLEMENTATION
#define NK_GLFW_GL3_IMPLEMENTATION
#include "nuklear.h"
#include "nuklear_glfw_gl3.h"

namespace spiral::ui {

struct nk_glfw glfw = {0};
struct nk_context *nk;

constexpr int MAX_VERTEX_BUFFER = 512 * 1024;
constexpr int MAX_ELEMENT_BUFFER = 128 * 1024;

struct nk_text_edit edit{0};
void init() {
    glewInit();
    glGetError();

    auto win = glfwGetCurrentContext();
    nk = nk_glfw3_init(&glfw, win, NK_GLFW3_INSTALL_CALLBACKS);

    struct nk_font_atlas *atlas;
    nk_glfw3_font_stash_begin(&glfw, &atlas);
    /*struct nk_font *clean = nk_font_atlas_add_from_file(atlas,
     * "../../../extra_font/ProggyClean.ttf", 12, 0);*/
    nk_glfw3_font_stash_end(&glfw);

    // nk_style_set_font(ctx, &clean->handle);

    nk_textedit_init_default(&edit);
}
void cleanup() {
    nk_glfw3_shutdown(&glfw);
}

void showMenu(bool *active) {
    if (nk_begin(nk, "Executor", nk_rect(50, 50, 230, 250),
                 NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE |
                     NK_WINDOW_MINIMIZABLE | NK_WINDOW_TITLE)) {
        *active = nk_window_is_any_hovered(nk) ||
                  (nk->current && nk->current->is_dragging);

        nk_layout_row_dynamic(nk, 120, 1);
        nk_edit_buffer(nk, NK_EDIT_BOX, &edit, nk_filter_default);

        nk_layout_row_static(nk, 30, 80, 1);
        if (nk_button_label(nk, "execute"))
            jobs::queueScript(std::string(nk_str_get_const(&edit.string),
                                          nk_str_len_char(&edit.string)));

        // nk_layout_row_dynamic(nk, 12, 1);
        // nk_label(nk, "hi", NK_TEXT_LEFT);
        // nk_label(nk, "hi", NK_TEXT_LEFT);
        // nk_label(nk, "hi", NK_TEXT_LEFT);
    }
    nk_end(nk);
}
static bool last_active_state = false;
void newFrame(bool show_menu) {
    nk_glfw3_new_frame(&glfw);

    bool active = false;
    if (show_menu)
        ui::showMenu(&active);

    if (active != last_active_state) {
        if (active)
            x11util::captureInputOn();
        else
            x11util::captureInputOff();
    }
    last_active_state = active;
}

void render() {
    overlay::raylibFlush();

    nk_glfw3_render(&glfw, NK_ANTI_ALIASING_ON, MAX_VERTEX_BUFFER,
                    MAX_ELEMENT_BUFFER);

    glUseProgram(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_SCISSOR_TEST);
    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    overlay::raylibResyncBlend();
}

}  // namespace spiral::ui
