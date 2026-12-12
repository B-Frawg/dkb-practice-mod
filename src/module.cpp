#include <stddef.h>
#include <stdint.h>

#define HIDDEN __attribute__((visibility("hidden")))

struct MemoryInfo {
    uint64_t addr, size;
    uint32_t type, attr, perm, ipc_ref, dev_ref, pad;
};

extern "C" {
uint32_t svc_query_memory(MemoryInfo* out, uint32_t* page_info, uint64_t addr);
void nnMain(void);
}

#define NPAD_IMPORT(name, mangled) \
    extern "C" int name(void* out, int count, const uint32_t* id) __asm__(mangled)
NPAD_IMPORT(sdk_npad_dual,     "_ZN2nn3hid13GetNpadStatesEPNS0_16NpadJoyDualStateEiRKj");
NPAD_IMPORT(sdk_npad_fullkey,  "_ZN2nn3hid13GetNpadStatesEPNS0_16NpadFullKeyStateEiRKj");
NPAD_IMPORT(sdk_npad_left,     "_ZN2nn3hid13GetNpadStatesEPNS0_16NpadJoyLeftStateEiRKj");
NPAD_IMPORT(sdk_npad_right,    "_ZN2nn3hid13GetNpadStatesEPNS0_17NpadJoyRightStateEiRKj");
NPAD_IMPORT(sdk_npad_handheld, "_ZN2nn3hid13GetNpadStatesEPNS0_17NpadHandheldStateEiRKj");
extern "C" void sdk_vib_mixer_onsr(void* self, float* out, void* inputs)
    __asm__("_ZN2nn3hid14VibrationMixer20OnNextSampleRequiredEPNS0_14VibrationValueEPNS_4util13IntrusiveListINS0_23VibrationNodeConnectionENS4_27IntrusiveListBaseNodeTraitsIS6_S6_EEEE");
extern "C" void sdk_vib_player_onsr(void* self, float* out, void* inputs)
    __asm__("_ZN2nn3hid15VibrationPlayer20OnNextSampleRequiredEPNS0_14VibrationValueEPNS_4util13IntrusiveListINS0_23VibrationNodeConnectionENS4_27IntrusiveListBaseNodeTraitsIS6_S6_EEEE");

extern "C" {
HIDDEN uintptr_t g_dk_seen;
HIDDEN volatile uint64_t g_dk_calls;
HIDDEN uintptr_t g_dk_orig_58;
HIDDEN uintptr_t g_dk_orig_60;
void dk_vt_thunk_58();
void dk_vt_thunk_60();
}

extern "C" HIDDEN void* memset(void* d, int c, size_t n) {
    auto* p = static_cast<volatile uint8_t*>(d);
    while (n--) *p++ = static_cast<uint8_t>(c);
    return d;
}
extern "C" HIDDEN void* memcpy(void* d, const void* s, size_t n) {
    auto* o = static_cast<volatile uint8_t*>(d);
    auto* i = static_cast<const uint8_t*>(s);
    while (n--) *o++ = *i++;
    return d;
}

namespace {

namespace game {
constexpr uintptr_t kMainSize = 0x2810000;
constexpr uintptr_t kNnMain = 0x5bdef0;
constexpr uintptr_t kGotNpad[5] = {0x24734f0, 0x24734f8, 0x2473500, 0x2473508, 0x2473510};
constexpr uintptr_t kGotVibMixerOnsr = 0x2474460;
constexpr uintptr_t kGotVibPlayerOnsr = 0x2474478;
constexpr uintptr_t kChangeStage = 0x14fdd70;
constexpr uintptr_t kResetPlayerPos = 0x3cedd0;
constexpr uintptr_t kDkVtable = 0x238d1a8;
constexpr uintptr_t kDkSlot58Orig = 0x235900;
constexpr uintptr_t kDkSlot60Orig = 0x2f3e4c;
constexpr uintptr_t kSceneInfoGetter = 0x308eb0;
constexpr uintptr_t kFillBananergy = 0x1509ef0;
struct Sig { uintptr_t off; uint32_t word; };
constexpr Sig kSigs[] = {
    {0x14fdd8c, 0xf9401c00},
    {0x1510fa0, 0x97ffb374},
    {0x7fde88, 0x9100e100},
    {0x5fbec4, 0xf9403000},
    {0x1509efc, 0x91014008},
    {0x1509f18, 0xbd4ea500},
    {0x1515198, 0xbd40e001},
    {0x15151a0, 0x39039008},
};
const char* const kLayers[] = {
    "GroundLevelStage", "UnderLevelStage",  "LakeLevelStage",   "HillLevelStage",
    "WildLevelStage",   "BranchLevelStage", "IceLevelStage",    "ForestLevelStage",
    "FortLevelStage",   "ResortLevelStage", "StormLevelStage",  "ArenaLevelStage",
    "RaceLevelStage",   "DesertLevelStage", "SoundLevelStage",  "MeltLevelStage",
    "KeepOutLevelStage", "CoreLevelStage",  "TowerLevelStage",  "CityLevelStage",
    "IslandLevelStage",
};
constexpr int kLayerCount = sizeof(kLayers) / sizeof(kLayers[0]);
}

struct Vec3 { float x, y, z; };

using ChangeStageFn = void (*)(uintptr_t, const char*, const char*);
using ResetPositionFn = void (*)(uintptr_t, const Vec3*);
using NpadFn = int (*)(void*, int, const uint32_t*);
using OnsrFn = void (*)(void*, float*, void*);

uintptr_t g_main;
bool g_version_ok;
uintptr_t g_holder;
char g_stage[96];

constexpr int kSlots = 5;
struct Slot { Vec3 pos; bool valid; char stage[96]; };
Slot g_slots[kSlots];
int g_slot;

struct Restore {
    bool active;
    int phase, frames, quiet;
    uint64_t last_calls, calls_at_resume, last_tick;
    uintptr_t old_dk;
    Vec3 pos;
} g_restore;

const char* g_rumble_pattern;
int g_rumble_step;
bool g_rumble_on;
volatile bool g_mod_held;
char g_count_pattern[kSlots * 12 + 1];
const float kVibOn[4] = {1.0f, 160.0f, 1.0f, 320.0f};

NpadFn g_real_npad[5];
OnsrFn g_real_mixer_onsr, g_real_player_onsr;

struct CapSave { void* self; float cap; };
CapSave g_caps[4];

template <typename T> T rd(uintptr_t a) { return *reinterpret_cast<volatile const T*>(a); }

Vec3 rdv(uintptr_t a) {
    auto* p = reinterpret_cast<volatile const float*>(a);
    Vec3 v;
    v.x = p[0]; v.y = p[1]; v.z = p[2];
    return v;
}

bool query(uintptr_t a, MemoryInfo& mi) {
    uint32_t pi = 0;
    memset(&mi, 0, sizeof(mi));
    return svc_query_memory(&mi, &pi, a) == 0;
}

bool readable(uintptr_t a, size_t n) {
    if (a < 0x10000) return false;
    MemoryInfo mi;
    if (!query(a, mi) || mi.type == 0 || !(mi.perm & 1)) return false;
    return a + n <= mi.addr + mi.size;
}

bool in_main(uintptr_t v) { return v >= g_main && v < g_main + game::kMainSize; }

void copy_str(char* dst, size_t cap, const char* src) {
    size_t i = 0;
    if (src)
        for (; i + 1 < cap && src[i]; i++) dst[i] = src[i];
    dst[i] = 0;
}

bool str_eq(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

uint64_t ticks() { uint64_t v; asm volatile("mrs %0, cntpct_el0" : "=r"(v)); return v; }
uint64_t tick_freq() { uint64_t v; asm volatile("mrs %0, cntfrq_el0" : "=r"(v)); return v ? v : 19200000; }

bool is_dk(uintptr_t a) {
    return a && readable(a, 0x110) && rd<uintptr_t>(a) == g_main + game::kDkVtable;
}

bool actor_trans(uintptr_t actor, Vec3& out) {
    if (!readable(actor, 0x68)) return false;
    uintptr_t pose = rd<uintptr_t>(actor + 0x60);
    if (!readable(pose, 0x14) || !in_main(rd<uintptr_t>(pose))) return false;
    out = rdv(pose + 0x8);
    return true;
}

uintptr_t current_dk() { return is_dk(g_dk_seen) ? g_dk_seen : 0; }

void refresh_scene_from_dk() {
    uintptr_t dk = current_dk();
    if (!dk) return;
    uintptr_t si = 0;
    for (uintptr_t o = 0x8; o <= 0x80 && !si; o += 8) {
        uintptr_t v = rd<uintptr_t>(dk + o);
        if (!in_main(v) || rd<uintptr_t>(v + 0x10) != g_main + game::kSceneInfoGetter) continue;
        si = rd<uintptr_t>(dk + o + 0xb8);
    }
    if (!si || !readable(si, 0x38)) return;
    uintptr_t holder = rd<uintptr_t>(si + 0x30);
    if (holder && readable(holder, 0x40)) g_holder = holder;
}

const char* current_stage() {
    if (g_holder && readable(g_holder + 0x20, 8)) {
        uintptr_t info = rd<uintptr_t>(g_holder + 0x20);
        if (readable(info + 0x18, 8)) {
            uintptr_t buf = rd<uintptr_t>(info + 0x18);
            if (readable(buf, 8)) {
                const char* s = reinterpret_cast<const char*>(rd<uintptr_t>(buf));
                if (s && readable(reinterpret_cast<uintptr_t>(s), 1) && s[0]) {
                    copy_str(g_stage, sizeof(g_stage), s);
                    return g_stage;
                }
            }
        }
    }
    return g_stage[0] ? g_stage : nullptr;
}

bool change_stage(const char* stage) {
    if (!g_holder) return false;
    reinterpret_cast<ChangeStageFn>(g_main + game::kChangeStage)(g_holder, stage, "");
    return true;
}

int layer_of(const char* st) {
    if (!st) return -1;
    for (int i = 0; i < game::kLayerCount; i++)
        if (str_eq(st, game::kLayers[i])) return i;
    for (int i = 0; i < game::kLayerCount; i++) {
        const char* L = game::kLayers[i];
        int n = 0;
        while (L[n] && !(L[n] == 'L' && L[n + 1] == 'e' && L[n + 2] == 'v')) n++;
        int k = 0;
        while (k < n && st[k] == L[k]) k++;
        if (k == n && st[n] >= 'A' && st[n] <= 'Z') return i;
    }
    return -1;
}

void rumble(bool ok) {
    g_rumble_pattern = ok ? "111111111111111111111111" : "111111111111000000000111111111111";
    g_rumble_step = 0;
}

void rumble_count(int n) {
    int k = 0;
    for (int i = 0; i < n && k + 12 <= (int)sizeof(g_count_pattern) - 1; i++)
        for (int j = 0; j < 12; j++) g_count_pattern[k++] = j < 6 ? '1' : '0';
    g_count_pattern[k] = 0;
    g_rumble_pattern = g_count_pattern;
    g_rumble_step = 0;
}

void rumble_tick() {
    if (!g_rumble_pattern) return;
    char c = g_rumble_pattern[g_rumble_step];
    if (!c) {
        g_rumble_pattern = nullptr;
        g_rumble_on = false;
        return;
    }
    g_rumble_on = c == '1';
    g_rumble_step++;
}

void apply_rumble_override(float* out) {
    if (!out) return;
    if (g_rumble_pattern && g_rumble_on) {
        out[0] = kVibOn[0]; out[1] = kVibOn[1]; out[2] = kVibOn[2]; out[3] = kVibOn[3];
    } else if (g_mod_held || g_rumble_pattern) {
        out[0] = 0.0f; out[2] = 0.0f;
    }
}

void hook_mixer_onsr(void* self, float* out, void* inputs) {
    g_real_mixer_onsr(self, out, inputs);
    float* cap = reinterpret_cast<float*>(static_cast<uint8_t*>(self) + 0x48);
    bool pulse = g_rumble_pattern && g_rumble_on;
    CapSave* slot = nullptr;
    for (auto& c : g_caps) if (c.self == self) slot = &c;
    if (pulse) {
        if (!slot) for (auto& c : g_caps) if (!c.self) { c.self = self; c.cap = *cap; slot = &c; break; }
        if (slot) *cap = 1.0f;
    } else if (slot) {
        *cap = slot->cap;
        slot->self = nullptr;
    }
    apply_rumble_override(out);
}

void hook_player_onsr(void* self, float* out, void* inputs) {
    g_real_player_onsr(self, out, inputs);
    apply_rumble_override(out);
}

enum Action { kSave, kLoad, kReset, kNextLayer, kPrevLayer, kResetToSaved, kNextSlot, kPrevSlot, kFill };

void run_action(int a) {
    refresh_scene_from_dk();
    bool ok = false;
    Slot& sl = g_slots[g_slot];
    switch (a) {
    case kSave: {
        uintptr_t dk = current_dk();
        Vec3 p;
        if (!dk || !actor_trans(dk, p)) break;
        sl.pos = p;
        sl.valid = true;
        copy_str(sl.stage, sizeof(sl.stage), current_stage());
        ok = true;
        break;
    }
    case kLoad: {
        uintptr_t dk = current_dk();
        if (!sl.valid || !dk) break;
        const char* st = current_stage();
        if (sl.stage[0] && st && !str_eq(st, sl.stage)) break;
        reinterpret_cast<ResetPositionFn>(g_main + game::kResetPlayerPos)(dk, &sl.pos);
        ok = true;
        break;
    }
    case kReset: {
        const char* st = current_stage();
        if (!st) break;
        char name[96];
        copy_str(name, sizeof(name), st);
        ok = change_stage(name);
        break;
    }
    case kNextLayer:
    case kPrevLayer: {
        int cur = layer_of(current_stage());
        int next = cur < 0 ? (a == kNextLayer ? 0 : -1) : cur + (a == kNextLayer ? 1 : -1);
        if (next < 0 || next >= game::kLayerCount) break;
        ok = change_stage(game::kLayers[next]);
        break;
    }
    case kResetToSaved: {
        if (!sl.valid) break;
        const char* st = sl.stage[0] ? sl.stage : current_stage();
        if (!st) break;
        char name[96];
        copy_str(name, sizeof(name), st);
        if (!change_stage(name)) break;
        g_restore.active = true;
        g_restore.phase = 0;
        g_restore.frames = 0;
        g_restore.quiet = 0;
        g_restore.last_calls = g_dk_calls;
        g_restore.old_dk = g_dk_seen;
        g_restore.last_tick = ticks();
        g_restore.pos = sl.pos;
        return;
    }
    case kFill: {
        uintptr_t dk = current_dk();
        if (!dk) break;
        uintptr_t v = rd<uintptr_t>(dk + 0x50);
        if (!in_main(v) || rd<uintptr_t>(v + 0x10) != g_main + game::kSceneInfoGetter) break;
        uintptr_t si = rd<uintptr_t>(dk + 0x50 + 0xb8);
        if (!si || !readable(si + 0x30, 8)) break;
        uintptr_t holder = rd<uintptr_t>(si + 0x30);
        if (!holder || !readable(holder + 0xe0, 8)) break;
        reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kFillBananergy)(dk);
        ok = true;
        break;
    }
    case kNextSlot:
    case kPrevSlot:
        g_slot = (g_slot + (a == kNextSlot ? 1 : kSlots - 1)) % kSlots;
        rumble_count(g_slot + 1);
        return;
    }
    rumble(ok);
}

void restore_tick() {
    if (!g_restore.active) return;
    uint64_t calls = g_dk_calls;
    bool running = calls != g_restore.last_calls;
    g_restore.last_calls = calls;
    if (++g_restore.frames > 60 * 30) {
        g_restore.active = false;
        rumble(false);
        return;
    }
    uint64_t now = ticks();
    uint64_t gap = now - g_restore.last_tick;
    g_restore.last_tick = now;
    if (g_restore.phase == 0) {
        g_restore.quiet = running ? 0 : g_restore.quiet + 1;
        if (g_restore.quiet >= 5 || gap > tick_freq() / 5 || g_dk_seen != g_restore.old_dk) {
            g_restore.phase = 1;
            g_restore.calls_at_resume = 0;
        }
        return;
    }
    if (!running) return;
    if (!g_restore.calls_at_resume) g_restore.calls_at_resume = calls;
    if (calls - g_restore.calls_at_resume < 120) return;
    g_restore.active = false;
    uintptr_t dk = current_dk();
    if (!dk) { rumble(false); return; }
    reinterpret_cast<ResetPositionFn>(g_main + game::kResetPlayerPos)(dk, &g_restore.pos);
    rumble(true);
}

enum : uint64_t {
    kA = 1ull << 0, kRS = 1ull << 5, kL = 1ull << 6,
    kZL = 1ull << 8, kZR = 1ull << 9, kMinus = 1ull << 11,
    kLeft = 1ull << 12, kUp = 1ull << 13, kRight = 1ull << 14, kDown = 1ull << 15,
};
constexpr uint64_t kModifier = kRS;
constexpr uint64_t kComboButtons = kLeft | kUp | kRight | kDown | kMinus | kA | kL | kZL | kZR;
constexpr int kStateSize = 0x28;

uint64_t g_prev[5][2];

void on_states(int style, void* out, int count, const uint32_t* idp) {
    if (!out || count <= 0 || !idp) return;
    uint32_t id = *idp;
    int slot = id == 0x20 ? 1 : (id == 0 ? 0 : -1);
    if (slot < 0) return;
    auto* base = static_cast<uint8_t*>(out);
    uint64_t btn = *reinterpret_cast<uint64_t*>(base + 8);
    static int s_active = -1;
    if (btn) s_active = style * 2 + slot;
    bool held = (btn & kModifier) == kModifier;
    if (s_active == style * 2 + slot) {
        g_mod_held = held;
        rumble_tick();
        restore_tick();
    }
    uint64_t prev = g_prev[style][slot];
    g_prev[style][slot] = btn;
    if (count > 16) count = 16;

    static bool s_hold[5][2], s_used[5][2];
    static int s_inject[5][2];
    if (!held) {
        if (s_hold[style][slot]) {
            s_hold[style][slot] = false;
            if (!s_used[style][slot]) s_inject[style][slot] = 3;
        }
        if (s_inject[style][slot] > 0) {
            s_inject[style][slot]--;
            *reinterpret_cast<uint64_t*>(base + 8) |= kModifier;
        }
        return;
    }
    if (!s_hold[style][slot]) { s_hold[style][slot] = true; s_used[style][slot] = false; }
    for (int i = 0; i < count; i++)
        *reinterpret_cast<uint64_t*>(base + i * kStateSize + 8) &= ~(kComboButtons | kModifier);

    uint64_t pressed = btn & ~prev & kComboButtons;
    if (!pressed || !g_version_ok) return;
    s_used[style][slot] = true;
    if (pressed & kLeft)  run_action(kSave);
    if (pressed & kRight) run_action(kLoad);
    if (pressed & kDown)  run_action(kReset);
    if (pressed & kUp)    run_action(kNextLayer);
    if (pressed & kMinus) run_action(kPrevLayer);
    if (pressed & kA)     run_action(kResetToSaved);
    if (pressed & kZR)    run_action(kNextSlot);
    if (pressed & kZL)    run_action(kPrevSlot);
    if (pressed & kL)     run_action(kFill);
}

#define NPAD_HOOK(idx, fn)                                     \
    int fn(void* out, int count, const uint32_t* id) {         \
        int r = g_real_npad[idx](out, count, id);              \
        on_states(idx, out, count, id);                        \
        return r;                                              \
    }
NPAD_HOOK(0, hook_dual)
NPAD_HOOK(1, hook_fullkey)
NPAD_HOOK(2, hook_left)
NPAD_HOOK(3, hook_right)
NPAD_HOOK(4, hook_handheld)

const NpadFn kNpadHooks[5] = {hook_dual, hook_fullkey, hook_left, hook_right, hook_handheld};

bool writable(uintptr_t a) {
    MemoryInfo mi;
    return query(a, mi) && (mi.perm & 2);
}

void write_ptr(uintptr_t a, uintptr_t v) { *reinterpret_cast<volatile uintptr_t*>(a) = v; }

bool check_build() {
    for (const auto& s : game::kSigs)
        if (rd<uint32_t>(g_main + s.off) != s.word) return false;
    return true;
}

void patch_vtable_slot(uintptr_t slot_off, uintptr_t expect_off, uintptr_t& orig, void (*thunk)()) {
    uintptr_t slot = g_main + game::kDkVtable + slot_off;
    if (!writable(slot) || rd<uintptr_t>(slot) != g_main + expect_off) return;
    orig = rd<uintptr_t>(slot);
    write_ptr(slot, reinterpret_cast<uintptr_t>(thunk));
}

void install() {
    patch_vtable_slot(0x58, game::kDkSlot58Orig, g_dk_orig_58, dk_vt_thunk_58);
    patch_vtable_slot(0x60, game::kDkSlot60Orig, g_dk_orig_60, dk_vt_thunk_60);

    NpadFn volatile real[5] = {&sdk_npad_dual, &sdk_npad_fullkey, &sdk_npad_left, &sdk_npad_right, &sdk_npad_handheld};
    for (int i = 0; i < 5; i++) {
        g_real_npad[i] = real[i];
        uintptr_t slot = g_main + game::kGotNpad[i];
        if (g_real_npad[i] && writable(slot)) write_ptr(slot, reinterpret_cast<uintptr_t>(kNpadHooks[i]));
    }

    OnsrFn volatile mo = &sdk_vib_mixer_onsr;
    OnsrFn volatile po = &sdk_vib_player_onsr;
    g_real_mixer_onsr = mo;
    g_real_player_onsr = po;
    if (g_real_mixer_onsr && writable(g_main + game::kGotVibMixerOnsr))
        write_ptr(g_main + game::kGotVibMixerOnsr, reinterpret_cast<uintptr_t>(&hook_mixer_onsr));
    if (g_real_player_onsr && writable(g_main + game::kGotVibPlayerOnsr))
        write_ptr(g_main + game::kGotVibPlayerOnsr, reinterpret_cast<uintptr_t>(&hook_player_onsr));
}

}

extern "C" HIDDEN void dkp_module_init() {
    g_main = reinterpret_cast<uintptr_t>(&nnMain) - game::kNnMain;
    if (!check_build()) return;
    g_version_ok = true;
    install();
}
