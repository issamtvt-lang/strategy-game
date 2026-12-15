// نموذج المتصفح: خريطة 64x64 مع كيانات مبسطة (وحدات ومبانٍ) تُرسم بالمربعات.
#include <algorithm>
#include <vector>
#include "map.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {

enum class Kind : int { Infantry = 0, Vehicle = 1, Barracks = 2, Factory = 3, Defense = 4, Headquarters = 5 };

struct Entity {
    float x;            // موقع مركز الكيان بإحداثيات البلاطات
    float y;
    Kind kind;
    int team;           // 0 = الفريق الأول (يتحكم به اللاعب)، 1 = الفريق الثاني
    bool selected;
    float tx = 0.0f;    // الهدف الحالي للحركة
    float ty = 0.0f;
    bool moving = false;
};

struct Size {
    float w;            // عرض الشكل بالبكسل قبل التكبير
    float h;            // ارتفاعه بالبكسل قبل التكبير
};

Size size_of(Kind k) {
    switch (k) {
        case Kind::Infantry: return {8.0f, 16.0f};
        case Kind::Vehicle:  return {18.0f, 14.0f};
        case Kind::Barracks: return {40.0f, 28.0f};
        case Kind::Factory:  return {48.0f, 30.0f};
        case Kind::Defense:  return {28.0f, 22.0f};
        case Kind::Headquarters: return {40.0f, 32.0f};
    }
    return {10.0f, 10.0f};
}

// السرعة بالبلاطات في الثانية. المباني لا تتحرك.
float speed_of(Kind k) {
    switch (k) {
        case Kind::Infantry: return 2.0f;
        case Kind::Vehicle:  return 3.5f;
        default:             return 0.0f;
    }
}

game::Map g_map;
game::Camera g_camera;
std::vector<Entity> g_entities;

// خريطة تجريبية: بحيرة في الوسط وغابة في الزاوية.
void build_demo_map() {
    for (int y = 20; y < 26; ++y)
        for (int x = 20; x < 28; ++x)
            g_map.set(x, y, game::Terrain::Water);
    for (int y = 4; y < 14; ++y)
        for (int x = 44; x < 60; ++x)
            g_map.set(x, y, game::Terrain::Forest);
}

// كيانات تجريبية: قاعدة للفريق الأول في الأسفل اليسار، وقوات للفريق الثاني في الأسفل اليمين.
void build_demo_entities() {
    g_entities = {
        {10.0f, 40.0f, Kind::Barracks, 0, false},
        {14.0f, 40.0f, Kind::Factory, 0, false},
        {10.0f, 45.0f, Kind::Defense, 0, false},
        {12.0f, 43.0f, Kind::Infantry, 0, false},
        {13.0f, 43.0f, Kind::Infantry, 0, false},
        {15.0f, 44.0f, Kind::Vehicle, 0, false},
        {52.0f, 52.0f, Kind::Infantry, 1, false},
        {53.0f, 52.0f, Kind::Vehicle, 1, false},
    };
}

// يختار الكيان الأقرب تحت مؤشر الفأرة من فريق اللاعب فقط، ويلغي التحديد السابق.
int select_at_impl(float sx, float sy, float screenW, float screenH) {
    for (auto& e : g_entities) e.selected = false;
    int best = -1;
    float bestDist = 1e18f;
    for (int i = 0; i < static_cast<int>(g_entities.size()); ++i) {
        if (g_entities[i].team != 0) continue;
        float px = 0.0f, py = 0.0f;
        game::tileToScreen(g_entities[i].x, g_entities[i].y, g_camera, screenW, screenH, px, py);
        const Size s = size_of(g_entities[i].kind);
        const float cy = py - s.h * 0.5f * g_camera.zoom;   // مركز الشكل
        const float radius = std::max(s.w, s.h) * 0.5f * g_camera.zoom;
        const float dx = sx - px, dy = sy - cy;
        const float d = dx * dx + dy * dy;
        if (d <= radius * radius && d < bestDist) {
            bestDist = d;
            best = i;
        }
    }
    if (best >= 0) g_entities[best].selected = true;
    return best;
}

// يحدد كل وحدات اللاعب التي يقع مركزها داخل المستطيل (بإحداثيات الشاشة).
int select_box_impl(float x0, float y0, float x1, float y1, float screenW, float screenH) {
    const float left = std::min(x0, x1), right = std::max(x0, x1);
    const float top = std::min(y0, y1), bottom = std::max(y0, y1);
    int count = 0;
    for (auto& e : g_entities) {
        e.selected = false;
        if (e.team != 0) continue;
        float px = 0.0f, py = 0.0f;
        game::tileToScreen(e.x, e.y, g_camera, screenW, screenH, px, py);
        const Size s = size_of(e.kind);
        const float cy = py - s.h * 0.5f * g_camera.zoom;
        if (px >= left && px <= right && cy >= top && cy <= bottom) {
            e.selected = true;
            ++count;
        }
    }
    return count;
}

// يرسل الوحدات المحددة إلى نقطة الشاشة. المباني والوحدات غير المتحركة تُتجاهل.
int order_move_impl(float sx, float sy, float screenW, float screenH) {
    float tx = 0.0f, ty = 0.0f;
    game::screenToTile(sx, sy, g_camera, screenW, screenH, tx, ty);
    int ordered = 0;
    for (auto& e : g_entities) {
        if (!e.selected || speed_of(e.kind) <= 0.0f) continue;
        e.tx = tx;
        e.ty = ty;
        e.moving = true;
        ++ordered;
    }
    return ordered;
}

// يحرك الوحدات نحو أهدافها بخط مستقيم، بسرعتها المحددة.
void update_impl(float dt) {
    for (auto& e : g_entities) {
        if (!e.moving) continue;
        const float dx = e.tx - e.x, dy = e.ty - e.y;
        const float dist = std::sqrt(dx * dx + dy * dy);
        const float step = speed_of(e.kind) * dt;
        if (dist <= step) {
            e.x = e.tx;
            e.y = e.ty;
            e.moving = false;
        } else {
            e.x += dx / dist * step;
            e.y += dy / dist * step;
        }
    }
}

bool valid(int i) { return i >= 0 && i < static_cast<int>(g_entities.size()); }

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

// يضع البلاطة (tx, ty) في مركز الشاشة. الإزاحة قبل التكبير، لذلك لا تعتمد على الزوم.
EMSCRIPTEN_KEEPALIVE void camera_focus_tile(float tx, float ty) {
    g_camera.panX = -(tx - ty) * (game::kTileWidth * 0.5f);
    g_camera.panY = -(tx + ty) * (game::kTileHeight * 0.5f);
}

// يحصر الكاميرا بحيث تبقى الخريطة مرئية جزئيًا على الأقل.
EMSCRIPTEN_KEEPALIVE void camera_clamp(float screenW, float screenH) {
    const float n = static_cast<float>(game::kMapSize);
    const float halfW = screenW * 0.5f / g_camera.zoom;
    const float halfH = screenH * 0.5f / g_camera.zoom;
    const float minIsoX = -n * game::kTileWidth * 0.5f;
    const float maxIsoX = n * game::kTileWidth * 0.5f;
    const float minIsoY = 0.0f;
    const float maxIsoY = 2.0f * n * game::kTileHeight * 0.5f;
    if (g_camera.panX < -halfW - maxIsoX) g_camera.panX = -halfW - maxIsoX;
    if (g_camera.panX > halfW - minIsoX) g_camera.panX = halfW - minIsoX;
    if (g_camera.panY < -halfH - maxIsoY) g_camera.panY = -halfH - maxIsoY;
    if (g_camera.panY > halfH - minIsoY) g_camera.panY = halfH - minIsoY;
}

// إعداد اللعبة يتم صراحةً من الصفحة، ولا يعتمد على تشغيل main() تلقائيًا.
EMSCRIPTEN_KEEPALIVE void game_init() {
    build_demo_map();
    build_demo_entities();
    g_camera.setZoom(game::Camera::kMinZoom);
}

EMSCRIPTEN_KEEPALIVE int entity_count() { return static_cast<int>(g_entities.size()); }
EMSCRIPTEN_KEEPALIVE float entity_x(int i) { return valid(i) ? g_entities[i].x : 0.0f; }
EMSCRIPTEN_KEEPALIVE float entity_y(int i) { return valid(i) ? g_entities[i].y : 0.0f; }
EMSCRIPTEN_KEEPALIVE int entity_kind(int i) { return valid(i) ? static_cast<int>(g_entities[i].kind) : 0; }
EMSCRIPTEN_KEEPALIVE int entity_team(int i) { return valid(i) ? g_entities[i].team : 0; }
EMSCRIPTEN_KEEPALIVE int entity_selected(int i) { return (valid(i) && g_entities[i].selected) ? 1 : 0; }

EMSCRIPTEN_KEEPALIVE int select_at(float sx, float sy, float screenW, float screenH) {
    return select_at_impl(sx, sy, screenW, screenH);
}
EMSCRIPTEN_KEEPALIVE int select_box(float x0, float y0, float x1, float y1, float screenW, float screenH) {
    return select_box_impl(x0, y0, x1, y1, screenW, screenH);
}
EMSCRIPTEN_KEEPALIVE int order_move(float sx, float sy, float screenW, float screenH) {
    return order_move_impl(sx, sy, screenW, screenH);
}
EMSCRIPTEN_KEEPALIVE void world_update(float dt) { update_impl(dt); }

}  // extern "C"

int main() {
    return 0;
}
