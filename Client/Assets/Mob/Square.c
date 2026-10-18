// Copyright (C) 2024 Paul Johnson
// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see https://www.gnu.org/licenses/.

#include <Client/Assets/Render.h>

#include <Client/Renderer/Renderer.h>

#define SQUARE_RADIUS 30.0f
#define SQUARE_FILL 0xffffe869
#define SQUARE_STROKE 0xffcfbc55

void rr_square_draw(struct rr_renderer *renderer)
{
    float s = SQUARE_RADIUS * 0.707f;

    rr_renderer_scale(renderer, 4.0f);
    rr_renderer_set_fill(renderer, SQUARE_FILL);
    rr_renderer_set_stroke(renderer, SQUARE_STROKE);
    rr_renderer_set_line_width(renderer, 0.15f * SQUARE_RADIUS);
    rr_renderer_set_line_cap(renderer, 1);
    rr_renderer_set_line_join(renderer, 1);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -s, -s);
    rr_renderer_line_to(renderer, s, -s);
    rr_renderer_line_to(renderer, s, s);
    rr_renderer_line_to(renderer, -s, s);
    rr_renderer_line_to(renderer, -s, -s);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);
}