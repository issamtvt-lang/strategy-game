#pragma once
// منطق الخريطة والكاميرا (بدون أي اعتماد على مكتبة الرسم)

#include <cmath>
#include <vector>

namespace game {

constexpr int kMapSize = 64;          // خريطة 64×64 في المرحلة الأولى
constexpr float kTileWidth = 64.0f;   // عرض البلاطة قبل الزوم (بكسل)
constexpr float kTileHeight = 49.0f;  // ارتفاع البلاطة: منظور مائل بزاوية ~50° (نسبة ~1.3:1)

enum class Terrain : unsigned char {
    Land,
    Water,   // عائق للوحدات البرية
    Forest,  // جزء بيئي، يُدمَّر ويبقى منه جذع
};

struct Map {
    int width = kMapSize;
    int height = kMapSize;
    std::vector<Terrain> tiles;

    Map() : tiles(kMapSize * kMapSize, Terrain::Land) {}

    bool inside(int x, int y) const {
        return x >= 0 && y >= 0 && x < width && y < height;
    }
    Terrain at(int x, int y) const { return tiles[y * width + x]; }
    void set(int x, int y, Terrain t) { tiles[y * width + x] = t; }
};

struct Camera {
    float panX = 0.0f;    // إزاحة الكاميرا بالبكسل (قبل الزوم)
    float panY = 0.0f;
    float zoom = 1.0f;
    static constexpr float kMinZoom = 0.5f;
    static constexpr float kMaxZoom = 2.5f;

    void setZoom(float z) {
        if (z < kMinZoom) z = kMinZoom;
        if (z > kMaxZoom) z = kMaxZoom;
        zoom = z;
    }
};

// تحويل إحداثيات البلاطة (tx, ty) إلى إحداثيات الشاشة (بكسل)
// مع مراعاة الزوم والتحريك وإزاحة مركز الشاشة.
inline void tileToScreen(float tx, float ty, const Camera& cam,
                         float screenW, float screenH, float& sx, float& sy) {
    // الإسقاط المائل (isometric)
    float isoX = (tx - ty) * (kTileWidth * 0.5f);
    float isoY = (tx + ty) * (kTileHeight * 0.5f);
    sx = screenW * 0.5f + (isoX + cam.panX) * cam.zoom;
    sy = screenH * 0.5f + (isoY + cam.panY) * cam.zoom;
}

// العكس: من بكسل الشاشة إلى البلاطة (يُستخدم للنقر والتحديد)
inline void screenToTile(float sx, float sy, const Camera& cam,
                         float screenW, float screenH, float& tx, float& ty) {
    float isoX = (sx - screenW * 0.5f) / cam.zoom - cam.panX;
    float isoY = (sy - screenH * 0.5f) / cam.zoom - cam.panY;
    float a = isoX / (kTileWidth * 0.5f);   // = tx - ty
    float b = isoY / (kTileHeight * 0.5f);  // = tx + ty
    tx = (a + b) * 0.5f;
    ty = (b - a) * 0.5f;
}

}  // namespace game
