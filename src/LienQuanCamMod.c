#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Darwin / libSystem declarations (zero external SDK headers required)
#define RTLD_LAZY    0x1
#define RTLD_DEFAULT ((void*)(intptr_t)-2)
#define DISPATCH_TIME_NOW 0ULL
#define NSEC_PER_SEC 1000000000ULL

extern void* dlopen(const char* path, int mode);
extern void* dlsym(void* handle, const char* symbol);
extern uint32_t _dyld_image_count(void);
extern const char* _dyld_get_image_name(uint32_t image_index);
extern const void* _dyld_get_image_header(uint32_t image_index);

// Mach safe memory reading (never crashes on bad pointers)
extern uint32_t mach_task_self_;
extern int vm_read_overwrite(uint32_t target_task, uint64_t address, uint64_t size, uint64_t data, uint64_t* outsize);

struct dispatch_queue_s;
typedef struct dispatch_queue_s* dispatch_queue_t;
typedef uint64_t dispatch_time_t;
extern struct dispatch_queue_s _dispatch_main_q;
#define dispatch_get_main_queue() (&_dispatch_main_q)
extern dispatch_time_t dispatch_time(dispatch_time_t when, int64_t delta);
extern void dispatch_after_f(dispatch_time_t when, dispatch_queue_t queue, void* context, void (*work)(void*));

static bool safe_read(uintptr_t addr, void* out, size_t sz) {
    if (addr < 0x100000000ULL || addr > 0x8000000000ULL) return false;
    uint64_t out_sz = 0;
    return vm_read_overwrite(mach_task_self_, (uint64_t)addr, (uint64_t)sz, (uint64_t)(uintptr_t)out, &out_sz) == 0 && out_sz == (uint64_t)sz;
}

static bool safe_read_ptr(uintptr_t addr, uintptr_t* out) {
    if ((addr & 0x7ULL) != 0) return false;
    return safe_read(addr, out, sizeof(uintptr_t));
}

static bool safe_read_u32(uintptr_t addr, uint32_t* out) {
    return safe_read(addr, out, sizeof(uint32_t));
}

static bool safe_read_i32(uintptr_t addr, int32_t* out) {
    return safe_read(addr, out, sizeof(int32_t));
}

static bool safe_read_u8(uintptr_t addr, uint8_t* out) {
    return safe_read(addr, out, sizeof(uint8_t));
}

static bool safe_read_f32(uintptr_t addr, float* out) {
    return safe_read(addr, out, sizeof(float));
}

static bool is_valid_ptr(uintptr_t p) {
    return p > 0x100000000ULL && p < 0x8000000000ULL && ((p & 0x7ULL) == 0);
}

static const char* my_strstr(const char* hay, const char* needle) {
    if (!hay || !needle || !*needle) return hay;
    for (; *hay; hay++) {
        const char* h = hay;
        const char* n = needle;
        while (*h && *n && *h == *n) { h++; n++; }
        if (!*n) return hay;
    }
    return NULL;
}

static void fmt_zoom_x(char* out, float v) {
    int hundredths = (int)(v * 100.0f + 0.5f);
    if (hundredths < 0) hundredths = 0;
    int whole = hundredths / 100;
    int frac  = hundredths % 100;
    out[0] = (char)('0' + (whole % 10));
    out[1] = '.';
    out[2] = (char)('0' + (frac / 10));
    out[3] = (char)('0' + (frac % 10));
    out[4] = 'x';
    out[5] = '\0';
}

// Minimal CoreGraphics / Objective-C runtime types for arm64 iOS
typedef double CGFloat;
typedef struct { CGFloat x; CGFloat y; } CGPoint;
typedef struct { CGFloat width; CGFloat height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;

typedef void* id;
typedef void* Class;
typedef void* SEL;
typedef void* IMP;

extern id objc_getClass(const char* name);
extern Class objc_allocateClassPair(Class superclass, const char* name, size_t extraBytes);
extern void objc_registerClassPair(Class cls);
extern bool class_addMethod(Class cls, SEL name, IMP imp, const char* types);
extern SEL sel_registerName(const char* str);
extern void objc_msgSend(void);

#define MSG_ID(obj, s)              ((id (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))
#define MSG_ID_1(obj, s, T1, a1)    ((id (*)(id, SEL, T1))objc_msgSend)((obj), sel_registerName(s), (a1))
#define MSG_ID_2(obj, s, T1, a1, T2, a2) ((id (*)(id, SEL, T1, T2))objc_msgSend)((obj), sel_registerName(s), (a1), (a2))
#define MSG_ID_4D(obj, s, a, b, c, d) ((id (*)(id, SEL, CGFloat, CGFloat, CGFloat, CGFloat))objc_msgSend)((obj), sel_registerName(s), (a), (b), (c), (d))
#define MSG_VOID(obj, s)            ((void (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))
#define MSG_VOID_1(obj, s, T1, a1)  ((void (*)(id, SEL, T1))objc_msgSend)((obj), sel_registerName(s), (a1))
#define MSG_VOID_2(obj, s, T1, a1, T2, a2) ((void (*)(id, SEL, T1, T2))objc_msgSend)((obj), sel_registerName(s), (a1), (a2))
#define MSG_VOID_3(obj, s, T1, a1, T2, a2, T3, a3) ((void (*)(id, SEL, T1, T2, T3))objc_msgSend)((obj), sel_registerName(s), (a1), (a2), (a3))
#define MSG_BOOL(obj, s)            ((bool (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))
#define MSG_BOOL_1(obj, s, T1, a1)  ((bool (*)(id, SEL, T1))objc_msgSend)((obj), sel_registerName(s), (a1))
#define MSG_FLT(obj, s)             ((float (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))
#define MSG_RECT(obj, s)            ((CGRect (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))
#define MSG_PT_1(obj, s, T1, a1)    ((CGPoint (*)(id, SEL, T1))objc_msgSend)((obj), sel_registerName(s), (a1))
#define MSG_INT(obj, s)             ((long (*)(id, SEL))objc_msgSend)((obj), sel_registerName(s))

static CGRect MakeRect(CGFloat x, CGFloat y, CGFloat w, CGFloat h) {
    CGRect r; r.origin.x = x; r.origin.y = y; r.size.width = w; r.size.height = h; return r;
}

static id NSSTR(const char* s) {
    return MSG_ID_1(objc_getClass("NSString"), "stringWithUTF8String:", const char*, s);
}

static id UIColorRGBA(CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    return MSG_ID_4D(objc_getClass("UIColor"), "colorWithRed:green:blue:alpha:", r, g, b, a);
}

// ============================================================================
// Game Offsets: com.garena.game.kgvn v1.64.1.1810130 (UnityFramework)
// ============================================================================
#define OFFSET_MOBA_CAMERA_TYPEINFO     0x0d0c2a60ULL
#define OFFSET_KLASS_STATIC_FIELDS      0xb8ULL
#define OFFSET_UNITY_OBJ_CACHED_PTR     0x10ULL
#define OFFSET_MOBA_CAM_ZOOM_RATE       0x98ULL
#define OFFSET_MOBA_CAM_DIRTY           0xdcULL

#define OFFSET_ACTOR_MGR_INIT_FLAG      0x0d593382ULL
#define RVA_ACTOR_MGR_GET_INSTANCE      0x06e5613cULL
#define OFFSET_ACTOR_MGR_HERO_ACTORS    0x20ULL
#define OFFSET_LIST_ITEMS               0x08ULL
#define OFFSET_LIST_COUNT               0x10ULL
#define OFFSET_ARRAY_OBJID              0x18ULL
#define OFFSET_ARRAY_ACTOR              0x20ULL
#define STRIDE_POOL_OBJ_HANDLE          16ULL

#define OFFSET_ACTOR_WRAPPER            0x30ULL
#define OFFSET_ACTOR_HUD                0x70ULL
#define OFFSET_ACTOR_VISIBLE            0x1ddULL
#define OFFSET_ACTOR_TYPE               0x228ULL

#define OFFSET_HUD_ACTOR                0x18ULL
#define OFFSET_HUD_MAP_POINTER_SMALL    0x458ULL
#define OFFSET_HUD_POINTER_VISIBLE      0x5d6ULL
#define RVA_HUD_SET_POINTER_VISIBLE     0x06666ea8ULL

static uintptr_t g_unityBase = 0;

// Mod state
static bool  g_modEnabled      = false;
static bool  g_justDisabled    = false;
static float g_camDistance     = 1.50f;
static float g_nativeZoomRate  = 1.00f;
static bool  g_minimapEnabled  = false;
static bool  g_inMatch         = false;
static uint32_t g_frameTick    = 0;

// UI refs
static id g_overlayWindow = NULL;
static id g_rootView      = NULL;
static id g_floatBtn      = NULL;
static id g_menuCard      = NULL;
static id g_statusBadge   = NULL;
static id g_enableSwitch  = NULL;
static id g_minimapSwitch = NULL;
static id g_slider        = NULL;
static id g_valueLabel    = NULL;
static id g_displayLink   = NULL;
static bool g_menuVisible = false;

static uintptr_t find_unity_framework_base(void) {
    if (g_unityBase != 0) return g_unityBase;
    uint32_t count = _dyld_image_count();
    for (uint32_t i = 0; i < count; i++) {
        const char* name = _dyld_get_image_name(i);
        if (name && my_strstr(name, "UnityFramework.framework/UnityFramework") != NULL) {
            g_unityBase = (uintptr_t)_dyld_get_image_header(i);
            return g_unityBase;
        }
    }
    return 0;
}

static uintptr_t get_active_moba_camera(void) {
    uintptr_t base = find_unity_framework_base();
    if (!base) return 0;

    uintptr_t klass = 0;
    if (!safe_read_ptr(base + OFFSET_MOBA_CAMERA_TYPEINFO, &klass) || !is_valid_ptr(klass)) return 0;

    uintptr_t static_fields = 0;
    if (!safe_read_ptr(klass + OFFSET_KLASS_STATIC_FIELDS, &static_fields) || !is_valid_ptr(static_fields)) return 0;

    uintptr_t moba_cam = 0;
    if (!safe_read_ptr(static_fields, &moba_cam) || !is_valid_ptr(moba_cam)) return 0;

    uintptr_t cached_ptr = 0;
    if (!safe_read_ptr(moba_cam + OFFSET_UNITY_OBJ_CACHED_PTR, &cached_ptr) || cached_ptr == 0) return 0;

    return moba_cam;
}

static void save_prefs(void) {
    id ud = MSG_ID(objc_getClass("NSUserDefaults"), "standardUserDefaults");
    MSG_VOID_2(ud, "setBool:forKey:", bool, g_modEnabled, id, NSSTR("lq_cam_enabled"));
    MSG_VOID_2(ud, "setFloat:forKey:", float, g_camDistance, id, NSSTR("lq_cam_distance"));
    MSG_VOID_2(ud, "setBool:forKey:", bool, g_minimapEnabled, id, NSSTR("lq_minimap_enabled"));
}

static void load_prefs(void) {
    id ud = MSG_ID(objc_getClass("NSUserDefaults"), "standardUserDefaults");
    id distObj = MSG_ID_1(ud, "objectForKey:", id, NSSTR("lq_cam_distance"));
    if (distObj) {
        float d = MSG_FLT(distObj, "floatValue");
        if (d >= 0.50f && d <= 3.00f) g_camDistance = d;
    }
    id enObj = MSG_ID_1(ud, "objectForKey:", id, NSSTR("lq_cam_enabled"));
    if (enObj) {
        g_modEnabled = MSG_BOOL(enObj, "boolValue");
    }
    id mmObj = MSG_ID_1(ud, "objectForKey:", id, NSSTR("lq_minimap_enabled"));
    if (mmObj) {
        g_minimapEnabled = MSG_BOOL(mmObj, "boolValue");
    }
}

static void sync_ui_values(void) {
    if (g_enableSwitch) {
        MSG_VOID_2(g_enableSwitch, "setOn:animated:", bool, g_modEnabled, bool, false);
    }
    if (g_minimapSwitch) {
        MSG_VOID_2(g_minimapSwitch, "setOn:animated:", bool, g_minimapEnabled, bool, false);
    }
    if (g_slider) {
        MSG_VOID_2(g_slider, "setValue:animated:", float, g_camDistance, bool, false);
    }
    if (g_valueLabel) {
        char buf[16];
        fmt_zoom_x(buf, g_camDistance);
        MSG_VOID_1(g_valueLabel, "setText:", id, NSSTR(buf));
    }
}

// Show hero pointers directly on the game's built-in minimap (HudComponent3D)
static void update_builtin_minimap_heroes(void) {
    if (!g_minimapEnabled) return;

    uintptr_t base = find_unity_framework_base();
    if (!base) return;

    uint8_t init_flag = 0;
    if (!safe_read_u8(base + OFFSET_ACTOR_MGR_INIT_FLAG, &init_flag) || (init_flag & 1) == 0) return;

    typedef uintptr_t (*GetActorMgrFn)(uintptr_t method);
    uintptr_t actorMgr = ((GetActorMgrFn)(base + RVA_ACTOR_MGR_GET_INSTANCE))(0);
    if (!is_valid_ptr(actorMgr)) return;

    uintptr_t heroList = 0;
    if (!safe_read_ptr(actorMgr + OFFSET_ACTOR_MGR_HERO_ACTORS, &heroList) || !is_valid_ptr(heroList)) return;

    int32_t count = 0;
    uintptr_t items = 0;
    if (!safe_read_i32(heroList + OFFSET_LIST_COUNT, &count) || count <= 0 || count > 16) return;
    if (!safe_read_ptr(heroList + OFFSET_LIST_ITEMS, &items) || !is_valid_ptr(items)) return;

    typedef void (*SetPointerVisibleFn)(uintptr_t hud, bool show, bool force, uintptr_t method);
    SetPointerVisibleFn setPtrVis = (SetPointerVisibleFn)(base + RVA_HUD_SET_POINTER_VISIBLE);

    for (int32_t i = 0; i < count; i++) {
        uint32_t objID = 0;
        uintptr_t actor = 0;
        if (!safe_read_u32(items + OFFSET_ARRAY_OBJID + (uintptr_t)i * STRIDE_POOL_OBJ_HANDLE, &objID) || objID == 0) continue;
        if (!safe_read_ptr(items + OFFSET_ARRAY_ACTOR + (uintptr_t)i * STRIDE_POOL_OBJ_HANDLE, &actor) || !is_valid_ptr(actor)) continue;

        uintptr_t cached = 0;
        if (!safe_read_ptr(actor + OFFSET_UNITY_OBJ_CACHED_PTR, &cached) || cached == 0) continue;

        int32_t objType = -1;
        if (!safe_read_i32(actor + OFFSET_ACTOR_TYPE, &objType) || objType != 0) continue;

        uintptr_t wrapper = 0;
        if (!safe_read_ptr(actor + OFFSET_ACTOR_WRAPPER, &wrapper) || !is_valid_ptr(wrapper)) continue;

        uintptr_t hud = 0;
        if (!safe_read_ptr(actor + OFFSET_ACTOR_HUD, &hud) || !is_valid_ptr(hud)) continue;

        uintptr_t hudCached = 0;
        uintptr_t hudActor = 0;
        if (!safe_read_ptr(hud + OFFSET_UNITY_OBJ_CACHED_PTR, &hudCached) || hudCached == 0) continue;
        if (!safe_read_ptr(hud + OFFSET_HUD_ACTOR, &hudActor) || hudActor != actor) continue;

        uint8_t bVis = 0;
        uint8_t pVis = 0;
        if (!safe_read_u8(actor + OFFSET_ACTOR_VISIBLE, &bVis)) continue;
        if (!safe_read_u8(hud + OFFSET_HUD_POINTER_VISIBLE, &pVis)) continue;

        if (bVis == 0) {
            *(uint8_t*)(actor + OFFSET_ACTOR_VISIBLE) = 1;
        }
        if (bVis == 0 || pVis == 0) {
            uintptr_t mapSmall = 0;
            if (safe_read_ptr(hud + OFFSET_HUD_MAP_POINTER_SMALL, &mapSmall) && is_valid_ptr(mapSmall)) {
                setPtrVis(hud, true, true, 0);
            }
        }
    }
}

// ============================================================================
// Per-frame Loop (CADisplayLink)
// ============================================================================
static void on_display_link(id self, SEL _cmd, id sender) {
    (void)self; (void)_cmd; (void)sender;

    uintptr_t moba_cam = get_active_moba_camera();
    bool now_in_match = (moba_cam != 0);

    if (now_in_match) {
        if (g_modEnabled) {
            *(float*)(moba_cam + OFFSET_MOBA_CAM_ZOOM_RATE) = g_camDistance;
            *(uint8_t*)(moba_cam + OFFSET_MOBA_CAM_DIRTY) = 1;
        } else {
            if (g_justDisabled) {
                *(float*)(moba_cam + OFFSET_MOBA_CAM_ZOOM_RATE) = g_nativeZoomRate;
                *(uint8_t*)(moba_cam + OFFSET_MOBA_CAM_DIRTY) = 1;
                g_justDisabled = false;
            } else {
                float cur = 1.0f;
                if (safe_read_f32(moba_cam + OFFSET_MOBA_CAM_ZOOM_RATE, &cur)) {
                    if (cur >= 0.50f && cur <= 2.50f) {
                        g_nativeZoomRate = cur;
                    }
                }
            }
        }

        // Update built-in minimap hero visibility every 6 frames (~10-20 Hz)
        g_frameTick++;
        if ((g_frameTick % 6) == 0) {
            update_builtin_minimap_heroes();
        }
    }

    if (now_in_match != g_inMatch && g_statusBadge) {
        g_inMatch = now_in_match;
        if (g_inMatch) {
            MSG_VOID_1(g_statusBadge, "setText:", id, NSSTR("Trong trận"));
            MSG_VOID_1(g_statusBadge, "setTextColor:", id, UIColorRGBA(0.25, 0.92, 0.55, 1.0));
        } else {
            MSG_VOID_1(g_statusBadge, "setText:", id, NSSTR("Chờ trận"));
            MSG_VOID_1(g_statusBadge, "setTextColor:", id, UIColorRGBA(0.65, 0.70, 0.78, 1.0));
        }
    }
}

// ============================================================================
// UI Actions & Gestures
// ============================================================================
static void on_toggle_menu(id self, SEL _cmd, id sender) {
    (void)self; (void)_cmd; (void)sender;
    g_menuVisible = !g_menuVisible;
    if (g_menuCard) {
        MSG_VOID_1(g_menuCard, "setHidden:", bool, !g_menuVisible);
    }
}

static void on_switch_changed(id self, SEL _cmd, id sender) {
    (void)self; (void)_cmd;
    bool on = MSG_BOOL(sender, "isOn");
    if (!on && g_modEnabled) {
        g_justDisabled = true;
    }
    g_modEnabled = on;
    save_prefs();
}

static void on_minimap_switch_changed(id self, SEL _cmd, id sender) {
    (void)self; (void)_cmd;
    g_minimapEnabled = MSG_BOOL(sender, "isOn");
    save_prefs();
}

static void on_slider_changed(id self, SEL _cmd, id sender) {
    (void)self; (void)_cmd;
    float val = MSG_FLT(sender, "value");
    val = (float)((int)(val * 20.0f + 0.5f)) / 20.0f;
    if (val < 0.50f) val = 0.50f;
    if (val > 3.00f) val = 3.00f;
    g_camDistance = val;
    if (!g_modEnabled) {
        g_modEnabled = true;
        if (g_enableSwitch) MSG_VOID_2(g_enableSwitch, "setOn:animated:", bool, true, bool, true);
    }
    if (g_valueLabel) {
        char buf[16];
        fmt_zoom_x(buf, g_camDistance);
        MSG_VOID_1(g_valueLabel, "setText:", id, NSSTR(buf));
    }
    save_prefs();
}

static void apply_preset(float val) {
    g_camDistance = val;
    g_modEnabled = true;
    sync_ui_values();
    save_prefs();
}

static void on_preset_close(id self, SEL _cmd, id sender) { (void)self; (void)_cmd; (void)sender; apply_preset(0.75f); }
static void on_preset_norm(id self, SEL _cmd, id sender)  { (void)self; (void)_cmd; (void)sender; apply_preset(1.00f); }
static void on_preset_far(id self, SEL _cmd, id sender)   { (void)self; (void)_cmd; (void)sender; apply_preset(1.60f); }
static void on_preset_ultra(id self, SEL _cmd, id sender) { (void)self; (void)_cmd; (void)sender; apply_preset(2.20f); }

static void on_pan_view(id self, SEL _cmd, id pan) {
    (void)self; (void)_cmd;
    id view = MSG_ID(pan, "view");
    if (!view || !g_rootView) return;
    CGPoint delta = MSG_PT_1(pan, "translationInView:", id, g_rootView);
    CGRect f = MSG_RECT(view, "frame");
    CGRect bounds = MSG_RECT(g_rootView, "bounds");

    CGFloat nx = f.origin.x + delta.x;
    CGFloat ny = f.origin.y + delta.y;
    if (nx < 4) nx = 4;
    if (ny < 4) ny = 4;
    if (nx + f.size.width > bounds.size.width - 4) nx = bounds.size.width - f.size.width - 4;
    if (ny + f.size.height > bounds.size.height - 4) ny = bounds.size.height - f.size.height - 4;

    f.origin.x = nx;
    f.origin.y = ny;
    MSG_VOID_1(view, "setFrame:", CGRect, f);

    CGPoint zero = {0.0, 0.0};
    MSG_VOID_2(pan, "setTranslation:inView:", CGPoint, zero, id, g_rootView);
}

static id hit_test_children(id container, CGPoint pt, id event) {
    id subviews = MSG_ID(container, "subviews");
    long count = MSG_INT(subviews, "count");
    for (long i = count - 1; i >= 0; i--) {
        id sub = ((id (*)(id, SEL, long))objc_msgSend)(subviews, sel_registerName("objectAtIndex:"), i);
        if (MSG_BOOL(sub, "isHidden") || !MSG_BOOL(sub, "isUserInteractionEnabled")) continue;
        CGPoint subPt = ((CGPoint (*)(id, SEL, CGPoint, id))objc_msgSend)(sub, sel_registerName("convertPoint:fromView:"), pt, container);
        id hit = ((id (*)(id, SEL, CGPoint, id))objc_msgSend)(sub, sel_registerName("hitTest:withEvent:"), subPt, event);
        if (hit) return hit;
    }
    return NULL;
}

static id passthrough_hit_test(id self, SEL _cmd, CGPoint pt, id event) {
    (void)_cmd;
    return hit_test_children(self, pt, event);
}

static id overlay_window_hit_test(id self, SEL _cmd, CGPoint pt, id event) {
    (void)_cmd;
    if (!g_rootView) return NULL;
    CGPoint rootPt = ((CGPoint (*)(id, SEL, CGPoint, id))objc_msgSend)(g_rootView, sel_registerName("convertPoint:fromView:"), pt, self);
    return hit_test_children(g_rootView, rootPt, event);
}

static id make_preset_btn(const char* title, CGRect frame, id target, const char* selName) {
    id btn = MSG_ID_1(MSG_ID(objc_getClass("UIButton"), "alloc"), "initWithFrame:", CGRect, frame);
    MSG_VOID_2(btn, "setTitle:forState:", id, NSSTR(title), unsigned long, 0);
    MSG_VOID_2(btn, "setTitleColor:forState:", id, UIColorRGBA(0.92, 0.95, 1.0, 1.0), unsigned long, 0);
    id lbl = MSG_ID(btn, "titleLabel");
    MSG_VOID_1(lbl, "setFont:", id, ((id (*)(id, SEL, CGFloat, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("systemFontOfSize:weight:"), 12.0, 0.2));
    MSG_VOID_1(btn, "setBackgroundColor:", id, UIColorRGBA(0.18, 0.22, 0.30, 0.95));
    id layer = MSG_ID(btn, "layer");
    MSG_VOID_1(layer, "setCornerRadius:", CGFloat, 7.0);
    MSG_VOID_3(btn, "addTarget:action:forControlEvents:", id, target, SEL, sel_registerName(selName), unsigned long, (1 << 6));
    return btn;
}

static id find_active_window_scene(void) {
    id app = MSG_ID(objc_getClass("UIApplication"), "sharedApplication");
    if (!app) return NULL;
    if (MSG_BOOL_1(app, "respondsToSelector:", SEL, sel_registerName("connectedScenes"))) {
        id scenes = MSG_ID(app, "connectedScenes");
        id arr = MSG_ID(scenes, "allObjects");
        long cnt = MSG_INT(arr, "count");
        Class uiWindowSceneCls = objc_getClass("UIWindowScene");
        for (long i = 0; i < cnt; i++) {
            id sc = ((id (*)(id, SEL, long))objc_msgSend)(arr, sel_registerName("objectAtIndex:"), i);
            if (uiWindowSceneCls && MSG_BOOL_1(sc, "isKindOfClass:", Class, uiWindowSceneCls)) {
                return sc;
            }
        }
    }
    return NULL;
}

static void setup_overlay_ui(void) {
    if (g_overlayWindow) return;

    dlopen("/System/Library/Frameworks/UIKit.framework/UIKit", RTLD_LAZY);
    dlopen("/System/Library/Frameworks/QuartzCore.framework/QuartzCore", RTLD_LAZY);

    id app = MSG_ID(objc_getClass("UIApplication"), "sharedApplication");
    if (!app) return;

    id screen = MSG_ID(objc_getClass("UIScreen"), "mainScreen");
    CGRect bounds = MSG_RECT(screen, "bounds");

    Class nsObj = objc_getClass("NSObject");
    Class handlerCls = objc_allocateClassPair(nsObj, "LQCamMenuHandler", 0);
    class_addMethod(handlerCls, sel_registerName("onDisplayLink:"), (IMP)on_display_link, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onToggleMenu:"), (IMP)on_toggle_menu, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onSwitchChanged:"), (IMP)on_switch_changed, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onMinimapSwitchChanged:"), (IMP)on_minimap_switch_changed, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onSliderChanged:"), (IMP)on_slider_changed, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onPresetClose:"), (IMP)on_preset_close, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onPresetNorm:"), (IMP)on_preset_norm, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onPresetFar:"), (IMP)on_preset_far, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onPresetUltra:"), (IMP)on_preset_ultra, "v@:@");
    class_addMethod(handlerCls, sel_registerName("onPanView:"), (IMP)on_pan_view, "v@:@");
    objc_registerClassPair(handlerCls);
    id handler = MSG_ID(MSG_ID(handlerCls, "alloc"), "init");

    Class uiViewCls = objc_getClass("UIView");
    Class passCls = objc_allocateClassPair(uiViewCls, "LQCamPassthroughView", 0);
    class_addMethod(passCls, sel_registerName("hitTest:withEvent:"), (IMP)passthrough_hit_test, "@@:{CGPoint=dd}@");
    objc_registerClassPair(passCls);

    Class uiWinCls = objc_getClass("UIWindow");
    Class ovWinCls = objc_allocateClassPair(uiWinCls, "LQCamOverlayWindow", 0);
    class_addMethod(ovWinCls, sel_registerName("hitTest:withEvent:"), (IMP)overlay_window_hit_test, "@@:{CGPoint=dd}@");
    objc_registerClassPair(ovWinCls);

    id scene = find_active_window_scene();
    if (scene) {
        g_overlayWindow = MSG_ID_1(MSG_ID(ovWinCls, "alloc"), "initWithWindowScene:", id, scene);
    } else {
        g_overlayWindow = MSG_ID_1(MSG_ID(ovWinCls, "alloc"), "initWithFrame:", CGRect, bounds);
    }
    MSG_VOID_1(g_overlayWindow, "setFrame:", CGRect, bounds);
    MSG_VOID_1(g_overlayWindow, "setWindowLevel:", CGFloat, 10000.0);
    MSG_VOID_1(g_overlayWindow, "setBackgroundColor:", id, MSG_ID(objc_getClass("UIColor"), "clearColor"));

    id vc = MSG_ID(MSG_ID(objc_getClass("UIViewController"), "alloc"), "init");
    g_rootView = MSG_ID_1(MSG_ID(passCls, "alloc"), "initWithFrame:", CGRect, bounds);
    MSG_VOID_1(g_rootView, "setAutoresizingMask:", unsigned long, 18);
    MSG_VOID_1(vc, "setView:", id, g_rootView);
    MSG_VOID_1(g_overlayWindow, "setRootViewController:", id, vc);
    MSG_VOID_1(g_overlayWindow, "setHidden:", bool, false);

    // Floating toggle button
    g_floatBtn = MSG_ID_1(MSG_ID(objc_getClass("UIButton"), "alloc"), "initWithFrame:", CGRect, MakeRect(18.0, 20.0, 44.0, 44.0));
    MSG_VOID_2(g_floatBtn, "setTitle:forState:", id, NSSTR("CAM"), unsigned long, 0);
    MSG_VOID_2(g_floatBtn, "setTitleColor:forState:", id, UIColorRGBA(0.30, 0.85, 1.0, 1.0), unsigned long, 0);
    MSG_VOID_1(MSG_ID(g_floatBtn, "titleLabel"), "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("boldSystemFontOfSize:"), 12.0));
    MSG_VOID_1(g_floatBtn, "setBackgroundColor:", id, UIColorRGBA(0.08, 0.10, 0.14, 0.88));
    id btnLayer = MSG_ID(g_floatBtn, "layer");
    MSG_VOID_1(btnLayer, "setCornerRadius:", CGFloat, 22.0);
    MSG_VOID_1(btnLayer, "setBorderWidth:", CGFloat, 1.5);
    MSG_VOID_1(btnLayer, "setBorderColor:", id, MSG_ID(UIColorRGBA(0.30, 0.85, 1.0, 0.75), "CGColor"));
    MSG_VOID_3(g_floatBtn, "addTarget:action:forControlEvents:", id, handler, SEL, sel_registerName("onToggleMenu:"), unsigned long, (1 << 6));
    id panBtn = MSG_ID_2(MSG_ID(objc_getClass("UIPanGestureRecognizer"), "alloc"), "initWithTarget:action:", id, handler, SEL, sel_registerName("onPanView:"));
    MSG_VOID_1(g_floatBtn, "addGestureRecognizer:", id, panBtn);
    MSG_VOID_1(g_rootView, "addSubview:", id, g_floatBtn);

    // Menu Card (268 x 232)
    CGFloat cardW = 268.0, cardH = 232.0;
    g_menuCard = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(76.0, 20.0, cardW, cardH));
    MSG_VOID_1(g_menuCard, "setBackgroundColor:", id, UIColorRGBA(0.07, 0.09, 0.13, 0.93));
    id cardLayer = MSG_ID(g_menuCard, "layer");
    MSG_VOID_1(cardLayer, "setCornerRadius:", CGFloat, 14.0);
    MSG_VOID_1(cardLayer, "setBorderWidth:", CGFloat, 1.0);
    MSG_VOID_1(cardLayer, "setBorderColor:", id, MSG_ID(UIColorRGBA(0.28, 0.36, 0.48, 0.65), "CGColor"));
    MSG_VOID_1(g_menuCard, "setHidden:", bool, true);
    id panCard = MSG_ID_2(MSG_ID(objc_getClass("UIPanGestureRecognizer"), "alloc"), "initWithTarget:action:", id, handler, SEL, sel_registerName("onPanView:"));
    MSG_VOID_1(g_menuCard, "addGestureRecognizer:", id, panCard);

    // Title
    id titleLbl = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 12.0, 130.0, 22.0));
    MSG_VOID_1(titleLbl, "setText:", id, NSSTR("Chỉnh Camera"));
    MSG_VOID_1(titleLbl, "setTextColor:", id, UIColorRGBA(0.95, 0.97, 1.0, 1.0));
    MSG_VOID_1(titleLbl, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("boldSystemFontOfSize:"), 15.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, titleLbl);

    // Status badge
    g_statusBadge = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(148.0, 12.0, 82.0, 22.0));
    MSG_VOID_1(g_statusBadge, "setText:", id, NSSTR("Chờ trận"));
    MSG_VOID_1(g_statusBadge, "setTextColor:", id, UIColorRGBA(0.65, 0.70, 0.78, 1.0));
    MSG_VOID_1(g_statusBadge, "setTextAlignment:", long, 2);
    MSG_VOID_1(g_statusBadge, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("systemFontOfSize:"), 12.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, g_statusBadge);

    // Close button
    id closeBtn = MSG_ID_1(MSG_ID(objc_getClass("UIButton"), "alloc"), "initWithFrame:", CGRect, MakeRect(236.0, 10.0, 24.0, 24.0));
    MSG_VOID_2(closeBtn, "setTitle:forState:", id, NSSTR("×"), unsigned long, 0);
    MSG_VOID_2(closeBtn, "setTitleColor:forState:", id, UIColorRGBA(0.75, 0.80, 0.88, 1.0), unsigned long, 0);
    MSG_VOID_1(MSG_ID(closeBtn, "titleLabel"), "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("boldSystemFontOfSize:"), 18.0));
    MSG_VOID_3(closeBtn, "addTarget:action:forControlEvents:", id, handler, SEL, sel_registerName("onToggleMenu:"), unsigned long, (1 << 6));
    MSG_VOID_1(g_menuCard, "addSubview:", id, closeBtn);

    // Camera Switch row
    id swLbl = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 46.0, 160.0, 28.0));
    MSG_VOID_1(swLbl, "setText:", id, NSSTR("Bật chỉnh camera"));
    MSG_VOID_1(swLbl, "setTextColor:", id, UIColorRGBA(0.86, 0.90, 0.96, 1.0));
    MSG_VOID_1(swLbl, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("systemFontOfSize:"), 14.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, swLbl);

    g_enableSwitch = MSG_ID_1(MSG_ID(objc_getClass("UISwitch"), "alloc"), "initWithFrame:", CGRect, MakeRect(204.0, 44.0, 51.0, 31.0));
    MSG_VOID_1(g_enableSwitch, "setOnTintColor:", id, UIColorRGBA(0.22, 0.74, 0.96, 1.0));
    MSG_VOID_3(g_enableSwitch, "addTarget:action:forControlEvents:", id, handler, SEL, sel_registerName("onSwitchChanged:"), unsigned long, (1 << 12));
    MSG_VOID_1(g_menuCard, "addSubview:", id, g_enableSwitch);

    // Built-in Minimap Enemy Visibility Switch row
    id mmLbl = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 84.0, 160.0, 28.0));
    MSG_VOID_1(mmLbl, "setText:", id, NSSTR("Hiện địch mini-map"));
    MSG_VOID_1(mmLbl, "setTextColor:", id, UIColorRGBA(0.86, 0.90, 0.96, 1.0));
    MSG_VOID_1(mmLbl, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("systemFontOfSize:"), 14.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, mmLbl);

    g_minimapSwitch = MSG_ID_1(MSG_ID(objc_getClass("UISwitch"), "alloc"), "initWithFrame:", CGRect, MakeRect(204.0, 82.0, 51.0, 31.0));
    MSG_VOID_1(g_minimapSwitch, "setOnTintColor:", id, UIColorRGBA(0.22, 0.74, 0.96, 1.0));
    MSG_VOID_3(g_minimapSwitch, "addTarget:action:forControlEvents:", id, handler, SEL, sel_registerName("onMinimapSwitchChanged:"), unsigned long, (1 << 12));
    MSG_VOID_1(g_menuCard, "addSubview:", id, g_minimapSwitch);

    // Slider row
    id distLbl = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 124.0, 150.0, 20.0));
    MSG_VOID_1(distLbl, "setText:", id, NSSTR("Khoảng cách"));
    MSG_VOID_1(distLbl, "setTextColor:", id, UIColorRGBA(0.75, 0.80, 0.88, 1.0));
    MSG_VOID_1(distLbl, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("systemFontOfSize:"), 13.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, distLbl);

    g_valueLabel = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(184.0, 124.0, 70.0, 20.0));
    MSG_VOID_1(g_valueLabel, "setTextColor:", id, UIColorRGBA(0.30, 0.85, 1.0, 1.0));
    MSG_VOID_1(g_valueLabel, "setTextAlignment:", long, 2);
    MSG_VOID_1(g_valueLabel, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("boldSystemFontOfSize:"), 14.0));
    MSG_VOID_1(g_menuCard, "addSubview:", id, g_valueLabel);

    g_slider = MSG_ID_1(MSG_ID(objc_getClass("UISlider"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 148.0, cardW - 28.0, 30.0));
    MSG_VOID_1(g_slider, "setMinimumValue:", float, 0.50f);
    MSG_VOID_1(g_slider, "setMaximumValue:", float, 3.00f);
    MSG_VOID_1(g_slider, "setMinimumTrackTintColor:", id, UIColorRGBA(0.22, 0.74, 0.96, 1.0));
    MSG_VOID_3(g_slider, "addTarget:action:forControlEvents:", id, handler, SEL, sel_registerName("onSliderChanged:"), unsigned long, (1 << 12));
    MSG_VOID_1(g_menuCard, "addSubview:", id, g_slider);

    // Preset buttons
    CGFloat bw = (cardW - 28.0 - 18.0) / 4.0;
    CGFloat by = 186.0;
    MSG_VOID_1(g_menuCard, "addSubview:", id, make_preset_btn("Ngắn",   MakeRect(14.0 + (bw + 6.0) * 0, by, bw, 30.0), handler, "onPresetClose:"));
    MSG_VOID_1(g_menuCard, "addSubview:", id, make_preset_btn("Chuẩn",  MakeRect(14.0 + (bw + 6.0) * 1, by, bw, 30.0), handler, "onPresetNorm:"));
    MSG_VOID_1(g_menuCard, "addSubview:", id, make_preset_btn("Xa",     MakeRect(14.0 + (bw + 6.0) * 2, by, bw, 30.0), handler, "onPresetFar:"));
    MSG_VOID_1(g_menuCard, "addSubview:", id, make_preset_btn("Siêu xa",MakeRect(14.0 + (bw + 6.0) * 3, by, bw, 30.0), handler, "onPresetUltra:"));

    MSG_VOID_1(g_rootView, "addSubview:", id, g_menuCard);

    load_prefs();
    sync_ui_values();

    // Start CADisplayLink on main run loop
    g_displayLink = MSG_ID_2(objc_getClass("CADisplayLink"), "displayLinkWithTarget:selector:", id, handler, SEL, sel_registerName("onDisplayLink:"));
    id mainLoop = MSG_ID(objc_getClass("NSRunLoop"), "mainRunLoop");
    id* commonModesPtr = (id*)dlsym(RTLD_DEFAULT, "NSRunLoopCommonModes");
    id mode = (commonModesPtr && *commonModesPtr) ? *commonModesPtr : NSSTR("kCFRunLoopCommonModes");
    MSG_VOID_2(g_displayLink, "addToRunLoop:forMode:", id, mainLoop, id, mode);
}

static void on_retry_timer(void* ctx) {
    int attempt = (int)(intptr_t)ctx;
    id app = MSG_ID(objc_getClass("UIApplication"), "sharedApplication");
    if (app && find_unity_framework_base() != 0) {
        setup_overlay_ui();
    } else if (attempt < 30) {
        dispatch_after_f(dispatch_time(DISPATCH_TIME_NOW, (int64_t)1 * NSEC_PER_SEC),
                         dispatch_get_main_queue(), (void*)(intptr_t)(attempt + 1), on_retry_timer);
    }
}

__attribute__((constructor))
static void lq_cam_mod_init(void) {
    dispatch_after_f(dispatch_time(DISPATCH_TIME_NOW, (int64_t)3 * NSEC_PER_SEC),
                     dispatch_get_main_queue(), (void*)(intptr_t)0, on_retry_timer);
}
