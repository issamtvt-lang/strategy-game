// نموذج المتصفح: يعرض خريطة 64x64 بالمربعات، ويكشف الدوال للواجهة عبر WebAssembly.
#include "map.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {
game::Map g_map;
game::Camera g_camera;

// خريطة تجريبية: بحيرة في الوسط وغابة في الزاوية، لاختبار الألوان والتقاطع.
void build_demo_map() {
    for (int y = 20; y < 26; ++y)
        for (int x = 20; x < 28; ++x)
            g_map.set(x, y, game::Terrain::Water);
    for (int y = 4; y < 14; ++y)
        for (int x = 44; x < 60; ++x)
            g_map.set(x, y, game::Terrain::Forest);
}
}  // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE int map_size() { return game::kMapSize; }

// 0 = أرض، 1 = ماء، 2 = غابة
EMSCRIPTEN_KEEPALIVE int terrain_at(int x, int y) {
    return static_cast<int>(g_map.at(x, y));
}

EMSCRIPTEN_KEEPALIVE float tile_screen_x(float tx, float ty, float screenW, float screenH) {
    float sx = 0.0f, sy = 0.0f;
    game::tileToScreen(tx, ty, g_camera, screenW, screenH, sx, sy);
    return sx;
}

EMSCRIPTEN_KEEPALIVE float tile_screen_y(float tx, float ty, float screenW, float screenH) {
    float sx = 0.0f, sy = 0.0f;
    game::tileToScreen(tx, ty, g_camera, screenW, screenH, sx, sy);
    return sy;
}

EMSCRIPTEN_KEEPALIVE void camera_zoom_set(float z) { g_camera.setZoom(z); }
EMSCRIPTEN_KEEPALIVE float camera_zoom_get() { return g_camera.zoom; }
EMSCRIPTEN_KEEPALIVE void camera_pan(float dx, float dy) {
    g_camera.panX += dx;
    g_camera.panY += dy;
}

// يحصر الكاميرا بحيث تبقى الخريطة مرئية جزئيًا على الأقل، فلا تستمر الحركة بعد انتهائها.
EMSCRIPTEN_KEEPALIVE void camera_clamp(float screenW, float screenH) {
    const float n = static_cast<float>(game::kMapSize);
    const float halfW = screenW * 0.5f / g_camera.zoom;
    const float halfH = screenH * 0.5f / g_camera.zoom;
    // حدود الخريطة في الإحداثيات المعزولة (قبل الإزاحة والتكبير)
    const float minIsoX = -n * game::kTileWidth * 0.5f;
    const float maxIsoX = n * game::kTileWidth * 0.5f;
    const float minIsoY = 0.0f;
    const float maxIsoY = 2.0f * n * game::kTileHeight * 0.5f;
    if (g_camera.panX < -halfW - maxIsoX) g_camera.panX = -halfW - maxIsoX;
    if (g_camera.panX > halfW - minIsoX) g_camera.panX = halfW - minIsoX;
    if (g_camera.panY < -halfH - maxIsoY) g_camera.panY = -halfH - maxIsoY;
    if (g_camera.panY > halfH - minIsoY) g_camera.panY = halfH - minIsoY;
}

}  // extern "C"

int main() {
    build_demo_map();
    // الكاميرا تبدأ على مركز الخريطة بأبعد تكبير لرؤية أكبر جزء منها.
    const float centerTile = game::kMapSize / 2.0f;
    g_camera.setZoom(game::Camera::kMinZoom);
    g_camera.panX = -(centerTile - centerTile) * (game::kTileWidth * 0.5f);
    g_camera.panY = -(centerTile + centerTile) * (game::kTileHeight * 0.5f);
    return 0;
}
