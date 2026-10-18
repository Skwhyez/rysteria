// Copyright (C) 2024 Paul Johnson
// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <Client/Assets/RenderFunctions.h>

#include <math.h>
#include <stdlib.h>

#include <Client/Assets/Render.h>
#include <Client/Renderer/Renderer.h>
#include <Shared/StaticData.h>

// head, body, legs, tail, IN THAT ORDER

static void rr_renderer_draw_sandstorm_layer(struct rr_renderer *renderer,
                                              float cx, float cy,
                                              float radius, int sides,
                                              float roundness,
                                              uint32_t fill, uint32_t stroke)
{
    rr_renderer_set_fill(renderer, fill);
    rr_renderer_set_stroke(renderer, stroke);
    rr_renderer_set_line_width(renderer, 4.0f);
    rr_renderer_set_line_join(renderer, 1);
    rr_renderer_begin_path(renderer);

    if (sides > 16) sides = 16;

    float px[16], py[16];
    for (int i = 0; i < sides; ++i)
    {
        float angle = (float)i * 2.0f * (float)M_PI / (float)sides;
        px[i] = cx + radius * cosf(angle);
        py[i] = cy + radius * sinf(angle);
    }

    float t = roundness * 0.5f;

    int prev0 = sides - 1;
    float sx0 = px[0] + t * (px[prev0] - px[0]);
    float sy0 = py[0] + t * (py[prev0] - py[0]);
    rr_renderer_move_to(renderer, sx0, sy0);

    for (int i = 0; i < sides; ++i)
    {
        int prev = (i - 1 + sides) % sides;
        int next = (i + 1) % sides;

        float sx = px[i] + t * (px[prev] - px[i]);
        float sy = py[i] + t * (py[prev] - py[i]);
        float ex = px[i] + t * (px[next] - px[i]);
        float ey = py[i] + t * (py[next] - py[i]);

        float sx_next = px[next] + t * (px[i] - px[next]);
        float sy_next = py[next] + t * (py[i] - py[next]);

        rr_renderer_quadratic_curve_to(renderer, px[i], py[i], ex, ey);
        rr_renderer_line_to(renderer, sx_next, sy_next);
    }

    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);
}

void rr_sandstorm_outer_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_sandstorm_layer(renderer, 0.0f, 0.0f, 190.0f, 6, 0.25f,
                                     0xffd5c7a6, 0xffd5c7a6);
}
void rr_sandstorm_middle_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_sandstorm_layer(renderer, 0.0f, 0.0f, 130.0f, 6, 0.25f,
                                     0xffbfb295, 0xffbfb295);
}
void rr_sandstorm_inner_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_sandstorm_layer(renderer, 0.0f, 0.0f, 66.0f, 6, 0.25f,
                                     0xffa99e84, 0xffa99e84);
}
static void rr_renderer_draw_pinwheel_star_layer(struct rr_renderer *renderer,
                                                  uint32_t fill, uint8_t layer)
{
    rr_renderer_set_fill(renderer, fill);
    rr_renderer_begin_path(renderer);
    if (layer == 0)
    {
        rr_renderer_move_to(renderer, -59.0435, 111.1377);
        rr_renderer_bezier_curve_to(renderer, -64.8104, 119.5666, -69.8338, 130.6403, -81.4435, 128.0318);
        rr_renderer_bezier_curve_to(renderer, -93.8778, 118.2273, -100.0733, 103.2705, -105.2243, 88.6337);
        rr_renderer_bezier_curve_to(renderer, -111.3147, 71.2028, -115.9337, 53.7099, -120.4939, 35.8337);
        rr_renderer_bezier_curve_to(renderer, -122.2551, 25.8363, -123.9091, 14.6368, -127.0397, 5.1137);
        rr_renderer_bezier_curve_to(renderer, -133.8050, 4.3959, -139.8758, 3.7780, -146.4035, 1.8963);
        rr_renderer_bezier_curve_to(renderer, -148.0345, 0.1386, -149.4028, -1.3360, -151.1384, -3.2063);
        rr_renderer_bezier_curve_to(renderer, -153.4557, -18.2704, -141.1526, -31.6567, -132.6555, -43.2063);
        rr_renderer_bezier_curve_to(renderer, -112.7856, -66.5206, -89.9131, -86.1536, -67.8757, -106.8863);
        rr_renderer_bezier_curve_to(renderer, -71.0981, -113.1515, -73.3297, -119.3818, -75.1951, -126.4063);
        rr_renderer_bezier_curve_to(renderer, -74.9359, -127.6863, -74.6767, -128.9663, -74.4174, -130.2463);
        rr_renderer_bezier_curve_to(renderer, -72.7531, -131.7319, -70.6460, -133.6127, -68.9635, -135.1146);
        rr_renderer_bezier_curve_to(renderer, -59.4206, -137.3277, -51.0024, -137.8062, -41.1235, -136.8346);
        rr_renderer_bezier_curve_to(renderer, -16.8339, -136.2956, 8.9257, -127.7834, 32.4765, -120.3777);
        rr_renderer_bezier_curve_to(renderer, 41.6741, -117.5018, 51.1886, -114.0701, 60.1335, -111.3663);
        rr_renderer_bezier_curve_to(renderer, 64.4497, -118.3310, 67.8411, -125.1493, 75.6765, -128.6658);
        rr_renderer_bezier_curve_to(renderer, 78.2365, -128.1443, 80.7965, -127.6227, 83.3565, -127.1012);
        rr_renderer_bezier_curve_to(renderer, 92.5183, -118.6249, 98.0211, -107.2209, 102.3381, -95.6863);
        rr_renderer_bezier_curve_to(renderer, 109.4569, -76.8104, 114.3327, -57.6827, 119.8545, -38.4063);
        rr_renderer_bezier_curve_to(renderer, 122.1190, -27.2945, 123.8230, -15.8602, 126.8684, -5.1263);
        rr_renderer_bezier_curve_to(renderer, 136.9163, -3.8569, 144.9397, -4.7040, 151.5165, 3.8021);
        rr_renderer_bezier_curve_to(renderer, 151.6694, 5.4126, 151.8223, 7.0231, 151.9752, 8.6337);
        rr_renderer_bezier_curve_to(renderer, 146.8080, 25.3775, 136.4937, 38.1079, 125.1301, 51.5137);
        rr_renderer_bezier_curve_to(renderer, 107.0393, 71.1985, 87.9043, 89.1337, 67.8249, 106.8737);
        rr_renderer_bezier_curve_to(renderer, 71.5232, 115.8766, 77.0424, 122.9488, 72.7965, 132.7136);
        rr_renderer_bezier_curve_to(renderer, 63.8593, 138.7787, 54.0260, 137.6729, 43.6765, 137.1996);
        rr_renderer_bezier_curve_to(renderer, 18.3937, 134.9580, -7.0049, 128.0496, -32.0864, 119.9937);
        rr_renderer_bezier_curve_to(renderer, -41.1157, 117.2654, -50.1859, 114.0003, -59.0435, 111.1377);
        rr_renderer_line_to(renderer, -59.0435, 111.1377);
    }
    else if (layer == 1)
    {
        rr_renderer_move_to(renderer, -60.6428, 37.1137);
        rr_renderer_bezier_curve_to(renderer, -70.0917, 41.7682, -77.7663, 46.3703, -88.1635, 44.8508);
        rr_renderer_bezier_curve_to(renderer, -97.6234, 28.7748, -79.5562, 1.1175, -73.3526, -13.1263);
        rr_renderer_bezier_curve_to(renderer, -70.1422, -19.9530, -66.9318, -26.7796, -63.7214, -33.6063);
        rr_renderer_bezier_curve_to(renderer, -70.9675, -38.2505, -76.6088, -42.8697, -82.7802, -48.6463);
        rr_renderer_bezier_curve_to(renderer, -83.1233, -50.3530, -83.4664, -52.0596, -83.8094, -53.7663);
        rr_renderer_bezier_curve_to(renderer, -77.9089, -62.2017, -69.5754, -62.4815, -59.6835, -65.4123);
        rr_renderer_bezier_curve_to(renderer, -40.6363, -68.2341, -21.7203, -69.5423, -2.7235, -71.2029);
        rr_renderer_bezier_curve_to(renderer, -1.7467, -80.0733, -0.6402, -87.5444, 2.2594, -96.0063);
        rr_renderer_bezier_curve_to(renderer, 3.5851, -96.9016, 4.9108, -97.7969, 6.2365, -98.6922);
        rr_renderer_bezier_curve_to(renderer, 16.9897, -96.3106, 21.8036, -88.8666, 29.7338, -80.9663);
        rr_renderer_bezier_curve_to(renderer, 40.2271, -66.5873, 50.5771, -52.2821, 60.3165, -37.3656);
        rr_renderer_bezier_curve_to(renderer, 69.3426, -41.6019, 77.0966, -46.8468, 87.1965, -46.1150);
        rr_renderer_bezier_curve_to(renderer, 88.1728, -44.8254, 89.1491, -43.5359, 90.1254, -42.2463);
        rr_renderer_bezier_curve_to(renderer, 89.9092, -32.5610, 87.8476, -25.2530, 85.3314, -15.6863);
        rr_renderer_bezier_curve_to(renderer, 77.8509, 0.6355, 70.5515, 17.1249, 62.5565, 33.1093);
        rr_renderer_bezier_curve_to(renderer, 70.2214, 37.8843, 76.3173, 42.5105, 82.4784, 48.9537);
        rr_renderer_bezier_curve_to(renderer, 82.7888, 50.4470, 83.0993, 51.9404, 83.4097, 53.4337);
        rr_renderer_bezier_curve_to(renderer, 82.4320, 54.8661, 81.4543, 56.2986, 80.4765, 57.7310);
        rr_renderer_bezier_curve_to(renderer, 70.1622, 62.0869, 60.5641, 64.6355, 49.4365, 66.7477);
        rr_renderer_bezier_curve_to(renderer, 33.8602, 69.2058, 17.8872, 70.1762, 2.3888, 71.3537);
        rr_renderer_bezier_curve_to(renderer, 1.8245, 80.2758, 1.0936, 87.3833, -1.3841, 95.9937);
        rr_renderer_bezier_curve_to(renderer, -2.4706, 96.9697, -3.5570, 97.9456, -4.6435, 98.9216);
        rr_renderer_bezier_curve_to(renderer, -24.3584, 96.0691, -38.1511, 68.9954, -48.8639, 54.7137);
        rr_renderer_bezier_curve_to(renderer, -52.7902, 48.8470, -56.7165, 42.9804, -60.6428, 37.1137);
        rr_renderer_line_to(renderer, -60.6428, 37.1137);
    }
    else
    {
        rr_renderer_move_to(renderer, -16.8035, 31.4802);
        rr_renderer_bezier_curve_to(renderer, -21.4074, 39.3848, -26.2675, 53.7795, -36.0035, 56.0418);
        rr_renderer_bezier_curve_to(renderer, -41.2303, 50.3180, -39.3975, 43.2645, -39.3975, 35.5137);
        rr_renderer_bezier_curve_to(renderer, -38.5854, 24.1364, -37.2750, 12.9099, -35.9135, 1.5937);
        rr_renderer_bezier_curve_to(renderer, -44.6579, 1.4525, -60.9311, 4.0966, -67.1958, -3.5263);
        rr_renderer_bezier_curve_to(renderer, -62.1880, -12.0513, -53.4182, -14.6087, -44.6435, -19.2376);
        rr_renderer_bezier_curve_to(renderer, -36.8346, -22.5437, -27.7924, -26.6739, -19.7221, -30.0863);
        rr_renderer_bezier_curve_to(renderer, -24.4329, -38.8750, -29.8637, -47.4185, -31.6766, -57.2863);
        rr_renderer_bezier_curve_to(renderer, -31.0922, -58.1091, -30.5079, -58.9319, -29.9235, -59.7547);
        rr_renderer_bezier_curve_to(renderer, -24.6264, -59.5131, -21.0553, -57.1496, -16.1635, -54.7857);
        rr_renderer_bezier_curve_to(renderer, -5.5100, -47.3718, 5.1829, -39.9303, 15.8365, -32.5164);
        rr_renderer_bezier_curve_to(renderer, 16.2254, -32.5597, 16.6142, -32.6030, 17.0031, -32.6463);
        rr_renderer_bezier_curve_to(renderer, 23.2110, -42.3432, 26.5513, -50.2475, 35.6765, -56.4509);
        rr_renderer_bezier_curve_to(renderer, 40.3009, -51.7070, 39.3863, -47.0913, 39.3633, -40.3263);
        rr_renderer_bezier_curve_to(renderer, 38.7768, -27.3866, 36.9441, -14.5271, 35.5865, -1.6063);
        rr_renderer_bezier_curve_to(renderer, 44.7596, -1.4372, 58.7648, -3.4500, 66.4443, 2.5537);
        rr_renderer_bezier_curve_to(renderer, 64.9621, 9.6246, 57.5352, 11.8585, 51.6765, 15.3847);
        rr_renderer_bezier_curve_to(renderer, 40.8142, 20.2015, 29.8933, 25.3796, 19.0751, 30.0737);
        rr_renderer_bezier_curve_to(renderer, 23.7402, 38.2046, 33.4073, 49.5380, 31.3202, 59.5137);
        rr_renderer_bezier_curve_to(renderer, 22.5384, 60.8360, 17.1670, 54.9056, 9.4365, 50.6141);
        rr_renderer_bezier_curve_to(renderer, 3.3916, 46.2062, -10.9166, 35.7728, -16.8035, 31.4802);
        rr_renderer_line_to(renderer, -16.8035, 31.4802);
    }
    rr_renderer_fill(renderer);
}

void rr_whirlpool_outer_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_pinwheel_star_layer(renderer, 0xff6889ae, 0);
}
void rr_whirlpool_middle_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_pinwheel_star_layer(renderer, 0xff577aa0, 1);
}
void rr_whirlpool_inner_draw(struct rr_renderer *renderer)
{
    rr_renderer_draw_pinwheel_star_layer(renderer, 0xff466583, 2);
}

struct rr_renderer_spritesheet mob_sprites[rr_mob_id_max];
struct rr_renderer_spritesheet friendly_mob_sprites[28];
void render_sprite(struct rr_renderer *renderer, uint8_t id, uint32_t pos,
                   uint8_t flags)
{
    if (flags & 1)
    {
        if (flags & 2)
        {
            if (id == rr_mob_id_triceratops) render_sprite_from_cache(renderer, &friendly_mob_sprites[0],pos);
            else if (id == rr_mob_id_trex) render_sprite_from_cache(renderer, &friendly_mob_sprites[1],pos);
            else if (id == rr_mob_id_fern) render_sprite_from_cache(renderer, &friendly_mob_sprites[2],pos);
            else if (id == rr_mob_id_tree) render_sprite_from_cache(renderer, &friendly_mob_sprites[3],pos);
            else if (id == rr_mob_id_pteranodon) render_sprite_from_cache(renderer, &friendly_mob_sprites[4],pos);
            else if (id == rr_mob_id_dakotaraptor) render_sprite_from_cache(renderer, &friendly_mob_sprites[5],pos);
            else if (id == rr_mob_id_pachycephalosaurus) render_sprite_from_cache(renderer, &friendly_mob_sprites[6],pos);
            else if (id == rr_mob_id_ornithomimus) render_sprite_from_cache(renderer, &friendly_mob_sprites[7],pos);
            else if (id == rr_mob_id_ankylosaurus) render_sprite_from_cache(renderer, &friendly_mob_sprites[8],pos);
            else if (id == rr_mob_id_meteor) render_sprite_from_cache(renderer, &friendly_mob_sprites[9],pos);
            else if (id == rr_mob_id_quetzalcoatlus) render_sprite_from_cache(renderer, &friendly_mob_sprites[10],pos);
            else if (id == rr_mob_id_edmontosaurus) render_sprite_from_cache(renderer, &friendly_mob_sprites[11],pos);
            else if (id == rr_mob_id_ant) render_sprite_from_cache(renderer, &friendly_mob_sprites[12],pos);
            else if (id == rr_mob_id_hornet) render_sprite_from_cache(renderer, &friendly_mob_sprites[13],pos);
            else if (id == rr_mob_id_dragonfly) render_sprite_from_cache(renderer, &friendly_mob_sprites[14],pos);
            else if (id == rr_mob_id_honeybee) render_sprite_from_cache(renderer, &friendly_mob_sprites[15],pos);
            else if (id == rr_mob_id_beehive) render_sprite_from_cache(renderer, &friendly_mob_sprites[16],pos);
            else if (id == rr_mob_id_spider) render_sprite_from_cache(renderer, &friendly_mob_sprites[17],pos);
            else if (id == rr_mob_id_house_centipede) render_sprite_from_cache(renderer, &friendly_mob_sprites[18],pos);
            else if (id == rr_mob_id_lanternfly) render_sprite_from_cache(renderer, &friendly_mob_sprites[19],pos);
            else if (id == rr_mob_id_pectinodon) render_sprite_from_cache(renderer, &friendly_mob_sprites[20],pos);
            else if (id == rr_mob_id_square) render_sprite_from_cache(renderer, &friendly_mob_sprites[21],pos);
            else if (id == rr_mob_id_sandstorm) render_sprite_from_cache(renderer, &friendly_mob_sprites[22],pos);
            else if (id == rr_mob_id_kelp) render_sprite_from_cache(renderer, &friendly_mob_sprites[23],pos);
            else if (id == rr_mob_id_king_mackarel) render_sprite_from_cache(renderer, &friendly_mob_sprites[24],pos);
            else if (id == rr_mob_id_seagull) render_sprite_from_cache(renderer, &friendly_mob_sprites[25],pos);
            else if (id == rr_mob_id_sea_snail) render_sprite_from_cache(renderer, &friendly_mob_sprites[26],pos);
            else if (id == rr_mob_id_whirlpool) render_sprite_from_cache(renderer, &friendly_mob_sprites[27],pos);
            else render_sprite_from_cache(renderer, &mob_sprites[id], pos);
        }
        else
            render_sprite_from_cache(renderer, &mob_sprites[id], pos);
    }
    else
        mob_sprites[id].sprites[pos].render(renderer);
}

void rr_renderer_draw_mob(struct rr_renderer *renderer, uint8_t id,
                          float raw_animation_tick, float turning_value,
                          uint8_t flags)
{
    float animation_tick = sinf(raw_animation_tick);
    struct rr_renderer_context_state original_state;
    struct rr_renderer_context_state state;

    rr_renderer_context_state_init(renderer, &original_state);
    // rr_renderer_rotate(renderer, M_PI / 2);
    /*
    function change(line) {
    const split = line.split("renderer,");
    if (split.length === 1)
        return line;
    let part = split[1].split(',').map(x => parseFloat(x));
    let final = [];
    for (let n = 0; n < part.length; n += 2)
        final.push(-part[n+1],part[n]);
    return split[0] + "renderer," + final.map(x=>x.toFixed(2)).join(',') + ");";
    }
    function convert(file) {
    console.log(file.split(";\n").map(x =>
    change(x)).join(";\n").replaceAll(";;",";"))}
    */
    switch (id)
    {
    case rr_mob_id_pachycephalosaurus:
        rr_renderer_scale(renderer, 0.75);
    case rr_mob_id_triceratops:
    case rr_mob_id_trex:
    case rr_mob_id_edmontosaurus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, animation_tick * 10.0f, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, animation_tick * -10.0f, 0);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -75, 0);
        rr_renderer_rotate(renderer, turning_value);
        rr_renderer_translate(renderer, -80, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 145, 0);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_fern:
        rr_renderer_scale(renderer, 0.3f);
    case rr_mob_id_tree:
    case rr_mob_id_meteor:
    case rr_mob_id_beehive:
        rr_renderer_scale(renderer, 0.4f);
        render_sprite(renderer, id, 0, flags);
        break;
    
    case rr_mob_id_pteranodon:
        rr_renderer_scale(renderer, 0.15f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        rr_renderer_translate(renderer, 0, 160);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, 0, -160);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_dakotaraptor:
    case rr_mob_id_pectinodon:
    case rr_mob_id_ornithomimus:
        rr_renderer_scale(renderer, 0.16f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 0, -65);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 0, 65);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -120, 0);
        rr_renderer_rotate(renderer, turning_value);
        rr_renderer_translate(renderer, -75, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer,
                              id == rr_mob_id_ornithomimus ? 175 : 125, 0);

        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_ankylosaurus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -155, 0);
        rr_renderer_rotate(renderer, turning_value);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 145, 0);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_quetzalcoatlus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        rr_renderer_translate(renderer, -75, 125);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, -75, -125);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 1, flags);

        rr_renderer_translate(renderer, 165, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_ant:
        rr_renderer_scale(renderer, 0.35f);
        rr_renderer_translate(renderer, -35, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_translate(renderer, 70, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_hornet:
    case rr_mob_id_honeybee:
        rr_renderer_scale(renderer, 0.2f);
        /*
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 6);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 6);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 6 + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 6 + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        */

        rr_renderer_translate(renderer, -90, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.2f + 2 * M_PI / 3);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.2f - 2 * M_PI / 3);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_translate(renderer, 80, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_dragonfly:
        rr_renderer_scale(renderer, 0.2);
        rr_renderer_translate(renderer, -90, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.2f);
        rr_renderer_translate(renderer, 0, -100);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_scale2(renderer, 1, -1);
        rr_renderer_rotate(renderer, animation_tick * -0.2f);
        rr_renderer_translate(renderer, 0, -100);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_spider:
        rr_renderer_scale(renderer, 0.2);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f + M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f + 5 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f + 7 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f + 3 * M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f - M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f - 5 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f - 7 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f - 3 * M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        // rr_renderer_translate(renderer, -120, 0);
        // render_sprite(renderer, id, 1, flags);
        rr_renderer_translate(renderer, 10, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_house_centipede:
        if (!(flags & 4))
        {
            rr_renderer_translate(renderer, 58.7, 0);
            render_sprite(renderer, id, 0, flags);
        }
        else
        {
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 2);
            rr_renderer_translate(renderer, 55, 0);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 2);
            rr_renderer_translate(renderer, 55, 0);
            rr_renderer_scale2(renderer, 1, -1);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            render_sprite(renderer, id, 1, flags);
        }
        break;
    case rr_mob_id_lanternfly:
            rr_renderer_scale(renderer, 0.2);

            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 900.1f - M_PI / 6);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_scale2(renderer, -1, 1);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * -900.1f);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_scale2(renderer, -1, 1);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 900.1f + M_PI / 6);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_scale2(renderer, -1, 1);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);

            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 900.1f - M_PI / 6 + M_PI);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * -900.1f + M_PI);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 900.1f + M_PI / 6 + M_PI);
            rr_renderer_translate(renderer, 0, 75);
            rr_renderer_rotate(renderer, M_PI / 20);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_translate(renderer, -40, 0);
            //render_sprite(renderer, id, 2, flags);
            //rr_renderer_translate(renderer, 90, 0);
            render_sprite(renderer, id, 1, flags);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 900.2f);
            rr_renderer_translate(renderer, 0, 20);
            render_sprite(renderer, id, 3, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_scale2(renderer, 1, -1);
            rr_renderer_rotate(renderer, animation_tick * -900.2f);
            rr_renderer_translate(renderer, 0, 20);
            render_sprite(renderer, id, 3, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_rotate(renderer, M_PI / 2);
            rr_renderer_translate(renderer, 0, -100);
            render_sprite(renderer, id, 0, flags);
            break;
    case rr_mob_id_square:
    case rr_mob_id_sandstorm:
        rr_renderer_scale(renderer, 0.2f);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * 1.00f);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * -1.00f);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * 1.00f);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_kelp:
        rr_renderer_scale(renderer, 0.3f);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_king_mackarel:
        rr_renderer_scale(renderer, 0.2f);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        rr_renderer_translate(renderer, 0, 60);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, 0, -60);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 180, 0);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -180, 0);
        rr_renderer_rotate(renderer, turning_value);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_seagull:
        rr_renderer_scale(renderer, 0.15f);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.15f);
        rr_renderer_translate(renderer, 0, 140);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.15f);
        rr_renderer_translate(renderer, 0, -140);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_sea_snail:
        rr_renderer_scale(renderer, 0.2f);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_rotate(renderer, turning_value);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_whirlpool:
        rr_renderer_scale(renderer, 0.2f);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * 0.6f);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * -0.8f);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, raw_animation_tick * 1.0f);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    }

    rr_renderer_context_state_free(renderer, &original_state);
}

static void friendly_mask(struct rr_renderer *renderer)
{
    rr_renderer_add_color_filter(renderer, 0xffffff45, 0.3);
}

void rr_renderer_mob_cache_init()
{
    // hell creek
    rr_renderer_spritesheet_init(&mob_sprites[0], NULL, 336, 192, rr_triceratops_head_draw, 336, 192, rr_triceratops_body_draw, 240, 240, rr_triceratops_leg1_draw, 240, 240, rr_triceratops_leg2_draw, 336, 192, rr_triceratops_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[1], NULL, 240, 144, rr_t_rex_head_draw, 336, 192, rr_t_rex_body_draw, 240, 240, rr_t_rex_leg1_draw, 240, 240, rr_t_rex_leg2_draw, 336, 192, rr_t_rex_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[2], NULL, 672, 672, rr_fern_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[3], NULL, 384, 384, rr_tree_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[4], NULL, 336, 192, rr_pteranodon_body_draw, 288, 432, rr_pteranodon_wing1_draw, 288, 432, rr_pteranodon_wing2_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[5], NULL, 240, 144, rr_dakotaraptor_head_draw, 336, 192, rr_dakotaraptor_body_draw, 240, 144, rr_dakotaraptor_wing1_draw, 240, 144, rr_dakotaraptor_wing2_draw, 336, 192, rr_dakotaraptor_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[6], NULL, 240, 144, rr_pachycephalosaurus_head_draw, 336, 192, rr_pachycephalosaurus_body_draw, 240, 240, rr_pachycephalosaurus_leg1_draw, 240, 240, rr_pachycephalosaurus_leg2_draw, 336, 192, rr_pachycephalosaurus_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[7], NULL, 240, 144, rr_ornithomimus_head_draw, 336, 192, rr_ornithomimus_body_draw, 240, 144, rr_ornithomimus_wing1_draw, 240, 144, rr_ornithomimus_wing2_draw, 336, 192, rr_ornithomimus_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[8], NULL, 144, 144, rr_ankylosaurus_head_draw, 336, 192, rr_ankylosaurus_body_draw, 336, 192, rr_ankylosaurus_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[9], NULL, 240, 144, rr_meteor_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[10], NULL, 336, 192, rr_quetzalcoatlus_head_draw, 336, 192, rr_quetzalcoatlus_body_draw, 336, 192, rr_quetzalcoatlus_wing1_draw, 336, 192, rr_quetzalcoatlus_wing2_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[11], NULL, 240, 144, rr_edmontosaurus_head_draw, 339, 192, rr_edmontosaurus_body_draw, 240, 240, rr_edmontosaurus_leg1_draw, 240, 240, rr_edmontosaurus_leg2_draw, 336, 192, rr_edmontosaurus_tail_draw, 0);
    // garden
    rr_renderer_spritesheet_init(&mob_sprites[12], NULL, 192, 192, rr_ant_head_draw, 192, 192, rr_ant_thorax_draw, 192, 192, rr_ant_abdomen_draw, 192, 192, rr_ant_leg_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[13], NULL, 192, 192, rr_hornet_head_draw, 192, 192, rr_hornet_thorax_draw, 192, 192, rr_hornet_abdomen_draw, 192, 192, rr_hornet_leg_draw, 192, 192, rr_hornet_wing_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[14], NULL, 192, 192, rr_dragonfly_head_draw, 192, 192, rr_dragonfly_thorax_draw, 192, 192, rr_dragonfly_abdomen_draw, 192, 192, rr_dragonfly_wing_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[15], NULL, 192, 192, rr_honeybee_head_draw, 192, 192, rr_honeybee_thorax_draw, 192, 192, rr_honeybee_abdomen_draw, 192, 192, rr_honeybee_leg_draw, 192, 192, rr_honeybee_wing_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[16], NULL, 384, 384, rr_beehive_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[17], NULL, 240, 240, rr_spider_head_draw, 240, 240, rr_spider_abdomen_draw, 240, 240, rr_spider_leg_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[18], NULL, 240, 240, rr_house_centipede_head_draw, 240, 240, rr_house_centipede_body_draw, 240, 240, rr_house_centipede_leg_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[19], NULL, 384, 384, rr_lanternfly_abdomen_draw, 384, 384, rr_lanternfly_head_draw, 384, 384, rr_lanternfly_leg_draw, 384, 384, rr_lanternfly_wing1_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[20], NULL, 240, 144, rr_pectinodon_head_draw, 336, 192, rr_pectinodon_body_draw, 240, 144, rr_pectinodon_wing1_draw, 240, 144, rr_pectinodon_wing2_draw, 336, 192, rr_pectinodon_tail_draw, 0);
    // desert
    rr_renderer_spritesheet_init(&mob_sprites[21], NULL, 240, 240, rr_square_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[22], NULL, 400, 400, rr_sandstorm_outer_draw, 280, 280, rr_sandstorm_middle_draw, 160, 160, rr_sandstorm_inner_draw, 0);
    // ocean
    rr_renderer_spritesheet_init(&mob_sprites[23], NULL, 400, 400, rr_kelp_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[24], NULL, 336, 192, rr_king_mackarel_body_draw, 240, 240, rr_king_mackarel_fin1_draw, 240, 240, rr_king_mackarel_fin2_draw, 336, 192, rr_king_mackarel_head_draw, 336, 192, rr_king_mackarel_tail_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[25], NULL, 336, 192, rr_seagull_body_draw, 240, 300, rr_seagull_wing1_draw, 240, 300, rr_seagull_wing2_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[26], NULL, 240, 240, rr_sea_snail_body_draw, 200 , 200, rr_sea_snail_head_draw, 0);
    rr_renderer_spritesheet_init(&mob_sprites[27], NULL, 400, 400, rr_whirlpool_outer_draw, 280, 280, rr_whirlpool_middle_draw, 160, 160, rr_whirlpool_inner_draw, 0);
    // friendly mask
    rr_renderer_spritesheet_init(&friendly_mob_sprites[0],  friendly_mask, 336, 192, rr_triceratops_head_draw, 336, 192, rr_triceratops_body_draw, 240, 240, rr_triceratops_leg1_draw, 240, 240, rr_triceratops_leg2_draw, 336, 192, rr_triceratops_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[1],  friendly_mask, 240, 144, rr_t_rex_head_draw, 336, 192, rr_t_rex_body_draw, 240, 240, rr_t_rex_leg1_draw, 240, 240, rr_t_rex_leg2_draw, 336, 192, rr_t_rex_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[2],  friendly_mask, 672, 672, rr_fern_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[3],  friendly_mask, 384, 384, rr_tree_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[4],  friendly_mask, 336, 192, rr_pteranodon_body_draw, 288, 432, rr_pteranodon_wing1_draw, 288, 432, rr_pteranodon_wing2_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[5],  friendly_mask, 240, 144, rr_dakotaraptor_head_draw, 336, 192, rr_dakotaraptor_body_draw, 240, 144, rr_dakotaraptor_wing1_draw, 240, 144, rr_dakotaraptor_wing2_draw, 336, 192, rr_dakotaraptor_tail_draw, 0); 
    rr_renderer_spritesheet_init(&friendly_mob_sprites[6],  friendly_mask, 240, 144, rr_pachycephalosaurus_head_draw, 336, 192, rr_pachycephalosaurus_body_draw, 240, 240, rr_pachycephalosaurus_leg1_draw, 240, 240, rr_pachycephalosaurus_leg2_draw, 336, 192, rr_pachycephalosaurus_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[7],  friendly_mask, 240, 144, rr_ornithomimus_head_draw, 336, 192, rr_ornithomimus_body_draw, 240, 144, rr_ornithomimus_wing1_draw, 240, 144, rr_ornithomimus_wing2_draw, 336, 192, rr_ornithomimus_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[8],  friendly_mask, 144, 144, rr_ankylosaurus_head_draw, 336, 192, rr_ankylosaurus_body_draw, 336, 192, rr_ankylosaurus_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[9],  friendly_mask, 240, 144, rr_meteor_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[10], friendly_mask, 336, 192, rr_quetzalcoatlus_head_draw, 336, 192, rr_quetzalcoatlus_body_draw, 336, 192, rr_quetzalcoatlus_wing1_draw, 336, 192, rr_quetzalcoatlus_wing2_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[11], friendly_mask, 240, 144, rr_edmontosaurus_head_draw, 339, 192, rr_edmontosaurus_body_draw, 240, 240, rr_edmontosaurus_leg1_draw, 240, 240, rr_edmontosaurus_leg2_draw, 336, 192, rr_edmontosaurus_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[12], friendly_mask, 192, 192, rr_ant_head_draw, 192, 192, rr_ant_thorax_draw, 192, 192, rr_ant_abdomen_draw, 192, 192, rr_ant_leg_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[13], friendly_mask, 192, 192, rr_hornet_head_draw, 192, 192, rr_hornet_thorax_draw, 192, 192, rr_hornet_abdomen_draw, 192, 192, rr_hornet_leg_draw, 192, 192, rr_hornet_wing_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[14], friendly_mask, 192, 192, rr_dragonfly_head_draw, 192, 192, rr_dragonfly_thorax_draw, 192, 192, rr_dragonfly_abdomen_draw, 192, 192, rr_dragonfly_wing_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[15], friendly_mask, 192, 192, rr_honeybee_head_draw, 192, 192, rr_honeybee_thorax_draw, 192, 192, rr_honeybee_abdomen_draw, 192, 192, rr_honeybee_leg_draw, 192, 192, rr_honeybee_wing_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[16], friendly_mask, 384, 384, rr_beehive_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[17], friendly_mask, 240, 240, rr_spider_head_draw, 240, 240, rr_spider_abdomen_draw, 240, 240, rr_spider_leg_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[18], friendly_mask, 240, 240, rr_house_centipede_head_draw, 240, 240, rr_house_centipede_body_draw, 240, 240, rr_house_centipede_leg_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[19], friendly_mask, 384, 384, rr_lanternfly_abdomen_draw, 384, 384, rr_lanternfly_head_draw, 384, 384, rr_lanternfly_leg_draw, 384, 384, rr_lanternfly_wing1_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[20], friendly_mask, 240, 144, rr_pectinodon_head_draw, 336, 192, rr_pectinodon_body_draw, 240, 144, rr_pectinodon_wing1_draw, 240, 144, rr_pectinodon_wing2_draw, 336, 192, rr_pectinodon_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[21], friendly_mask, 240, 240, rr_square_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[22], friendly_mask, 400, 400, rr_sandstorm_outer_draw, 280, 280, rr_sandstorm_middle_draw, 160, 160, rr_sandstorm_inner_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[23], friendly_mask, 400, 400, rr_kelp_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[24], friendly_mask, 336, 192, rr_king_mackarel_body_draw, 240, 240, rr_king_mackarel_fin1_draw, 240, 240, rr_king_mackarel_fin2_draw, 336, 192, rr_king_mackarel_head_draw, 336, 192, rr_king_mackarel_tail_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[25], friendly_mask, 336, 192, rr_seagull_body_draw, 240, 300, rr_seagull_wing1_draw, 240, 300, rr_seagull_wing2_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[26], friendly_mask, 240, 240, rr_sea_snail_body_draw, 200 , 200, rr_sea_snail_head_draw, 0);
    rr_renderer_spritesheet_init(&friendly_mob_sprites[27], friendly_mask, 400, 400, rr_whirlpool_outer_draw, 280, 280, rr_whirlpool_middle_draw, 160, 160, rr_whirlpool_inner_draw, 0);
}