# برومتات توليد المباني — صراع التكتلات (ملف داخلي، غير مرفوع)

الاستخدام: انسخ البرومت الخاص بالمبنى إلى Gemini، وأرفق **صورة المقر المعتمدة** كمرجع للأسلوب والألوان. بعد التوليد أرسل الصورة لتُعالج حسب `ART_SPEC.md`.

## البرومت الأساسي المشترك (يُضاف لكل مبنى)

```
Isometric game sprite, seen from a steeper isometric camera angle (about 35 degrees elevation). The base is a clean rectangular footprint whose edges run at roughly 30 degrees on screen (a slope of about 0.57), with no perspective distortion, so the building is parallel to an isometric tile grid.

Style: match the reference image exactly (same grey concrete, dark gray metal railings, same soft flat lighting, same level of detail).

Team colour: thick magenta (#FF00FF) bands and panels exactly where indicated below. Do not use any other saturated colour.

Red warning lights: small, unlit (switched off, no glow), placed only where indicated.

Do NOT add people, vehicles (unless indicated), text, insignia, sandbags, bollards, wall lamps, steps, or any extra objects outside the compound.

Lighting: sun from the top-left, shadows falling toward the bottom-right.
Background: plain pure white, no ground shadow outside the footprint.
```

---

## 1. المقر الرئيسي (مساحة 3×3)

**الشكل:** مجمّع من طابقين، السطح العلوي مهبط دائري أبيض ومغطى بالماجنتا مع دوائر صفراء، وطائرة هليكوبتر متوقفة فوقه، وأحزمة ماجنتا على حافة السطح، ولوحتان ماجنتا على الواجهة.

```
Add to the base prompt:
A two-level military headquarters compound. The upper level has a flat roof with a large circular helipad (magenta centre, yellow markings, white outer ring) with one small military helicopter parked centred on it, rotor at rest. Thick magenta bands along the roof edge and along the first-floor edge. Two equal magenta panels on the upper wall. Dark gray railings around the roof. Protruding pillars with small unlit red lights. Windows, a roll-up garage door, and a side door. No other vehicles.
```

## 2. محطة تكرير النفط (مساحة 3×2)

**الشكل:** ثلاثة خزانات أسطوانية على السطح، وبرج تقطير عالٍ بأنابيب ودرج حلزوني، ومبنى معالجة منخفض في المقدمة، وحزام ماجنتا على الحافة ولوحتان على الجدار.

```
Add to the base prompt:
An oil refinery station with three cylindrical storage tanks on the roof, a tall distillation tower with pipes and a spiral service stair, and a low processing block in front. Thick magenta band along the top edge of the main block, two equal magenta panels on one wall. Small unlit red warning lights on the tower top and two pillars. A loading gate on the front. The footprint is wider than it is deep.
```

## 3. محطة الكهرباء (مساحة 2×2)

**الشكل:** مبنى مكعب بسطح مسطح، برج تبريد خرساني كبير على أحد الجوانب، مدخنة عمودية، ومحولات كهربائية داخل سياج معدني على الجانب الآخر.

```
Add to the base prompt:
A compact power station. A single cube-shaped block with a flat roof, a large concrete cooling tower on one side, a vertical exhaust stack on the roof, and a fenced yard with electrical transformers and a steel lattice gantry on the other side. Thick magenta band along the roof edge and two equal magenta panels on one wall. Small unlit red lights on the stack top and two pillars. One roll-up garage door on the front.
```

## 4. مصنع المركبات (مساحة 3×3)

**الشكل:** قاعة طويلة بسقف منشاري (ثلاثة أسطح مائلة بزجاج)، ثلاثة أبواب لفائفية كبيرة في الواجهة، وحزام ماجنتا على الحافة ولوحتان على الجدار الجانبي.

```
Add to the base prompt:
A vehicle factory hall, long and low, with a sawtooth roofline made of three parallel pitched roof sections with glass panels. Three large roll-up garage doors on the front wall. Thick magenta band along the roof edge and two equal magenta panels on the side wall. Small unlit red lights on the roof corners and two pillars. No vehicles inside the hall, no visible interior.
```

## 5. مركز التقنية (مساحة 2×2)

**الشكل:** كتلة حديثة بطابقين، الطابق السفلي بواجهة زجاجية كاملة، طبق استقبال ضخم وساري هوائي على السطح.

```
Add to the base prompt:
A modern compact technology centre with two stacked blocks. The lower block has a full glass-and-steel front facade with a glass entrance door. The roof has a large satellite dish and a tall antenna mast. Thick magenta band along the roof edge (full perimeter, same thickness on all sides, including the back edge) and one magenta panel on the front wall. Small unlit red lights on the mast top and two roof corners.
```

## 6. الثكنة (مساحة 2×2)

**الشكل:** مبنى أفقي منخفض على طابقين، سقف مقوس (نصف أسطواني) على أحد الأطراف، برج مراقبة صغير على السطح، وعلم بلون الفريق على عمود.

```
Add to the base prompt:
An infantry barracks: a long, low, two-level block. One end has an arched half-cylinder roof. A small watchtower with glass windows sits on the flat roof. A flagpole with a flag on one corner. Thick magenta band along the roof edge and one magenta panel on the front wall. The flag is magenta (it will be recoloured to team colour). Small unlit red lights on the roof corners. Two steel entrance doors on the front.
```

---

## ملاحظات قبل التوليد
- إن ظهرت الحافة الخلفية للسطح رقيقة، أكّد في البرومت أن تكون الحزمة الماجنتا بنفس السماكة من كل الجهات.
- إن ظهرت أي عناصر ممنوعة، أعد التوليد مع إضافة: `Remove completely: <العنصر>`.
- إذا تغيرت زاوية المنظور، ارفع تأكيد الميل بعبارة: `roof and base edges at 30 degrees on screen`.
