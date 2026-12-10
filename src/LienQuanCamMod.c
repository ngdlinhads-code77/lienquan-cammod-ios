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

struct dispatch_queue_s;
typedef struct dispatch_queue_s* dispatch_queue_t;
typedef uint64_t dispatch_time_t;
extern struct dispatch_queue_s _dispatch_main_q;
#define dispatch_get_main_queue() (&_dispatch_main_q)
extern dispatch_time_t dispatch_time(dispatch_time_t when, int64_t delta);
extern void dispatch_after_f(dispatch_time_t when, dispatch_queue_t queue, void* context, void (*work)(void*));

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

// Typed objc_msgSend helpers (ARM64 uses standard objc_msgSend for all types)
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

#define RVA_ACTOR_MGR_GET_INSTANCE      0x06e5613cULL
#define RVA_ACTOR_LINKER_IS_HOST_CAMP   0x06ff6950ULL
#define OFFSET_ACTOR_MGR_HERO_ACTORS    0x20ULL
#define OFFSET_LIST_ITEMS               0x08ULL
#define OFFSET_LIST_COUNT               0x10ULL
#define OFFSET_ARRAY_DATA               0x20ULL
#define STRIDE_POOL_OBJ_HANDLE          16ULL

#define OFFSET_ACTOR_LOC_X              0x18cULL
#define OFFSET_ACTOR_LOC_Z              0x194ULL
#define OFFSET_ACTOR_VISIBLE            0x1ddULL
#define OFFSET_ACTOR_CAMP               0x22cULL

#define MAX_MINIMAP_DOTS                10
#define MINIMAP_SIZE                    136.0
#define WORLD_HALF_EXTENT               55000.0

static uintptr_t g_unityBase = 0;

// Mod state
static bool  g_modEnabled      = false;
static bool  g_justDisabled    = false;
static float g_camDistance     = 1.50f;
static float g_nativeZoomRate  = 1.00f;
static bool  g_minimapEnabled  = true;
static bool  g_inMatch         = false;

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

// Minimap UI refs
static id g_minimapCard   = NULL;
static id g_minimapHeader = NULL;
static id g_minimapDots[MAX_MINIMAP_DOTS];

static bool is_valid_ptr(uintptr_t p) {
    return p > 0x100000000ULL && p < 0x8000000000ULL && ((p & 0x7ULL) == 0);
}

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

    uintptr_t klass = *(uintptr_t*)(base + OFFSET_MOBA_CAMERA_TYPEINFO);
    if (!is_valid_ptr(klass)) return 0;

    uintptr_t static_fields = *(uintptr_t*)(klass + OFFSET_KLASS_STATIC_FIELDS);
    if (!is_valid_ptr(static_fields)) return 0;

    uintptr_t moba_cam = *(uintptr_t*)(static_fields);
    if (!is_valid_ptr(moba_cam)) return 0;

    uintptr_t cached_ptr = *(uintptr_t*)(moba_cam + OFFSET_UNITY_OBJ_CACHED_PTR);
    if (cached_ptr == 0) return 0;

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

static void update_minimap_hud(bool in_match) {
    if (!g_minimapCard) return;

    if (!g_minimapEnabled || !in_match) {
        MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);
        return;
    }

    uintptr_t base = find_unity_framework_base();
    if (!base) {
        MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);
        return;
    }

    typedef uintptr_t (*GetActorMgrFn)(uintptr_t method);
    typedef bool (*IsHostCampFn)(uintptr_t actor, uintptr_t method);

    uintptr_t actorMgr = ((GetActorMgrFn)(base + RVA_ACTOR_MGR_GET_INSTANCE))(0);
    if (!is_valid_ptr(actorMgr)) {
        MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);
        return;
    }

    uintptr_t heroList = *(uintptr_t*)(actorMgr + OFFSET_ACTOR_MGR_HERO_ACTORS);
    if (!is_valid_ptr(heroList)) {
        MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);
        return;
    }

    int32_t count = *(int32_t*)(heroList + OFFSET_LIST_COUNT);
    uintptr_t items = *(uintptr_t*)(heroList + OFFSET_LIST_ITEMS);
    if (count <= 0 || count > 24 || !is_valid_ptr(items)) {
        MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);
        return;
    }

    MSG_VOID_1(g_minimapCard, "setHidden:", bool, false);

    // Detect host camp to orient minimap (allies always bottom-left, enemies top-right)
    int32_t hostCamp = 1;
    for (int32_t i = 0; i < count; i++) {
        uintptr_t actor = *(uintptr_t*)(items + OFFSET_ARRAY_DATA + (uintptr_t)i * STRIDE_POOL_OBJ_HANDLE);
        if (!is_valid_ptr(actor)) continue;
        if (((IsHostCampFn)(base + RVA_ACTOR_LINKER_IS_HOST_CAMP))(actor, 0)) {
            hostCamp = *(int32_t*)(actor + OFFSET_ACTOR_CAMP);
            break;
        }
    }
    bool flipMap = (hostCamp == 2);

    int dotIdx = 0;
    int allyCnt = 0;
    int enemyCnt = 0;

    for (int32_t i = 0; i < count && dotIdx < MAX_MINIMAP_DOTS; i++) {
        uintptr_t actor = *(uintptr_t*)(items + OFFSET_ARRAY_DATA + (uintptr_t)i * STRIDE_POOL_OBJ_HANDLE);
        if (!is_valid_ptr(actor)) continue;

        bool isAlly = ((IsHostCampFn)(base + RVA_ACTOR_LINKER_IS_HOST_CAMP))(actor, 0);
        int32_t x_mm = *(int32_t*)(actor + OFFSET_ACTOR_LOC_X);
        int32_t z_mm = *(int32_t*)(actor + OFFSET_ACTOR_LOC_Z);
        uint8_t visible = *(uint8_t*)(actor + OFFSET_ACTOR_VISIBLE);

        double u = ((double)x_mm + WORLD_HALF_EXTENT) / (WORLD_HALF_EXTENT * 2.0);
        double v = 1.0 - ((double)z_mm + WORLD_HALF_EXTENT) / (WORLD_HALF_EXTENT * 2.0);
        if (flipMap) {
            u = 1.0 - u;
            v = 1.0 - v;
        }
        if (u < 0.03) u = 0.03; if (u > 0.97) u = 0.97;
        if (v < 0.03) v = 0.03; if (v > 0.97) v = 0.97;

        CGFloat mapTop = 18.0;
        CGFloat mapArea = MINIMAP_SIZE - 8.0;
        CGFloat px = 4.0 + u * mapArea - 5.0;
        CGFloat py = mapTop + v * mapArea - 5.0;

        id dot = g_minimapDots[dotIdx++];
        MSG_VOID_1(dot, "setHidden:", bool, false);
        MSG_VOID_1(dot, "setFrame:", CGRect, MakeRect(px, py, 10.0, 10.0));

        if (isAlly) {
            allyCnt++;
            MSG_VOID_1(dot, "setBackgroundColor:", id, UIColorRGBA(0.22, 0.78, 0.98, 1.0));
        } else {
            enemyCnt++;
            if (visible) {
                MSG_VOID_1(dot, "setBackgroundColor:", id, UIColorRGBA(0.96, 0.24, 0.36, 1.0));
            } else {
                MSG_VOID_1(dot, "setBackgroundColor:", id, UIColorRGBA(0.96, 0.42, 0.25, 0.45));
            }
        }
    }

    for (int i = dotIdx; i < MAX_MINIMAP_DOTS; i++) {
        MSG_VOID_1(g_minimapDots[i], "setHidden:", bool, true);
    }

    if (g_minimapHeader) {
        char hdrBuf[32];
        hdrBuf[0] = '5'; hdrBuf[1] = 'v'; hdrBuf[2] = '5'; hdrBuf[3] = ' ';
        hdrBuf[4] = 'T'; hdrBuf[5] = 'a'; hdrBuf[6] = ':';
        hdrBuf[7] = (char)('0' + (allyCnt % 10));
        hdrBuf[8] = ' '; hdrBuf[9] = '|'; hdrBuf[10] = ' ';
        hdrBuf[11] = 'D'; hdrBuf[12] = 'i'; hdrBuf[13] = 'c'; hdrBuf[14] = 'h'; hdrBuf[15] = ':';
        hdrBuf[16] = (char)('0' + (enemyCnt % 10));
        hdrBuf[17] = '\0';
        MSG_VOID_1(g_minimapHeader, "setText:", id, NSSTR(hdrBuf));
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
        float* zoom_ptr = (float*)(moba_cam + OFFSET_MOBA_CAM_ZOOM_RATE);
        if (g_modEnabled) {
            *zoom_ptr = g_camDistance;
        } else {
            if (g_justDisabled) {
                *zoom_ptr = g_nativeZoomRate;
                g_justDisabled = false;
            } else {
                float cur = *zoom_ptr;
                if (cur >= 0.50f && cur <= 2.50f) {
                    g_nativeZoomRate = cur;
                }
            }
        }
    }

    update_minimap_hud(now_in_match);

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

static void setup_minimap_view(Class uiViewCls, id handler, CGRect bounds) {
    CGFloat mx = bounds.size.width - MINIMAP_SIZE - 18.0;
    if (mx < 16.0) mx = 16.0;
    CGFloat my = 18.0;

    g_minimapCard = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(mx, my, MINIMAP_SIZE, MINIMAP_SIZE + 16.0));
    MSG_VOID_1(g_minimapCard, "setBackgroundColor:", id, UIColorRGBA(0.05, 0.07, 0.11, 0.80));
    id mmLayer = MSG_ID(g_minimapCard, "layer");
    MSG_VOID_1(mmLayer, "setCornerRadius:", CGFloat, 10.0);
    MSG_VOID_1(mmLayer, "setBorderWidth:", CGFloat, 1.0);
    MSG_VOID_1(mmLayer, "setBorderColor:", id, MSG_ID(UIColorRGBA(0.30, 0.78, 0.96, 0.55), "CGColor"));
    MSG_VOID_1(g_minimapCard, "setHidden:", bool, true);

    id panMM = MSG_ID_2(MSG_ID(objc_getClass("UIPanGestureRecognizer"), "alloc"), "initWithTarget:action:", id, handler, SEL, sel_registerName("onPanView:"));
    MSG_VOID_1(g_minimapCard, "addGestureRecognizer:", id, panMM);

    // Header label
    g_minimapHeader = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(6.0, 2.0, MINIMAP_SIZE - 12.0, 14.0));
    MSG_VOID_1(g_minimapHeader, "setText:", id, NSSTR("5v5 Radar"));
    MSG_VOID_1(g_minimapHeader, "setTextColor:", id, UIColorRGBA(0.85, 0.92, 1.0, 0.95));
    MSG_VOID_1(g_minimapHeader, "setTextAlignment:", long, 1);
    MSG_VOID_1(g_minimapHeader, "setFont:", id, ((id (*)(id, SEL, CGFloat))objc_msgSend)(objc_getClass("UIFont"), sel_registerName("boldSystemFontOfSize:"), 10.0));
    MSG_VOID_1(g_minimapCard, "addSubview:", id, g_minimapHeader);

    // Subtle crosshair guide lines
    id hLine = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(4.0, 18.0 + (MINIMAP_SIZE - 8.0) * 0.5, MINIMAP_SIZE - 8.0, 1.0));
    MSG_VOID_1(hLine, "setBackgroundColor:", id, UIColorRGBA(1.0, 1.0, 1.0, 0.10));
    MSG_VOID_1(g_minimapCard, "addSubview:", id, hLine);

    id vLine = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(4.0 + (MINIMAP_SIZE - 8.0) * 0.5, 18.0, 1.0, MINIMAP_SIZE - 8.0));
    MSG_VOID_1(vLine, "setBackgroundColor:", id, UIColorRGBA(1.0, 1.0, 1.0, 0.10));
    MSG_VOID_1(g_minimapCard, "addSubview:", id, vLine);

    // 10 Hero dots (5v5)
    for (int i = 0; i < MAX_MINIMAP_DOTS; i++) {
        id dot = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(0.0, 0.0, 10.0, 10.0));
        id dl = MSG_ID(dot, "layer");
        MSG_VOID_1(dl, "setCornerRadius:", CGFloat, 5.0);
        MSG_VOID_1(dl, "setBorderWidth:", CGFloat, 1.5);
        MSG_VOID_1(dl, "setBorderColor:", id, MSG_ID(UIColorRGBA(1.0, 1.0, 1.0, 0.90), "CGColor"));
        MSG_VOID_1(dot, "setHidden:", bool, true);
        MSG_VOID_1(g_minimapCard, "addSubview:", id, dot);
        g_minimapDots[i] = dot;
    }

    MSG_VOID_1(g_rootView, "addSubview:", id, g_minimapCard);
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
    g_menuCard = MSG_ID_1(MSG_ID(uiViewCls, "alloc"), "initWithFrame:", CGRect, MakeRect(84.0, 64.0, cardW, cardH));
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

    // Minimap 5v5 Switch row
    id mmLbl = MSG_ID_1(MSG_ID(objc_getClass("UILabel"), "alloc"), "initWithFrame:", CGRect, MakeRect(14.0, 84.0, 160.0, 28.0));
    MSG_VOID_1(mmLbl, "setText:", id, NSSTR("Mini-map 5v5"));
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

    setup_minimap_view(uiViewCls, handler, bounds);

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
