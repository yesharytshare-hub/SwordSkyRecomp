// The Shadows setting (issue #602): which texture is the shadow map, its scale, and the shader patch that keeps the
// taps one texel apart (runtime/nvn/maxwell/translate.c shadow_taps). No game files, no window. Build + run:
// builder/crates/repotests/tests/native_tests.rs.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../runtime/settings.h"
#include "../runtime/nvn/output_scale.h"
#include "../runtime/nvn/maxwell/shader.h"

Settings g_settings;
bool g_gpu_integrated;
void pace_hitch(const char *why) { (void)why; }
void pace_settings_changed(const char *what) { (void)what; }

// A fragment shader in the game's shape: the x taps' offsets from c4[0x240] and, when `compare`, a compare lookup on a
// 2D array. Without the lookup a read of c4[0x240] is some other constant.
static char *translate(int stage, bool glsl, bool compare) {
    static uint8_t blob[0x80 + 8 * 16];  // (the zero program header first)
    memset(blob, 0, sizeof blob);
    uint64_t *code = (uint64_t *)(blob + 0x80);
    code[1] = 0x49a108900907000dull;  // ffma r13, r0, -c4[0x240], r17
    code[2] = 0x49a00d1009170012ull;  // ffma r18, r0, c4[0x244], r26
    if (compare) code[3] = 0xc03e0120b1770c0dull, code[5] = 0xe30000000007000full;  // tex, depth compare, 2D array; exit
    else code[3] = 0xe30000000007000full;  // exit (code[4] is the next control word)
    ShaderKey key;
    memset(&key, 0, sizeof key);
    key.glsl = glsl;
    key.flip_y = true;
    ShaderInfo *s = maxwell_translate(blob, 0x80 + 8 * 6, stage, &key);
    if (!s->msl) { fprintf(stderr, "translate failed: %s\n", s->error); exit(1); }
    return strdup(s->msl);
}

static ShaderInfo *translate_ao(bool glsl, bool blur) {
    static uint8_t blob[0x80 + 8 * 20];
    memset(blob, 0, sizeof blob);
    uint64_t *code = (uint64_t *)(blob + 0x80);
    for (int i = 0; i < 20; i++) code[i] = i % 4 == 0 ? 0 : 0xe30000000007000full;
    if (blur) {
        static const uint64_t signature[][2] = {
            {0x8, 0xe003ff890ff7ff13ull}, {0x10, 0xe003ff894ff7ff15ull}, {0x18, 0xe003ff880ff7ff0cull},
            {0x28, 0xe003ff884ff7ff0dull}, {0x30, 0xe003ff8a0ff7ff08ull}, {0x38, 0xe003ff8a4ff7ff09ull},
            {0x48, 0xe003ff8b0ff7ff04ull}, {0x50, 0xe003ff8b4ff7ff05ull}, {0x58, 0xe003ff8c0ff7ff00ull},
            {0x68, 0xe003ff8c4ff7ff01ull}, {0x70, 0xd832008101571312ull},
        };
        for (size_t i = 0; i < sizeof signature / sizeof signature[0]; i++) code[signature[i][0] / 8] = signature[i][1];
    } else {
        static const uint64_t signature[][2] = {
            {0x8, 0x4c98079404c70005ull}, {0x18, 0x4c98079404d70009ull}, {0x30, 0x5080000000470505ull},
            {0x38, 0x5080000000470909ull}, {0x50, 0x5c68100000470500ull}, {0x58, 0x5c68100000870901ull},
        };
        for (size_t i = 0; i < sizeof signature / sizeof signature[0]; i++) code[signature[i][0] / 8] = signature[i][1];
    }
    *(uint32_t *)(blob + 0x78) = 0xF;
    ShaderKey key;
    memset(&key, 0, sizeof key);
    key.glsl = glsl;
    key.flip_y = true;
    ShaderInfo *s = maxwell_translate(blob, sizeof blob, STAGE_FRAGMENT, &key);
    if (!s->msl) { fprintf(stderr, "AO translate failed: %s\n", s->error); exit(1); }
    return s;
}

int main(void) {
    unsetenv("LARECOMP_AO_NO_GRID");
    // the game's shadow map and nothing near it
    assert(output_scale_is_shadow_map(1, 1, 2048, 2048, 0x35, true));
    assert(output_scale_is_shadow_map(1, 0, 2048, 2048, 0x35, true));
    assert(!output_scale_is_shadow_map(1, 1, 2048, 2048, 0x35, false));  // (a depth texture that's no render target)
    assert(!output_scale_is_shadow_map(1, 1, 2048, 2048, 0x36, true));
    assert(!output_scale_is_shadow_map(4, 1, 2048, 2048, 0x35, true));
    assert(!output_scale_is_shadow_map(1, 4, 2048, 2048, 0x35, true));
    assert(!output_scale_is_shadow_map(1, 1, 1920, 1080, 0x35, true));
    assert(!output_scale_is_shadow_map(1, 1, 1024, 1024, 0x35, true));

    // Default is the Switch's size, High twice it
    g_settings.shadow_quality = SHADOW_DEFAULT;
    assert(output_scale_shadow() == 1);
    g_settings.shadow_quality = SHADOW_HIGH;
    assert(output_scale_shadow() == 2);

    // the texel size follows the map's scale in both shader languages, for the slot the compare lookup uses
    char *m = translate(STAGE_FRAGMENT, false, true);
    assert(strstr(m, "uint stap0 = as_type<uint>(as_type<float>(cb4[36][0]) / rscale[1][0]);"));
    assert(strstr(m, "uint stap1 = as_type<uint>(as_type<float>(cb4[36][1]) / rscale[1][0]);"));
    assert(strstr(m, "as_type<float>(stap0)"));
    char *g = translate(STAGE_FRAGMENT, true, true);
    assert(strstr(g, "uint stap0 = floatBitsToUint(uintBitsToFloat(cb4[36][0]) / rscale[1][0]);"));
    assert(strstr(g, "uniform RScale { vec4 rscale[66]; };"));
    assert(!strstr(g, "uniform RScale { vec4 rscale[65]; };"));
    // no shadow array in the shader: the constant as it is
    m = translate(STAGE_FRAGMENT, false, false);
    assert(strstr(m, "uint stap0 = cb4[36][0];"));
    assert(!strstr(m, "rscale[1][0]"));
    // vertex shaders are not touched
    m = translate(STAGE_VERTEX, false, false);
    assert(!strstr(m, "stap0") && strstr(m, "cb4[36][0]"));

    ShaderInfo *a = translate_ao(true, false);
    assert(a->ao_pass && a->ao_taps && a->uses_rscale);
    assert(strstr(a->msl, "uniform RScale { vec4 rscale[66]; };"));
    assert(strstr(a->msl, "rscale[0][0]"));
    assert(strstr(a->msl, "rscale[65][2]"));
    assert(strstr(a->msl, "c0[0] = 1.0f"));
    maxwell_free(a);
    a = translate_ao(false, false);
    assert(a->ao_pass && a->ao_taps && a->uses_rscale);
    assert(strstr(a->msl, "rscale[65].z"));
    assert(strstr(a->msl, "o.c0[0] = 1.0f"));
    maxwell_free(a);
    a = translate_ao(true, true);
    assert(!a->ao_pass && a->ao_taps && a->uses_rscale);
    assert(strstr(a->msl, "rscale[65][1] > 1.0f"));
    maxwell_free(a);
    a = translate_ao(false, true);
    assert(!a->ao_pass && a->ao_taps && a->uses_rscale);
    assert(strstr(a->msl, "rscale[65][1] > 1.0f"));
    maxwell_free(a);
    puts("shadow map tests passed");
    return 0;
}
