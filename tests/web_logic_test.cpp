// اختبار منطق نموذج المتصفح بالترجمة الأصلية (بدون WebAssembly).
#include <cassert>
#include <cstdio>
extern "C" {
void game_init();
int entity_count();
float entity_x(int);
float entity_y(int);
int entity_selected(int);
int select_at(float, float, float, float);
int select_box(float, float, float, float, float, float);
int order_move(float, float, float, float);
void world_update(float);
float tile_screen_x(float, float, float, float);
float tile_screen_y(float, float, float, float);
void camera_focus_tile(float, float);
}

static int selected_count() {
    int n = 0;
    for (int i = 0; i < entity_count(); ++i) n += entity_selected(i);
    return n;
}

int main() {
    const float W = 1280.0f, H = 720.0f;
    game_init();
    camera_focus_tile(32.0f, 32.0f);
    assert(entity_count() == 8);

    // 1) النقر على وحدة واحدة يحددها وحدها
    const float ix = tile_screen_x(entity_x(3), entity_y(3), W, H);
    const float iy = tile_screen_y(entity_x(3), entity_y(3), W, H) - 8.0f;
    assert(select_at(ix, iy, W, H) == 3);
    assert(selected_count() == 1);

    // 2) النقر في الفراغ يلغي التحديد
    assert(select_at(5.0f, 5.0f, W, H) == -1);
    assert(selected_count() == 0);

    // 3) السحب يحدد وحدات الفريق الأول فقط داخل المستطيل
    const float ax = tile_screen_x(entity_x(0), entity_y(0), W, H);
    const float ay = tile_screen_y(entity_x(0), entity_y(0), W, H);
    const int boxed = select_box(ax - 400.0f, ay - 400.0f, ax + 400.0f, ay + 100.0f, W, H);
    assert(boxed >= 1);
    for (int i = 0; i < entity_count(); ++i) {
        if (entity_selected(i)) assert(i < 6);   // وحدات الفريق الأول فقط (الفهارس 0..5)
    }

    // 4) أمر الحركة يحرك الوحدات المحددة المتحركة فقط، والمباني لا تتحرك
    const float beforeInfX = entity_x(3), beforeInfY = entity_y(3);
    const float beforeBarX = entity_x(0), beforeBarY = entity_y(0);
    select_box(ix - 3.0f, iy + 1.0f, ix + 3.0f, iy + 7.0f, W, H);   // مستطيل ضيق يحدد المشاة رقم 3 فقط
    assert(entity_selected(3) == 1);
    const int ordered = order_move(ix + 200.0f, iy + 60.0f, W, H);
    assert(ordered == 1);
    for (int k = 0; k < 120; ++k) world_update(1.0f / 60.0f);            // ثانيتان
    const float moved = (entity_x(3) - beforeInfX) * (entity_x(3) - beforeInfX)
                      + (entity_y(3) - beforeInfY) * (entity_y(3) - beforeInfY);
    assert(moved > 0.01f);
    assert(entity_x(0) == beforeBarX && entity_y(0) == beforeBarY);     // المبنى ثابت

    std::printf("web logic tests: all passed (boxed=%d, ordered=%d)\n", boxed, ordered);
    return 0;
}
