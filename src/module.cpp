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
extern "C" {
uint32_t sdk_fs_open(uintptr_t* out, const char* path, int mode) __asm__("_ZN2nn2fs8OpenFileEPNS0_10FileHandleEPKci");
void sdk_fs_close(uintptr_t h) __asm__("_ZN2nn2fs9CloseFileENS0_10FileHandleE");
uint32_t sdk_fs_write(uintptr_t h, int64_t off, const void* buf, size_t size, const void* opt) __asm__("_ZN2nn2fs9WriteFileENS0_10FileHandleElPKvmRKNS0_11WriteOptionE");
uint32_t sdk_fs_set_size(uintptr_t h, int64_t size) __asm__("_ZN2nn2fs11SetFileSizeENS0_10FileHandleEl");
uint32_t sdk_fs_flush(uintptr_t h) __asm__("_ZN2nn2fs9FlushFileENS0_10FileHandleE");
uint32_t sdk_fs_commit(const char* mount) __asm__("_ZN2nn2fs6CommitEPKc");
}

extern "C" {
HIDDEN uintptr_t g_dk_seen;
HIDDEN volatile uint64_t g_dk_calls;
HIDDEN uintptr_t g_dk_orig_58;
HIDDEN uintptr_t g_dk_orig_60;
HIDDEN uintptr_t g_model_orig_60;
void dk_vt_thunk_58();
void dk_vt_thunk_60();
void model_vt_thunk_60();
void menu_movement_hook(uintptr_t self);
void nup_movement_hook(uintptr_t self);
void nup_decided_hook(uintptr_t self, uintptr_t button);
void cam_hook(uintptr_t poser, uintptr_t cam);
void cam_hook_alt(uintptr_t poser, uintptr_t cam);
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
constexpr uintptr_t kGotFsOpen = 0x2473620;
constexpr uintptr_t kGotFsSetSize = 0x2473628;
constexpr uintptr_t kGotFsClose = 0x2473630;
constexpr uintptr_t kGotFsFlush = 0x2473638;
constexpr uintptr_t kGotFsWrite = 0x2473650;
constexpr uintptr_t kGotFsCommit = 0x2474ab8;
constexpr uintptr_t kPltLazyStub = 0x1b7abb0;
constexpr uintptr_t kFindPane = 0x862580;
constexpr uintptr_t kTextAllocShort = 0x86cef8;
constexpr uintptr_t kPartsLayoutVtable = 0x2405de8;
constexpr uintptr_t kChangeStage = 0x14fdd70;
constexpr uintptr_t kResetPlayerPos = 0x3cedd0;
constexpr uintptr_t kDkVtable = 0x238d1a8;
constexpr uintptr_t kDkSlot58Orig = 0x235900;
constexpr uintptr_t kDkSlot60Orig = 0x2f3e4c;
constexpr uintptr_t kSceneInfoGetter = 0x308eb0;
constexpr uintptr_t kFillBananergy = 0x1509ef0;
constexpr uintptr_t kIslandScenarioAfterClear = 0x150dd30;
constexpr uintptr_t kSetGameDataInt = 0x1811028;
constexpr uint32_t kKeyNextScenario = 0x927f5fa6;
constexpr uintptr_t kActorResetPosition = 0x5fbeb0;
constexpr uintptr_t kDkCameraIfaceVtable = 0x238d458;
constexpr uintptr_t kCameraDirectorGetter = 0x45e8d4;
constexpr uintptr_t kGotPoseSetTrans = 0x2470df0;
constexpr uintptr_t kGotPoseUpdateMtx = 0x2470e58;
constexpr uintptr_t kPoseSetTransSimple = 0x18c6524;
constexpr uintptr_t kDkVelocity = 0x404;
constexpr uintptr_t kDkBaseMtx = 0x3a0;
constexpr uintptr_t kDkBaseMtxGetter = 0x1414350;
constexpr uintptr_t kDkRigReset = 0x778a14;
constexpr uintptr_t kLayoutHolderVtable = 0x239f0d8;
constexpr uintptr_t kStuffShopVtable = 0x22e9800;
constexpr uintptr_t kStyleShopVtable = 0x22f9930;
constexpr uintptr_t kStuffItemVtable = 0x22d9f20;
constexpr uintptr_t kStyleItemVtable = 0x22da748;
constexpr uintptr_t kElephantStyleVtable = 0x238caa0;
constexpr uintptr_t kTrunkRebuild = 0x140f14c;
constexpr uintptr_t kLayoutMovement = 0x400c0;
constexpr uintptr_t kBootMenuVtable = 0x22dc070;
constexpr uintptr_t kPauseMenuVtable = 0x22ebe88;
constexpr uintptr_t kNupVtable = 0x22ed220;
constexpr uintptr_t kNupDecided = 0x11b0cc0;
constexpr uintptr_t kIsButton = 0x18a4ba0;
constexpr uintptr_t kDisableButton = 0x463070;
constexpr uintptr_t kSelectButton = 0x606bf0;
constexpr uintptr_t kNupOwned = 0x463030;
constexpr uintptr_t kFitText = 0x5b760c;
constexpr int kNupInfoButton = 10;
constexpr uintptr_t kHealthVtable = 0x2391418;
constexpr uintptr_t kSkillLevel = 0x37eca0;
constexpr uintptr_t kElephantLevelParams = 0x140ea3c;
constexpr uintptr_t kParamInt = 0x13df92c;
constexpr int kBreathSkill = 0x1c;
constexpr uintptr_t kSetIntArray = 0x181115c;
constexpr uint32_t kSkillHash = 0x511eb0de;
constexpr uintptr_t kMakeLookAtCamera = 0x21961c;
constexpr uintptr_t kMakeLookAtCameraAlt = 0x3774c8;
constexpr uintptr_t kPoserVtables[] = {
    0x22a0d10, 0x238b358, 0x2398750, 0x23f4408, 0x241c560, 0x241c750, 0x241ca60, 0x241cc50,
    0x241ce40, 0x241d030, 0x241d220, 0x241d590, 0x241dbe8, 0x241ddd8, 0x241dff8, 0x241e1e8,
    0x241e3d8, 0x241e5c8, 0x241e7b8, 0x241e9a8, 0x241eb98, 0x241ede8, 0x241efd8, 0x241f1c8,
    0x241f3e8, 0x241f658, 0x241f8a8, 0x2420188, 0x2420380, 0x2420578, 0x2420770, 0x24209f8,
    0x2420cc8,
};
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
    {0x14fdde0, 0xb90022c1},
    {0x14fdde4, 0x528bf4c2},
    {0x14fddec, 0x72b24fe2},
    {0x1ecde8, 0x528000a0},
    {0x150dd40, 0xf9400400},
    {0x150dd44, 0x529e8882},
    {0x150dd50, 0x72a08a42},
    {0x1811028, 0x34000822},
    {0x5fbeb0, 0xd503237f},
    {0x22afc4, 0xf9403108},
    {0x778a34, 0xf9403268},
    {0x778a4c, 0x91008102},
    {0x45e8d4, 0xf9406c08},
    {0x45e8d8, 0xf9400900},
    {0x1857fc0, 0xf9401008},
    {0x1857fc4, 0xf9400508},
    {0x1857f3c, 0x91011100},
    {0x1857e7c, 0x9100e100},
    {0x36fca0, 0xb9400c08},
    {0x36fccc, 0xf9400a69},
    {0x36fcd4, 0x3940c2c9},
    {0x36fce0, 0x7100491f},
    {0x36fce4, 0x3940c6c9},
    {0x36fcf4, 0x79003edf},
    {0x5fbed0, 0xf9404909},
    {0x5fbed4, 0xf946f94a},
    {0x5fbf28, 0xf9401d08},
    {0x5fbf2c, 0xf9472d29},
    {0x5fbf50, 0xbd006412},
    {0x5fbf5c, 0xbd005411},
    {0x5fbfdc, 0xbd007400},
    {0x5fbf98, 0xbd004c03},
    {0x5fbfd4, 0xbd004802},
    {0x1414350, 0x910e8000},
    {0x1989c4, 0x910e8001},
    {0x1989c8, 0x91101002},
    {0x778a30, 0xf9413c00},
    {0x778a54, 0xf9412673},
    {0x61c120, 0xb9400808},
    {0x61c13c, 0xf9400100},
    {0x2f3f28, 0xf940b674},
    {0x2055bc, 0x9100a276},
    {0x2055c0, 0x52800182},
    {0x2ea7c, 0xf9407408},
    {0x2ea80, 0xf9403514},
    {0x20b2ec, 0xf9005a78},
    {0x20b334, 0xf9005e78},
    {0x20d208, 0xf9009e60},
    {0x20e8b4, 0xf9009e60},
    {0x20f830, 0xf9004b73},
    {0x20fd68, 0xf9004b93},
    {0x355160, 0xf9409108},
    {0x355164, 0xf9402908},
    {0x355200, 0xb9401d09},
    {0x355204, 0x7100113f},
    {0x35520c, 0xf9401900},
    {0x1437038, 0xf9400008},
    {0x140c9c0, 0xf9401408},
    {0x140f254, 0xb9401008},
    {0x140f260, 0x2941240a},
    {0x140f26c, 0x1a89a7e9},
    {0x140f270, 0x2901a009},
    {0x140f14c, 0xb9402008},
    {0x140f278, 0xb9401000},
    {0x1b7abb0, 0xa9bf7bf0},
    {0x2172d4, 0xf900f279},
    {0x205614, 0xf9009117},
    {0x862580, 0xd503237f},
    {0x862598, 0x9102c000},
    {0x8625bc, 0xf9401694},
    {0x86cef8, 0xf9400008},
    {0x86cf00, 0xf9409d04},
    {0x86cf6c, 0xf940a668},
    {0x86cf74, 0xb9409908},
    {0x6729dc, 0xf9407408},
    {0x6729f0, 0xf9400d13},
    {0x18a4160, 0xf9400c08},
    {0x18a416c, 0xf9400d00},
    {0x18a4174, 0xf9403d08},
    {0x18a417c, 0x39416008},
    {0x86d254, 0x79400028},
    {0x17055b0, 0x79400028},
    {0x1b7abb4, 0x900047d0},
    {0x2f3f2c, 0xb9400a88},
    {0x400c0, 0xd503237f},
    {0x400d8, 0x3944c008},
    {0x449658, 0x3904c008},
    {0x11b0cc0, 0xd503237f},
    {0x11b0ce8, 0x39052009},
    {0x11b0cf4, 0x9120d821},
    {0x11b130c, 0x39452268},
    {0x5b760c, 0xd503237f},
    {0x5b7634, 0x97f19087},
    {0x21b880, 0x910ec421},
    {0x463030, 0xd503237f},
    {0x463048, 0xf9412008},
    {0x463050, 0x39402108},
    {0x672ae0, 0x39424268},
    {0x672afc, 0xf9404660},
    {0x4f0b3c, 0xf9402a89},
    {0x4f0b40, 0x9101228a},
    {0x4f0ba4, 0x385d812b},
    {0x4f0bac, 0xf9400934},
    {0x212604, 0xf9404288},
    {0x212608, 0xf9401908},
    {0x21260c, 0x91002109},
    {0x212610, 0xf9400908},
    {0x21261c, 0xf940090b},
    {0x3ee738, 0xb9004415},
    {0x3ee4b4, 0x52800141},
    {0x467620, 0x52800142},
    {0x462e88, 0xf9009e75},
    {0x462ec0, 0xf900a275},
    {0x18a4ba0, 0xf9400008},
    {0x18a4ba4, 0xf9400d00},
    {0x18a4ba8, 0x17b81696},
    {0x11b0cfc, 0x941bcfa9},
    {0x463070, 0xd503237f},
    {0x463088, 0xf9401914},
    {0x4630a0, 0x2a1f03e1},
    {0x606bf0, 0xf9407408},
    {0x606bf4, 0xf9401900},
    {0x606bf8, 0x14000001},
    {0x11b12a4, 0xaa1403e0},
    {0x246764, 0x39406268},
    {0x246768, 0x35005768},
    {0x247260, 0x52a84808},
    {0x247264, 0xb9009a68},
    {0x236464, 0x94004057},
    {0x355888, 0xf9402915},
    {0x3558bc, 0xbd409aa0},
    {0x406f58, 0xb9415008},
    {0x406f5c, 0x71001d1f},
    {0x40650c, 0x52800741},
    {0x4065fc, 0x94000257},
    {0x406600, 0x37002ca0},
    {0x14120a8, 0x7100e91f},
    {0x14120b0, 0x52803a08},
    {0x140eac4, 0xd503237f},
    {0x140ead4, 0xf9400408},
    {0x140eae8, 0x52800388},
    {0x140eaf4, 0x97bdc06b},
    {0x140eb00, 0x97ffffcf},
    {0x140eb04, 0x97ff438a},
    {0x140eb08, 0xb9400000},
    {0x140ea3c, 0xd503237f},
    {0x140ea4c, 0x7100083f},
    {0x13df92c, 0xd503237f},
    {0x13df93c, 0x39420408},
    {0x13df948, 0x9101c260},
    {0x147db38, 0x97fe43e3},
    {0x147dc98, 0x97b5ba5e},
    {0x37eca0, 0xd503237f},
    {0x150a420, 0x39484008},
    {0x150a444, 0xf9400660},
    {0x150a448, 0x52961bc2},
    {0x150a44c, 0x72aa23c2},
    {0x150a458, 0x940c1b41},
    {0x150a460, 0x39004268},
    {0x181115c, 0x340006e2},
    {0x181117c, 0xf940a008},
    {0x1811284, 0x9400516a},
    {0x37ecc8, 0xf9405c08},
    {0x37eccc, 0xf9401900},
    {0x247618, 0x91014288},
    {0x247624, 0x528000e9},
    {0x247634, 0x9404dd9b},
    {0x22d0cb0, 0x50487861},
    {0x22d0e98, 0x6870656c},
    {0x22d0f30, 0x6e530000},
    {0x21961c, 0xd503237f},
    {0x219634, 0x94060337},
    {0x219644, 0xf9402508},
    {0x21964c, 0xf9405a88},
    {0x219650, 0xf9403108},
    {0x219654, 0x39402d08},
    {0x3774c8, 0xd503237f},
    {0x3774e0, 0x94008b8c},
    {0x39a318, 0xb9004029},
    {0x39a31c, 0xf9001c28},
    {0x39a32c, 0xfd003020},
    {0x39a338, 0xfd003420},
    {0x39a344, 0xfd003820},
    {0x39a3d4, 0x2d0a0022},
    {0x39a3dc, 0xbd005820},
    {0x4d6d68, 0xf9406508},
    {0x4d6d7c, 0xf9406908},
    {0x4d6d80, 0xd63f0100},
    {0x61e108, 0xf000eb88},
    {0x61e10c, 0x91106108},
    {0x61e118, 0xf9001281},
    {0x61de68, 0xbd004e60},
    {0x355e38, 0xbd404e81},
    {0x355e3c, 0x1e213800},
    {0x1412234, 0xf9409008},
    {0x1412238, 0xf9401913},
    {0x141226c, 0xbd404e61},
    {0x1509efc, 0x91014008},
    {0x1515198, 0xbd40e001},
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

uintptr_t g_main;
bool g_version_ok;
uintptr_t g_holder;
char g_stage[96];

constexpr int kSlots = 5;
struct Slot { Vec3 pos; bool valid; char stage[96]; };
Slot g_slots[kSlots];
int g_slot;

struct Fly { volatile bool on; uintptr_t dk; Vec3 pos; Vec3 base_off; bool base_ok; } g_fly;
volatile int g_fly_req;
volatile float g_fly_lx, g_fly_ly, g_fly_vert;
volatile bool g_fly_fast;
volatile bool g_freecam;
volatile float g_fc_lx, g_fc_ly, g_fc_rx, g_fc_ry, g_fc_vert;
volatile bool g_fc_fast, g_fc_exit;
constexpr int kMaxSensors = 64;
uintptr_t g_fly_sensors[kMaxSensors];
int g_fly_sensor_count;

struct Restore {
    bool active;
    int phase, frames, quiet;
    uint64_t last_calls, calls_at_resume, last_tick;
    uintptr_t old_dk;
    Vec3 pos;
} g_restore;


NpadFn g_real_npad[5];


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

bool writable(uintptr_t a);
void write_ptr(uintptr_t a, uintptr_t v);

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

void force_real_island() {
    uintptr_t next = rd<uintptr_t>(g_holder + 0x20);
    if (!next || !readable(next + 0x20, 4) || rd<int32_t>(next + 0x20) != 5) return;
    int s = reinterpret_cast<int (*)(uintptr_t)>(g_main + game::kIslandScenarioAfterClear)(g_holder);
    if (s != 1 && s != 2) s = 1;
    *reinterpret_cast<volatile int32_t*>(next + 0x20) = s;
    uintptr_t gd = rd<uintptr_t>(g_holder + 0x8);
    if (gd) reinterpret_cast<void (*)(uintptr_t, int, uint32_t)>(g_main + game::kSetGameDataInt)(gd, s, game::kKeyNextScenario);
}

bool change_stage(const char* stage) {
    if (!g_holder) return false;
    reinterpret_cast<ChangeStageFn>(g_main + game::kChangeStage)(g_holder, stage, "");
    if (str_eq(stage, "IslandLevelStage")) force_real_island();
    return true;
}

int layer_prefix(const char* st, int& len) {
    int best = -1;
    len = 0;
    for (int i = 0; i < game::kLayerCount; i++) {
        const char* L = game::kLayers[i];
        int n = 0;
        while (L[n] && !(L[n] == 'L' && L[n + 1] == 'e' && L[n + 2] == 'v')) n++;
        int k = 0;
        while (k < n && st[k] == L[k]) k++;
        if (k == n && n > len && st[n] >= 'A' && st[n] <= 'Z') {
            best = i;
            len = n;
        }
    }
    return best;
}

int g_last_layer = -1;

int layer_of(const char* st) {
    if (!st) return -1;
    for (int i = 0; i < game::kLayerCount; i++)
        if (str_eq(st, game::kLayers[i])) return g_last_layer = i;
    int len;
    int i = layer_prefix(st, len);
    if (i >= 0) g_last_layer = i;
    return i;
}

bool sinkhole_name(const char* st) {
    if (!st) return false;
    const char* p = "Interval";
    while (*p && *st == *p) { p++; st++; }
    return !*p;
}

bool in_sinkhole() {
    uintptr_t dk = current_dk();
    if (!dk) return false;
    uintptr_t si = rd<uintptr_t>(dk + 0x108);
    if (!readable(si, 0x70)) return false;
    uintptr_t h = rd<uintptr_t>(si + 0x68);
    if (!readable(h, 0x18) || rd<uint32_t>(h + 0x8) <= 0x3a) return false;
    uintptr_t objs = rd<uintptr_t>(h + 0x10);
    if (!readable(objs + 0x3a * 8, 8)) return false;
    uintptr_t state = rd<uintptr_t>(objs + 0x3a * 8);
    return readable(state, 0x158) && in_main(rd<uintptr_t>(state)) && rd<int32_t>(state + 0x150) == 7;
}

float fsqrt(float v) { float r; asm("fsqrt %s0, %s1" : "=w"(r) : "w"(v)); return r; }

bool camera_dir(uintptr_t dk, float& fx, float& fz) {
    if (rd<uintptr_t>(dk + 0x30) != g_main + game::kDkCameraIfaceVtable) return false;
    if (rd<uintptr_t>(g_main + game::kDkCameraIfaceVtable + 0x20) != g_main + game::kCameraDirectorGetter) return false;
    uintptr_t si = rd<uintptr_t>(dk + 0x108);
    if (!readable(si + 0x10, 8)) return false;
    uintptr_t dir = rd<uintptr_t>(si + 0x10);
    if (!readable(dir + 0x20, 8)) return false;
    uintptr_t sci = rd<uintptr_t>(dir + 0x20);
    if (!readable(sci + 0x8, 8)) return false;
    uintptr_t views = rd<uintptr_t>(sci + 0x8);
    if (!readable(views, 8)) return false;
    uintptr_t view = rd<uintptr_t>(views);
    if (!readable(view + 0x8, 8)) return false;
    uintptr_t cam = rd<uintptr_t>(view + 0x8);
    if (!readable(cam + 0x38, 0x18)) return false;
    Vec3 p = rdv(cam + 0x38), a = rdv(cam + 0x44);
    float dx = a.x - p.x, dz = a.z - p.z;
    float h = fsqrt(dx * dx + dz * dz);
    if (!(h > 0.0001f)) return false;
    fx = dx / h;
    fz = dz / h;
    return true;
}

void fly_sensors_off(uintptr_t dk) {
    g_fly_sensor_count = 0;
    uintptr_t k = rd<uintptr_t>(dk + 0xa8);
    if (!readable(k, 0x18)) return;
    int n = rd<int32_t>(k + 0xc);
    uintptr_t arr = rd<uintptr_t>(k + 0x10);
    if (n <= 0 || n > kMaxSensors || !readable(arr, n * 8)) return;
    for (int i = 0; i < n; i++) {
        uintptr_t sn = rd<uintptr_t>(arr + i * 8);
        if (!readable(sn, 0x38)) continue;
        if (rd<int32_t>(sn + 0x8) == 0x12 || rd<uint8_t>(sn + 0x31)) continue;
        if (!rd<uint8_t>(sn + 0x30)) continue;
        *reinterpret_cast<volatile uint8_t*>(sn + 0x30) = 0;
        *reinterpret_cast<volatile uint16_t*>(sn + 0x1e) = 0;
        g_fly_sensors[g_fly_sensor_count++] = sn;
    }
}

void fly_sensors_on() {
    for (int i = 0; i < g_fly_sensor_count; i++) {
        uintptr_t sn = g_fly_sensors[i];
        if (!readable(sn, 0x38)) continue;
        *reinterpret_cast<volatile uint16_t*>(sn + 0x1e) = 0;
        *reinterpret_cast<volatile uint8_t*>(sn + 0x30) = 1;
    }
    g_fly_sensor_count = 0;
}

void set_pose(uintptr_t actor, uintptr_t pose, const Vec3& p) {
    uintptr_t vt = rd<uintptr_t>(pose);
    uintptr_t f90 = rd<uintptr_t>(vt + 0x90);
    auto* f = reinterpret_cast<volatile float*>(pose);
    if (f90 == g_main + game::kPoseSetTransSimple) {
        f[2] = p.x; f[3] = p.y; f[4] = p.z;
        return;
    }
    if (f90 != rd<uintptr_t>(g_main + game::kGotPoseSetTrans) ||
        rd<uintptr_t>(vt + 0x38) != rd<uintptr_t>(g_main + game::kGotPoseUpdateMtx) ||
        !readable(pose, 0x78)) {
        reinterpret_cast<ResetPositionFn>(g_main + game::kActorResetPosition)(actor, &p);
        return;
    }
    f[2] = p.x; f[3] = p.y; f[4] = p.z;
    float x = f[8], y = f[9], z = f[10], w = f[11];
    f[18] = 1.0f - 2.0f * (y * y + z * z);
    f[19] = 2.0f * (x * y - z * w);
    f[20] = 2.0f * (x * z + y * w);
    f[21] = p.x;
    f[22] = 2.0f * (x * y + z * w);
    f[23] = 1.0f - 2.0f * (x * x + z * z);
    f[24] = 2.0f * (y * z - x * w);
    f[25] = p.y;
    f[26] = 2.0f * (x * z - y * w);
    f[27] = 2.0f * (y * z + x * w);
    f[28] = 1.0f - 2.0f * (x * x + y * y);
    f[29] = p.z;
}

void quat_rot(const volatile float* q, float m[9]) {
    float x = q[0], y = q[1], z = q[2], w = q[3];
    m[0] = 1.0f - 2.0f * (y * y + z * z); m[1] = 2.0f * (x * y - z * w); m[2] = 2.0f * (x * z + y * w);
    m[3] = 2.0f * (x * y + z * w); m[4] = 1.0f - 2.0f * (x * x + z * z); m[5] = 2.0f * (y * z - x * w);
    m[6] = 2.0f * (x * z - y * w); m[7] = 2.0f * (y * z + x * w); m[8] = 1.0f - 2.0f * (x * x + y * y);
}

bool base_mtx_ok(uintptr_t dk) {
    uintptr_t vt = rd<uintptr_t>(dk);
    return in_main(vt) && rd<uintptr_t>(vt + 0xa8) == g_main + game::kDkBaseMtxGetter &&
           readable(dk + game::kDkBaseMtx, 0x30);
}

void capture_base_offset(uintptr_t dk, uintptr_t pose) {
    g_fly.base_ok = base_mtx_ok(dk);
    g_fly.base_off = {0.0f, 0.0f, 0.0f};
    if (!g_fly.base_ok) return;
    auto* b = reinterpret_cast<volatile const float*>(dk + game::kDkBaseMtx);
    Vec3 t = rdv(pose + 0x8);
    float dx = b[3] - t.x, dy = b[7] - t.y, dz = b[11] - t.z;
    if (dx * dx + dy * dy + dz * dz > 4.0f) return;
    float m[9];
    quat_rot(reinterpret_cast<volatile const float*>(pose + 0x20), m);
    g_fly.base_off = {m[0] * dx + m[3] * dy + m[6] * dz, m[1] * dx + m[4] * dy + m[7] * dz, m[2] * dx + m[5] * dy + m[8] * dz};
}

void set_base_mtx(uintptr_t dk, uintptr_t pose) {
    if (!g_fly.base_ok) return;
    float m[9];
    quat_rot(reinterpret_cast<volatile const float*>(pose + 0x20), m);
    const Vec3& o = g_fly.base_off;
    auto* b = reinterpret_cast<volatile float*>(dk + game::kDkBaseMtx);
    b[0] = m[0]; b[1] = m[1]; b[2] = m[2];  b[3] = g_fly.pos.x + m[0] * o.x + m[1] * o.y + m[2] * o.z;
    b[4] = m[3]; b[5] = m[4]; b[6] = m[5];  b[7] = g_fly.pos.y + m[3] * o.x + m[4] * o.y + m[5] * o.z;
    b[8] = m[6]; b[9] = m[7]; b[10] = m[8]; b[11] = g_fly.pos.z + m[6] * o.x + m[7] * o.y + m[8] * o.z;
}

constexpr int kMaxModels = 4;
struct Model { uintptr_t a; Vec3 off; };
Model g_models[kMaxModels];
int g_model_count;
uintptr_t g_model_vt;
volatile bool g_in_fix;

uintptr_t holder_pick(uintptr_t h) {
    if (!h || !readable(h, 0x30)) return 0;
    uint32_t mode = rd<uint32_t>(h + 0x8);
    if (mode == 0) {
        uintptr_t arr = rd<uintptr_t>(h + 0x10);
        int i = rd<uint8_t>(h + 0xc) == 0 ? 1 : 0;
        return readable(arr, 0x10) ? rd<uintptr_t>(arr + i * 8) : 0;
    }
    if (mode != 1) return 0;
    uintptr_t l = rd<uintptr_t>(h + 0x18);
    int32_t i = rd<int32_t>(h + 0x28);
    if (!readable(l, 0x20) || i < 0 || static_cast<uint32_t>(i) >= rd<uint32_t>(l + 0x10)) return 0;
    uintptr_t arr = rd<uintptr_t>(l + 0x18);
    return readable(arr + i * 8, 8) ? rd<uintptr_t>(arr + i * 8) : 0;
}

bool model_ok(uintptr_t a, uintptr_t dk) {
    if (!a || a == dk || !readable(a, 0x100) || !in_main(rd<uintptr_t>(a))) return false;
    uintptr_t p = rd<uintptr_t>(a + 0x60);
    return readable(p, 0x14) && in_main(rd<uintptr_t>(p));
}

int collect_models(uintptr_t dk, uintptr_t out[kMaxModels]) {
    if (!readable(dk, 0x440)) return 0;
    uintptr_t hs[kMaxModels] = {};
    uintptr_t h = rd<uintptr_t>(dk + 0x120);
    if (readable(h, 0x40)) hs[0] = rd<uintptr_t>(h + 0x38);
    hs[1] = rd<uintptr_t>(dk + 0x168);
    h = rd<uintptr_t>(dk + 0x128);
    if (readable(h, 0x110)) hs[2] = rd<uintptr_t>(h + 0x108);
    h = rd<uintptr_t>(dk + 0x188);
    if (readable(h, 0x10)) hs[3] = rd<uintptr_t>(h + 0x8);
    int n = 0;
    for (int i = 0; i < kMaxModels; i++) {
        uintptr_t m = holder_pick(hs[i]);
        if (!model_ok(m, dk)) continue;
        bool dup = false;
        for (int j = 0; j < n; j++) dup |= out[j] == m;
        if (!dup) out[n++] = m;
    }
    return n;
}

void track_models(uintptr_t dk) {
    uintptr_t ms[kMaxModels];
    int n = collect_models(dk, ms);
    Vec3 d;
    if (!actor_trans(dk, d)) n = 0;
    for (int i = 0; i < n; i++) {
        Vec3 t = rdv(rd<uintptr_t>(ms[i] + 0x60) + 0x8);
        Vec3 o = {t.x - d.x, t.y - d.y, t.z - d.z};
        if (o.x * o.x + o.z * o.z > 0.25f) { o.x = 0.0f; o.z = 0.0f; }
        if (o.y > 3.0f || o.y < -3.0f) o.y = 0.0f;
        g_models[i] = {ms[i], o};
    }
    g_model_count = n;
}

int model_index(uintptr_t a) {
    for (int i = 0; i < g_model_count; i++)
        if (g_models[i].a == a) return i;
    return -1;
}

bool model_target(int i, Vec3& t) {
    if (!model_ok(g_models[i].a, g_fly.dk)) return false;
    const Vec3& o = g_models[i].off;
    t = {g_fly.pos.x + o.x, g_fly.pos.y + o.y, g_fly.pos.z + o.z};
    Vec3 c = rdv(rd<uintptr_t>(g_models[i].a + 0x60) + 0x8);
    float dx = c.x - t.x, dy = c.y - t.y, dz = c.z - t.z;
    return dx * dx + dy * dy + dz * dz > 0.0001f;
}

bool pose_fast(uintptr_t pose) {
    if (!readable(pose, 0x78) || !in_main(rd<uintptr_t>(pose))) return false;
    uintptr_t vt = rd<uintptr_t>(pose);
    uintptr_t f90 = rd<uintptr_t>(vt + 0x90);
    return f90 == g_main + game::kPoseSetTransSimple ||
           (f90 == rd<uintptr_t>(g_main + game::kGotPoseSetTrans) &&
            rd<uintptr_t>(vt + 0x38) == rd<uintptr_t>(g_main + game::kGotPoseUpdateMtx));
}

void fix_models() {
    for (int i = 0; i < g_model_count; i++) {
        Vec3 t;
        if (!model_target(i, t)) continue;
        g_in_fix = true;
        reinterpret_cast<ResetPositionFn>(g_main + game::kActorResetPosition)(g_models[i].a, &t);
        g_in_fix = false;
    }
}

void hook_model_class() {
    if (g_model_vt || !g_model_count) return;
    uintptr_t vt = rd<uintptr_t>(g_models[0].a);
    uintptr_t slot = vt + 0x60;
    if (!in_main(vt) || vt == g_main + game::kDkVtable || !readable(slot, 8) || !writable(slot)) return;
    uintptr_t f = rd<uintptr_t>(slot);
    if (!in_main(f)) return;
    g_model_orig_60 = f;
    g_model_vt = vt;
    write_ptr(slot, reinterpret_cast<uintptr_t>(model_vt_thunk_60));
}

void clear_velocity(uintptr_t dk) {
    if (!readable(dk + game::kDkVelocity, 12)) return;
    auto* v = reinterpret_cast<volatile float*>(dk + game::kDkVelocity);
    v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f;
}

void fly_cancel() {
    if (g_fly.on && is_dk(g_fly.dk)) fly_sensors_on();
    g_fly_sensor_count = 0;
    g_fly.on = false;
    g_fly_req = 0;
}

bool fly_tick(uintptr_t self) {
    int req = g_fly_req;
    if (req) {
        g_fly_req = 0;
        if (req == 1 && !g_fly.on) {
            Vec3 p;
            if (actor_trans(self, p)) {
                g_fly.pos = p;
                g_fly.dk = self;
                uintptr_t pz = rd<uintptr_t>(self + 0x60);
                if (readable(pz, 0x30)) capture_base_offset(self, pz);
                else g_fly.base_ok = false;
                clear_velocity(self);
                fly_sensors_off(self);
                g_fly.on = true;
            }
        } else if (req == 2 && g_fly.on) {
            g_fly.on = false;
            if (self == g_fly.dk) {
                clear_velocity(self);
                reinterpret_cast<ResetPositionFn>(g_main + game::kResetPlayerPos)(self, &g_fly.pos);
                fly_sensors_on();
            }
            g_fly_sensor_count = 0;
            return false;
        }
    }
    if (!g_fly.on) return false;
    if (self != g_fly.dk) { g_fly.on = false; g_fly_sensor_count = 0; return false; }
    uintptr_t pose = rd<uintptr_t>(self + 0x60);
    if (!readable(pose, 0x30) || !in_main(rd<uintptr_t>(pose))) { g_fly.on = false; return false; }

    float lx = g_fly_lx, ly = g_fly_ly, vert = g_fly_vert;
    float boost = g_fly_fast ? 4.0f : 1.0f;
    auto* q = reinterpret_cast<volatile float*>(pose + 0x20);
    if (lx != 0.0f || ly != 0.0f) {
        float fx, fz;
        if (!camera_dir(self, fx, fz)) {
            float x = q[0], y = q[1], z = q[2], w = q[3];
            fx = 2.0f * (x * z + w * y);
            fz = 1.0f - 2.0f * (x * x + y * y);
            float h = fsqrt(fx * fx + fz * fz);
            if (h > 0.0001f) { fx /= h; fz /= h; } else { fx = 0.0f; fz = 1.0f; }
        }
        float mx = -fz * lx + fx * ly;
        float mz = fx * lx + fz * ly;
        float len = fsqrt(mx * mx + mz * mz);
        if (len > 0.0001f) {
            float speed = (len > 1.0f ? 1.0f : len) * 0.35f * boost;
            float dx = mx / len, dz = mz / len;
            g_fly.pos.x += dx * speed;
            g_fly.pos.z += dz * speed;
            float qy = dx, qw = 1.0f + dz;
            float n = fsqrt(qy * qy + qw * qw);
            if (n > 0.0001f) { qy /= n; qw /= n; } else { qy = 1.0f; qw = 0.0f; }
            q[0] = 0.0f; q[1] = qy; q[2] = 0.0f; q[3] = qw;
        }
    }
    g_fly.pos.y += vert * 0.25f * boost;
    clear_velocity(self);
    reinterpret_cast<ResetPositionFn>(g_main + game::kActorResetPosition)(self, &g_fly.pos);
    return true;
}

enum Action { kMenu, kSave, kLoad, kReset, kNextLayer, kPrevLayer, kResetToSaved, kNextSlot, kPrevSlot, kFly, kFlyKey, kShops, kTrunk, kNoSave, kDiscDupe, kHealth, kBananza, kBreath, kFreecam };

volatile bool g_free_shops = true;
volatile bool g_shops_dirty = true;
volatile bool g_trunk_inf;
volatile bool g_inf_health;
volatile bool g_inf_bananza;
volatile bool g_inf_breath;
volatile bool g_no_save;
volatile bool g_disc_dupe;
volatile bool g_menu_req;
volatile bool g_menu_open;
volatile bool g_fly_key = true;
char16_t g_toast[48];
volatile int g_toast_frames;

void toast(const char16_t* a, int num = 0, const char16_t* b = u"") {
    int n = 0;
    while (*a && n < 40) g_toast[n++] = *a++;
    if (num > 0) {
        if (num >= 10) g_toast[n++] = char16_t(u'0' + num / 10);
        g_toast[n++] = char16_t(u'0' + num % 10);
    }
    while (*b && n < 46) g_toast[n++] = *b++;
    g_toast[n] = 0;
    g_toast_frames = 90;
}
volatile uint64_t g_menu_edges;
volatile uint64_t g_dupe_edges;
volatile uint64_t g_info_edges;
volatile uint64_t g_info_seen;

struct DupeTimer { bool counting; uint32_t frames; int start; };
DupeTimer g_dupe;
struct DupeStart { uint64_t button; const char16_t* name; uint32_t perfect_min, perfect_max; };
constexpr uint32_t kDupeTimeout = 120;

void verdict_toast(uint32_t frames, const DupeStart& st) {
    char16_t* o = g_toast;
    auto num = [&](uint32_t v) {
        char16_t t[6];
        int k = 0;
        do { t[k++] = char16_t(u'0' + v % 10); v /= 10; } while (v && k < 5);
        while (k) *o++ = t[--k];
    };
    auto str = [&](const char16_t* s) { while (*s) *o++ = *s++; };
    if (frames >= st.perfect_min && frames <= st.perfect_max) {
        str(u"Perfect ");
    } else {
        uint32_t off = frames < st.perfect_min ? st.perfect_min - frames : frames - st.perfect_max;
        num(off);
        str(off == 1 ? u" frame " : u" frames ");
        str(frames < st.perfect_min ? u"early " : u"late ");
    }
    str(st.name);
    str(u" (");
    num(frames);
    str(u")");
    *o = 0;
    g_toast_frames = 90;
}

void run_action(int a) {
    refresh_scene_from_dk();
    bool ok = false;
    Slot& sl = g_slots[g_slot];
    if ((a == kReset || a == kNextLayer || a == kPrevLayer || a == kResetToSaved) &&
        (in_sinkhole() || sinkhole_name(current_stage()) || (a == kResetToSaved && sinkhole_name(sl.stage)))) {
        toast(u"Can't do that in a sinkhole");
        return;
    }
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
        if (g_fly.on) { g_fly.pos = sl.pos; ok = true; break; }
        reinterpret_cast<ResetPositionFn>(g_main + game::kResetPlayerPos)(dk, &sl.pos);
        ok = true;
        break;
    }
    case kReset: {
        const char* st = current_stage();
        if (!st) break;
        char name[96];
        copy_str(name, sizeof(name), st);
        fly_cancel();
        ok = change_stage(name);
        break;
    }
    case kNextLayer:
    case kPrevLayer: {
        const char* st = current_stage();
        int cur = layer_of(st);
        if (cur < 0) cur = g_last_layer;
        int next = cur < 0 ? -1 : cur + (a == kNextLayer ? 1 : -1);
        if (next < 0 || next >= game::kLayerCount) break;
        fly_cancel();
        ok = change_stage(game::kLayers[next]);
        break;
    }
    case kResetToSaved: {
        if (!sl.valid) break;
        const char* st = sl.stage[0] ? sl.stage : current_stage();
        if (!st) break;
        char name[96];
        copy_str(name, sizeof(name), st);
        fly_cancel();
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
    case kFly:
        if (!current_dk()) break;
        g_fly_req = g_fly.on ? 2 : 1;
        return;
    case kFlyKey:
        g_fly_key = !g_fly_key;
        if (!g_fly_key && g_fly.on) g_fly_req = 2;
        return;
    case kShops:
        g_free_shops = !g_free_shops;
        g_shops_dirty = true;
        return;
    case kMenu:
        g_menu_req = true;
        return;
    case kDiscDupe:
        g_disc_dupe = !g_disc_dupe;
        g_dupe = {false, 0, 0};
        return;
    case kNoSave:
        g_no_save = !g_no_save;
        return;
    case kTrunk:
        g_trunk_inf = !g_trunk_inf;
        return;
    case kHealth:
        g_inf_health = !g_inf_health;
        return;
    case kBananza:
        g_inf_bananza = !g_inf_bananza;
        return;
    case kBreath:
        g_inf_breath = !g_inf_breath;
        return;
    case kFreecam:
        g_freecam = !g_freecam;
        if (g_freecam) g_menu_open = false;
        return;
    case kNextSlot:
    case kPrevSlot:
        g_slot = (g_slot + (a == kNextSlot ? 1 : kSlots - 1)) % kSlots;
        toast(u"Slot ", g_slot + 1);
        return;
    }
    if (!ok) toast(u"Can't do that here");
    else if (a == kSave) toast(u"Saved to slot ", g_slot + 1);
}

void restore_tick() {
    if (!g_restore.active) return;
    uint64_t calls = g_dk_calls;
    bool running = calls != g_restore.last_calls;
    g_restore.last_calls = calls;
    if (++g_restore.frames > 60 * 30) {
        g_restore.active = false;
        toast(u"Can't do that here");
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
    if (!dk) { toast(u"Can't do that here"); return; }
    reinterpret_cast<ResetPositionFn>(g_main + game::kResetPlayerPos)(dk, &g_restore.pos);
}

enum : uint64_t {
    kA = 1ull << 0, kB = 1ull << 1, kX = 1ull << 2, kLS = 1ull << 4, kY = 1ull << 3, kRS = 1ull << 5, kL = 1ull << 6, kR = 1ull << 7,
    kZL = 1ull << 8, kZR = 1ull << 9, kPlus = 1ull << 10, kMinus = 1ull << 11,
    kLeft = 1ull << 12, kUp = 1ull << 13, kRight = 1ull << 14, kDown = 1ull << 15,
};
constexpr uint64_t kModifier = kRS;
constexpr uint64_t kComboButtons = kLeft | kUp | kRight | kDown | kMinus | kA | kZL | kZR | kLS;
constexpr uint64_t kMenuButtons = kLeft | kUp | kRight | kDown | kA | kB | kY;
constexpr uint64_t kFlyButtons = kZL | kZR | kR;
constexpr int kStateSize = 0x28;

uint64_t g_prev[5][2];
volatile bool g_fly_live;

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
        static uint64_t s_prev_btn;
        uint64_t edges = btn & ~s_prev_btn;
        s_prev_btn = btn;
        uint64_t dupe = held ? 0 : edges & (kA | kB | kX | kY | kR);
        if (dupe && !g_freecam && !g_menu_open) __atomic_fetch_or(&g_dupe_edges, dupe, __ATOMIC_RELAXED);
        restore_tick();
        static uint64_t s_calls, s_calls_tick;
        uint64_t now = ticks();
        if (g_dk_calls != s_calls) { s_calls = g_dk_calls; s_calls_tick = now; }
        g_fly_live = now - s_calls_tick < tick_freq() / 10;
        if (g_menu_open && !held && g_fly_live && (edges & kMenuButtons))
            __atomic_fetch_or(&g_menu_edges, edges & kMenuButtons, __ATOMIC_RELAXED);
        if (!held && g_fly_live && g_version_ok && (edges & kLS)) g_menu_req = true;
        static bool s_tap, s_tap_spoiled;
        static uint64_t s_tap_start;
        if (g_fly_key && g_version_ok && g_fly_live && !held && !g_menu_open && !g_freecam) {
            if (edges & kL) { s_tap = true; s_tap_spoiled = false; s_tap_start = now; }
            if (s_tap && !g_fly.on && (btn & (kR | kZL))) s_tap_spoiled = true;
            if (s_tap && !(btn & kL)) {
                s_tap = false;
                if (!s_tap_spoiled && now - s_tap_start < tick_freq() / 4) run_action(kFly);
            }
        } else {
            s_tap = false;
        }
        if (!held && (edges & (kLeft | kRight)) && now - g_info_seen < tick_freq() / 5)
            __atomic_fetch_or(&g_info_edges, edges & (kLeft | kRight), __ATOMIC_RELAXED);
        if (g_freecam && !held && g_fly_live && !g_menu_open) {
            auto axis = [&](int off) {
                float v = static_cast<float>(*reinterpret_cast<int32_t*>(base + off)) / 32767.0f;
                return (v > 0.15f || v < -0.15f) ? v : 0.0f;
            };
            g_fc_lx = axis(0x10); g_fc_ly = axis(0x14);
            g_fc_rx = axis(0x18); g_fc_ry = axis(0x1c);
            g_fc_vert = ((btn & kZR) ? 1.0f : 0.0f) - ((btn & kZL) ? 1.0f : 0.0f);
            g_fc_fast = (btn & kR) != 0;
            if (edges & kB) g_fc_exit = true;
        } else {
            g_fc_lx = 0.0f; g_fc_ly = 0.0f; g_fc_rx = 0.0f; g_fc_ry = 0.0f; g_fc_vert = 0.0f; g_fc_fast = false;
        }
        if (g_fly.on && !held && g_fly_live && !g_freecam) {
            float sx = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x10)) / 32767.0f;
            float sy = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x14)) / 32767.0f;
            g_fly_lx = (sx > 0.15f || sx < -0.15f) ? sx : 0.0f;
            g_fly_ly = (sy > 0.15f || sy < -0.15f) ? sy : 0.0f;
            g_fly_vert = ((btn & kZR) ? 1.0f : 0.0f) - ((btn & kZL) ? 1.0f : 0.0f);
            g_fly_fast = (btn & kR) != 0;
        } else {
            g_fly_lx = 0.0f; g_fly_ly = 0.0f; g_fly_vert = 0.0f; g_fly_fast = false;
        }
    }
    uint64_t prev = g_prev[style][slot];
    g_prev[style][slot] = btn;
    if (count > 16) count = 16;
    if (g_fly.on && !held && g_fly_live)
        for (int i = 0; i < count; i++)
            *reinterpret_cast<uint64_t*>(base + i * kStateSize + 8) &= ~kFlyButtons;
    static uint64_t s_menu_hold[5][2];
    uint64_t& menu_hold = s_menu_hold[style][slot];
    bool menu_live = g_menu_open && !held && g_fly_live;
    if (menu_live) menu_hold = btn & kMenuButtons;
    else menu_hold &= btn;
    uint64_t menu_mask = (menu_live ? kMenuButtons : 0) | menu_hold | (g_version_ok && g_fly_live ? kLS : 0);
    if (menu_mask)
        for (int i = 0; i < count; i++)
            *reinterpret_cast<uint64_t*>(base + i * kStateSize + 8) &= ~menu_mask;
    bool cam_live = g_freecam && g_version_ok && g_fly_live && !g_menu_open;
    static uint64_t s_cam_hold[5][2];
    uint64_t& cam_hold = s_cam_hold[style][slot];
    if (cam_live) cam_hold = btn & ~kPlus;
    else cam_hold &= btn;
    for (int i = 0; i < count; i++) {
        uint8_t* st = base + i * kStateSize;
        if (cam_live) {
            *reinterpret_cast<uint64_t*>(st + 8) &= kPlus;
            for (int k = 0x10; k < 0x20; k += 4) *reinterpret_cast<int32_t*>(st + k) = 0;
        } else if (cam_hold) {
            *reinterpret_cast<uint64_t*>(st + 8) &= ~cam_hold;
        }
    }

    static bool s_hold[5][2], s_used[5][2];
    static int s_inject[5][2];
    if (!held) {
        if (s_hold[style][slot]) {
            s_hold[style][slot] = false;
            if (!s_used[style][slot]) s_inject[style][slot] = 3;
        }
        if (s_inject[style][slot] > 0) {
            s_inject[style][slot]--;
            if (!cam_live) *reinterpret_cast<uint64_t*>(base + 8) |= kModifier;
        }
        return;
    }
    if (!s_hold[style][slot]) { s_hold[style][slot] = true; s_used[style][slot] = false; }
    uint64_t combo = kComboButtons;
    for (int i = 0; i < count; i++)
        *reinterpret_cast<uint64_t*>(base + i * kStateSize + 8) &= ~(combo | kModifier);

    uint64_t pressed = btn & ~prev & combo;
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
    if (pressed & kLS)    run_action(kMenu);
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

constexpr int kSaveHandles = 16;
uintptr_t g_save_handles[kSaveHandles];
bool g_save_blocked[kSaveHandles];

bool blocked_handle(uintptr_t h) {
    if (!h) return false;
    for (int i = 0; i < kSaveHandles; i++)
        if (g_save_handles[i] == h) return g_save_blocked[i];
    return false;
}

bool on_save_drive(const char* p) {
    return p && p[0] == 's' && p[1] == 'a' && p[2] == 'v' && p[3] == 'e' && p[4] == ':';
}

uint32_t hook_fs_open(uintptr_t* out, const char* path, int mode) {
    uint32_t r = sdk_fs_open(out, path, mode);
    if (r == 0 && out && on_save_drive(path) && (mode & 2)) {
        for (int i = 0; i < kSaveHandles; i++)
            if (!g_save_handles[i]) { g_save_handles[i] = *out; g_save_blocked[i] = g_no_save; break; }
    }
    return r;
}

void hook_fs_close(uintptr_t h) {
    for (uintptr_t& v : g_save_handles)
        if (v == h) v = 0;
    sdk_fs_close(h);
}

uint32_t hook_fs_write(uintptr_t h, int64_t off, const void* buf, size_t size, const void* opt) {
    if (blocked_handle(h)) return 0;
    return sdk_fs_write(h, off, buf, size, opt);
}

uint32_t hook_fs_set_size(uintptr_t h, int64_t size) {
    if (blocked_handle(h)) return 0;
    return sdk_fs_set_size(h, size);
}

uint32_t hook_fs_flush(uintptr_t h) {
    if (blocked_handle(h)) return 0;
    return sdk_fs_flush(h);
}

uint32_t hook_fs_commit(const char* mount) {
    if (g_no_save && mount && mount[0] == 's' && mount[1] == 'a' && mount[2] == 'v' && mount[3] == 'e' && !mount[4]) return 0;
    return sdk_fs_commit(mount);
}

void patch_got(uintptr_t off, uintptr_t expect, uintptr_t hook) {
    uintptr_t slot = g_main + off;
    uintptr_t cur = rd<uintptr_t>(slot);
    if (!expect || !writable(slot) || (cur != expect && cur != g_main + game::kPltLazyStub)) return;
    write_ptr(slot, hook);
}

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

void patch_class_slot(uintptr_t table, uintptr_t slot_off, uintptr_t expect_off, uintptr_t fn) {
    uintptr_t slot = g_main + table + slot_off;
    if (!writable(slot) || rd<uintptr_t>(slot) != g_main + expect_off) return;
    write_ptr(slot, fn);
}

void install() {
    patch_vtable_slot(0x58, game::kDkSlot58Orig, g_dk_orig_58, dk_vt_thunk_58);
    patch_vtable_slot(0x60, game::kDkSlot60Orig, g_dk_orig_60, dk_vt_thunk_60);

    patch_class_slot(game::kPauseMenuVtable, 0x30, game::kLayoutMovement, reinterpret_cast<uintptr_t>(&menu_movement_hook));
    patch_class_slot(game::kBootMenuVtable, 0x30, game::kLayoutMovement, reinterpret_cast<uintptr_t>(&menu_movement_hook));
    patch_class_slot(game::kNupVtable, 0x30, game::kLayoutMovement, reinterpret_cast<uintptr_t>(&nup_movement_hook));
    patch_class_slot(game::kNupVtable, 0xd0, game::kNupDecided, reinterpret_cast<uintptr_t>(&nup_decided_hook));
    for (uintptr_t vt : game::kPoserVtables) {
        patch_class_slot(vt, 0xd0, game::kMakeLookAtCamera, reinterpret_cast<uintptr_t>(&cam_hook));
        patch_class_slot(vt, 0xd0, game::kMakeLookAtCameraAlt, reinterpret_cast<uintptr_t>(&cam_hook_alt));
    }

    NpadFn volatile real[5] = {&sdk_npad_dual, &sdk_npad_fullkey, &sdk_npad_left, &sdk_npad_right, &sdk_npad_handheld};
    for (int i = 0; i < 5; i++) {
        g_real_npad[i] = real[i];
        uintptr_t slot = g_main + game::kGotNpad[i];
        if (g_real_npad[i] && writable(slot)) write_ptr(slot, reinterpret_cast<uintptr_t>(kNpadHooks[i]));
    }

    uintptr_t volatile fs[6] = {
        reinterpret_cast<uintptr_t>(&sdk_fs_open), reinterpret_cast<uintptr_t>(&sdk_fs_set_size),
        reinterpret_cast<uintptr_t>(&sdk_fs_close), reinterpret_cast<uintptr_t>(&sdk_fs_flush),
        reinterpret_cast<uintptr_t>(&sdk_fs_write), reinterpret_cast<uintptr_t>(&sdk_fs_commit)};
    patch_got(game::kGotFsOpen, fs[0], reinterpret_cast<uintptr_t>(&hook_fs_open));
    patch_got(game::kGotFsSetSize, fs[1], reinterpret_cast<uintptr_t>(&hook_fs_set_size));
    patch_got(game::kGotFsClose, fs[2], reinterpret_cast<uintptr_t>(&hook_fs_close));
    patch_got(game::kGotFsFlush, fs[3], reinterpret_cast<uintptr_t>(&hook_fs_flush));
    patch_got(game::kGotFsWrite, fs[4], reinterpret_cast<uintptr_t>(&hook_fs_write));
    patch_got(game::kGotFsCommit, fs[5], reinterpret_cast<uintptr_t>(&hook_fs_commit));
}

}

namespace {
struct PriceRef { const char* name; int32_t cost; };
const PriceRef kKnownPrices[] = {
    {"AdrenalineBottle", 500}, {"BananamondMap", 1000}, {"FossilMap", 300}, {"FossilRareMap", 1000},
    {"FossilSuperMap", 3000}, {"LifeBottle", 1000}, {"ReturnBaloon", 50}, {"ReturnBaloon10", 50},
};
constexpr int kCostSlots = 512;
struct CostSave { uintptr_t a; int32_t v; uint32_t gen; };
CostSave g_cost_save[kCostSlots];
int g_cost_saves;
uint32_t g_shop_gen;
int g_cost_off = -1;
uint32_t g_shop_tick;

bool name_is(uintptr_t s, const char* n) {
    for (int i = 0; i < 0x7f; i++) {
        char c = rd<char>(s + i);
        if (c != n[i]) return false;
        if (!c) return true;
    }
    return false;
}

uintptr_t shop_table(uintptr_t dk, bool style, int& n, uintptr_t& arr) {
    uintptr_t si = rd<uintptr_t>(dk + 0x108);
    if (!readable(si, 0x70)) return 0;
    uintptr_t h = rd<uintptr_t>(si + 0x68);
    if (!readable(h, 0x18) || rd<uint32_t>(h + 0x8) <= 12) return 0;
    uintptr_t objs = rd<uintptr_t>(h + 0x10);
    if (!readable(objs + 12 * 8, 8)) return 0;
    uintptr_t lh = rd<uintptr_t>(objs + 12 * 8);
    if (!readable(lh, 0xc0) || rd<uintptr_t>(lh) != g_main + game::kLayoutHolderVtable) return 0;
    uintptr_t ui = rd<uintptr_t>(lh + (style ? 0xb8 : 0xb0));
    if (!readable(ui, 0x140) || rd<uintptr_t>(ui) != g_main + (style ? game::kStyleShopVtable : game::kStuffShopVtable)) return 0;
    uintptr_t t = rd<uintptr_t>(ui + 0x138);
    if (!readable(t, 0x18)) return 0;
    n = rd<int32_t>(t + 0x8);
    arr = rd<uintptr_t>(t + 0x10);
    if (n <= 0 || n > 400 || !readable(arr, n * 8)) return 0;
    return t;
}

uintptr_t shop_item(uintptr_t arr, int i, bool style, uintptr_t& rec) {
    rec = rd<uintptr_t>(arr + i * 8);
    if (!readable(rec, 0x98)) return 0;
    uintptr_t e = rd<uintptr_t>(rec + 0x90);
    if (!readable(e, 0x48) || rd<uintptr_t>(e) != g_main + (style ? game::kStyleItemVtable : game::kStuffItemVtable)) return 0;
    return e;
}

void calibrate_costs(uintptr_t dk) {
    int n; uintptr_t arr;
    if (!shop_table(dk, false, n, arr)) return;
    uint32_t mask = 0xffffff;
    int matched = 0;
    for (int i = 0; i < n; i++) {
        uintptr_t rec, e = shop_item(arr, i, false, rec);
        if (!e) continue;
        for (const PriceRef& k : kKnownPrices) {
            if (!name_is(rec + 0xc, k.name)) continue;
            uintptr_t p = rd<uintptr_t>(e + 0x30);
            if (!readable(p, 0x60)) return;
            uint32_t m = 0;
            for (int j = 0; j < 24; j++)
                if (rd<int32_t>(p + j * 4) == k.cost) m |= 1u << j;
            mask &= m;
            matched++;
        }
    }
    if (matched < 4 || !mask || (mask & (mask - 1))) return;
    g_cost_off = __builtin_ctz(mask) * 4;
}

int cost_find(uintptr_t a) {
    for (int i = 0; i < g_cost_saves; i++)
        if (g_cost_save[i].a == a) return i;
    return -1;
}

void cost_apply(uintptr_t a) {
    if (!readable(a, 4)) return;
    int32_t v = rd<int32_t>(a);
    int i = cost_find(a);
    if (g_free_shops) {
        if (v != 0) {
            if (i < 0) {
                if (g_cost_saves >= kCostSlots || !writable(a)) return;
                i = g_cost_saves++;
                g_cost_save[i].a = a;
            }
            g_cost_save[i].v = v;
            *reinterpret_cast<volatile int32_t*>(a) = 0;
        }
        if (i >= 0) g_cost_save[i].gen = g_shop_gen;
    } else if (i >= 0) {
        if (v == 0) *reinterpret_cast<volatile int32_t*>(a) = g_cost_save[i].v;
        g_cost_save[i] = g_cost_save[--g_cost_saves];
    }
}

bool shops_apply(uintptr_t dk) {
    if (g_cost_off < 0) calibrate_costs(dk);
    if (g_cost_off < 0) return false;
    g_shop_gen++;
    int walked = 0;
    for (int st = 0; st < 2; st++) {
        bool style = st == 1;
        int n; uintptr_t arr;
        if (!shop_table(dk, style, n, arr)) continue;
        walked++;
        for (int i = 0; i < n; i++) {
            uintptr_t rec, e = shop_item(arr, i, style, rec);
            if (!e) continue;
            for (int k = 0; k < (style ? 3 : 1); k++) {
                uintptr_t p = rd<uintptr_t>(e + 0x30 + k * 8);
                if (readable(p, 0x60)) cost_apply(p + g_cost_off);
            }
        }
    }
    if (!walked) return false;
    if (!g_free_shops) { g_cost_saves = 0; return true; }
    for (int i = 0; i < g_cost_saves;)
        if (g_cost_save[i].gen != g_shop_gen) g_cost_save[i] = g_cost_save[--g_cost_saves];
        else i++;
    return true;
}

struct Trunk { uintptr_t q; int32_t count; };
Trunk g_trunk;

uintptr_t elephant_style(uintptr_t dk, bool active) {
    uintptr_t pc = rd<uintptr_t>(dk + 0x120);
    if (!readable(pc, 0x58)) return 0;
    uintptr_t sm = rd<uintptr_t>(pc + 0x50);
    if (!readable(sm, 0x38) || (active && rd<int32_t>(sm + 0x1c) != 4)) return 0;
    uintptr_t list = rd<uintptr_t>(sm + 0x30);
    if (!readable(list, 8)) return 0;
    uintptr_t styles = rd<uintptr_t>(list);
    if (!readable(styles + 4 * 8, 8)) return 0;
    uintptr_t es = rd<uintptr_t>(styles + 4 * 8);
    if (!readable(es, 0x38) || rd<uintptr_t>(es) != g_main + game::kElephantStyleVtable) return 0;
    return es;
}

uintptr_t breath_limit(uintptr_t dk, int level = -1) {
    uintptr_t es = elephant_style(dk, false);
    if (!es) return 0;
    uintptr_t prm = rd<uintptr_t>(es + 0x30);
    if (!readable(prm, 0x18)) return 0;
    uintptr_t owner = rd<uintptr_t>(prm + 0x8);
    if (!readable(owner, 0x58) || !in_main(rd<uintptr_t>(owner + 0x50))) return 0;
    if (level < 0) {
        int32_t id = game::kBreathSkill;
        level = reinterpret_cast<int (*)(uintptr_t, int32_t*)>(g_main + game::kSkillLevel)(owner + 0x50, &id);
    }
    if (level < 0 || level > 9) return 0;
    uintptr_t obj = reinterpret_cast<uintptr_t (*)(uintptr_t, int)>(g_main + game::kElephantLevelParams)(prm, level);
    if (!readable(obj, 0x88)) return 0;
    uintptr_t v = reinterpret_cast<uintptr_t (*)(uintptr_t)>(g_main + game::kParamInt)(obj);
    return writable(v) ? v : 0;
}

constexpr int32_t kEndlessBreath = 1000000;
struct Breath { uintptr_t p; int32_t orig; };
Breath g_breath;

void breath_tick(uintptr_t dk) {
    static int s_frames;
    if (!g_inf_breath && !g_breath.p) return;
    if (++s_frames < 15) return;
    s_frames = 0;
    uintptr_t p = breath_limit(dk);
    if (g_breath.p && (!g_inf_breath || (p && p != g_breath.p))) {
        for (int lv = 0; lv < 3; lv++)
            if (breath_limit(dk, lv) == g_breath.p) {
                *reinterpret_cast<volatile int32_t*>(g_breath.p) = g_breath.orig;
                break;
            }
        g_breath.p = 0;
    }
    if (!g_inf_breath || !p) return;
    int32_t cur = rd<int32_t>(p);
    if (p != g_breath.p) {
        if (cur == kEndlessBreath || cur <= 0) return;
        g_breath.p = p;
        g_breath.orig = cur;
    }
    if (cur != kEndlessBreath) *reinterpret_cast<volatile int32_t*>(p) = kEndlessBreath;
}

uintptr_t trunk_queue(uintptr_t dk) {
    uintptr_t es = elephant_style(dk, true);
    if (!es) return 0;
    uintptr_t q = rd<uintptr_t>(es + 0x28);
    if (!readable(q, 0x38)) return 0;
    int32_t cap = rd<int32_t>(q + 0x8), head = rd<int32_t>(q + 0xc), count = rd<int32_t>(q + 0x10);
    if (cap <= 0 || cap > 64 || head < 0 || head >= cap || count < 0 || count > cap) return 0;
    if (!readable(rd<uintptr_t>(q), cap * 8) || !writable(q + 0xc)) return 0;
    return q;
}

void health_tick(uintptr_t dk) {
    if (!g_inf_health || !readable(dk, 0x128)) return;
    uintptr_t parts = rd<uintptr_t>(dk + 0x120);
    if (!readable(parts, 0x38)) return;
    uintptr_t hp = rd<uintptr_t>(parts + 0x30);
    if (!readable(hp, 0x58) || rd<uintptr_t>(hp) != g_main + game::kHealthVtable || rd<uintptr_t>(hp + 0x20) != dk) return;
    if (rd<float>(hp + 0x4c) > 0.0f) *reinterpret_cast<volatile float*>(hp + 0x4c) = 0.0f;
}

void bananza_tick(uintptr_t dk) {
    static int s_frames;
    if (!g_inf_bananza || ++s_frames < 10) return;
    s_frames = 0;
    uintptr_t v = rd<uintptr_t>(dk + 0x50);
    if (!in_main(v) || rd<uintptr_t>(v + 0x10) != g_main + game::kSceneInfoGetter) return;
    uintptr_t si = rd<uintptr_t>(dk + 0x50 + 0xb8);
    if (!si || !readable(si + 0x30, 8)) return;
    uintptr_t holder = rd<uintptr_t>(si + 0x30);
    if (!holder || !readable(holder + 0xe0, 8)) return;
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kFillBananergy)(dk);
}

void bananza_timer_tick(uintptr_t dk) {
    if (!g_inf_bananza || !readable(dk, 0x128)) return;
    uintptr_t parts = rd<uintptr_t>(dk + 0x120);
    if (!readable(parts, 0x58)) return;
    uintptr_t sm = rd<uintptr_t>(parts + 0x50);
    if (!readable(sm, 0xa0) || !in_main(rd<uintptr_t>(sm)) || !rd<uint8_t>(sm + 0x18)) return;
    float t = rd<float>(sm + 0x98);
    if (t >= 0.0f && t < 48.0f) *reinterpret_cast<volatile float*>(sm + 0x98) = 48.0f;
}

void trunk_tick(uintptr_t dk) {
    uintptr_t q = g_trunk_inf ? trunk_queue(dk) : 0;
    if (!q) { g_trunk.q = 0; return; }
    int32_t count = rd<int32_t>(q + 0x10);
    if (q != g_trunk.q) { g_trunk = {q, count}; return; }
    int32_t lost = g_trunk.count - count;
    if (lost <= 0 || lost > 2) { g_trunk.count = count; return; }
    int32_t cap = rd<int32_t>(q + 0x8), head = rd<int32_t>(q + 0xc);
    for (int i = 0; i < lost; i++) head = head == 0 ? cap - 1 : head - 1;
    *reinterpret_cast<volatile int32_t*>(q + 0xc) = head;
    *reinterpret_cast<volatile int32_t*>(q + 0x10) = count + lost;
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kTrunkRebuild)(q);
}

void shops_tick(uintptr_t dk) {
    if (!g_shops_dirty && ++g_shop_tick < 60) return;
    g_shop_tick = 0;
    if (!g_free_shops && !g_cost_saves) { g_shops_dirty = false; return; }
    if (!readable(dk, 0x110)) return;
    if (shops_apply(dk)) g_shops_dirty = false;
}
}

namespace {
const DupeStart kDupeStarts[] = {
    {kX, u"X", 17, 18},
    {kY, u"Y", 12, 13},
    {kB, u"B", 16, 17},
    {kA, u"A", 16, 17},
};

void disc_dupe_tick() {			//Dupe Assist made by Wolfram
    uint64_t p = __atomic_exchange_n(&g_dupe_edges, 0, __ATOMIC_RELAXED);
    if (!g_disc_dupe) return;
    if (!g_dupe.counting) {
        for (int i = 0; i < int(sizeof(kDupeStarts) / sizeof(kDupeStarts[0])); i++)
            if (p & kDupeStarts[i].button) { g_dupe = {true, 0, i}; break; }
        return;
    }
    const DupeStart& st = kDupeStarts[g_dupe.start];
    if (p & st.button) { g_dupe.frames = 0; return; }
    g_dupe.frames++;
    if (p & kR) {
        verdict_toast(g_dupe.frames, st);
        g_dupe = {false, 0, 0};
    } else if (g_dupe.frames >= kDupeTimeout) {
        g_dupe = {false, 0, 0};
    }
}
}

namespace {
struct MenuItem { const char16_t* name; Action act; volatile bool* on; int8_t skill; int8_t max; };
constexpr Action kNoAction = kMenu;
const MenuItem kMenuItems[] = {
    {u"Health", kHealth, &g_inf_health, -1, 0},
    {u"Bananza", kBananza, &g_inf_bananza, -1, 0},
    {u"Infinite trunk", kTrunk, &g_trunk_inf, -1, 0},
    {u"Infinite breath", kBreath, &g_inf_breath, -1, 0},
    {u"Levitate (tap L)", kFlyKey, &g_fly_key, -1, 0},
    {u"Disc dupe trainer", kDiscDupe, &g_disc_dupe, -1, 0},
    {u"Free shops", kShops, &g_free_shops, -1, 0},
    {u"No saving", kNoSave, &g_no_save, -1, 0},
    {u"Freecam", kFreecam, &g_freecam, -1, 0},

    {u"Health", kNoAction, nullptr, 1, 7},
    {u"Apple Juice", kNoAction, nullptr, 2, 4},
    {u"Melon Juice", kNoAction, nullptr, 9, 4},
    {u"Bananergy", kNoAction, nullptr, 7, 4},
    {u"Drumbeat", kNoAction, nullptr, 8, 3},
    {u"Punch Power", kNoAction, nullptr, 3, 4},
    {u"Better Collecting", kNoAction, nullptr, 10, 3},
    {u"Better Sonar", kNoAction, nullptr, 11, 3},
    {u"Charge Slap", kNoAction, nullptr, 6, 1},
    {u"Spin Jump", kNoAction, nullptr, 4, 1},

    {u"Jump Shot", kNoAction, nullptr, 5, 1},
    {u"Better Turf Surfing", kNoAction, nullptr, 12, 1},
    {u"Surf Surf", kNoAction, nullptr, 13, 1},

    {u"Charge Punch", kNoAction, nullptr, 14, 2},
    {u"Fast Charge", kNoAction, nullptr, 15, 3},
    {u"Kong Armor", kNoAction, nullptr, 16, 1},
    {u"Golden Punch", kNoAction, nullptr, 17, 1},

    {u"Brake Blast", kNoAction, nullptr, 18, 2},
    {u"Charge Dash", kNoAction, nullptr, 19, 2},
    {u"Spin Slam", kNoAction, nullptr, 20, 1},
    {u"Spin Shot", kNoAction, nullptr, 21, 1},
    {u"Golden Dash", kNoAction, nullptr, 22, 1},

    {u"Glide", kNoAction, nullptr, 23, 2},
    {u"Better Flutter", kNoAction, nullptr, 24, 1},
    {u"Egg Bomb", kNoAction, nullptr, 25, 3},
    {u"Golden Egg Bomb", kNoAction, nullptr, 26, 1},

    {u"Trunk Room", kNoAction, nullptr, 27, 1},
    {u"Better Inhaling", kNoAction, nullptr, 29, 2},
    {u"Stronger Lungs", kNoAction, nullptr, 28, 2},
    {u"Quick Storage", kNoAction, nullptr, 30, 1},
    {u"Golden Vacuum", kNoAction, nullptr, 31, 1},

    {u"Jump Burst", kNoAction, nullptr, 32, 1},
    {u"Better Glare", kNoAction, nullptr, 33, 3},
    {u"Better Charge Jump", kNoAction, nullptr, 34, 1},
    {u"Meteor Punch", kNoAction, nullptr, 35, 1},
    {u"Golden Jump", kNoAction, nullptr, 36, 1},
};
constexpr int kMenuCount = sizeof(kMenuItems) / sizeof(kMenuItems[0]);
struct MenuPage { const char16_t* title; int first; int count; };
const MenuPage kMenuPages[] = {
    {u"Infinite", 0, 2},
    {u"Elephant", 2, 2},
    {u"Practice", 4, 2},
    {u"Game", 6, 2},
    {u"Camera", 8, 1},
    {u"DK skills", 9, 10},
    {u"Chunk skills", 19, 3},
    {u"Kong skills", 22, 4},
    {u"Zebra skills", 26, 5},
    {u"Ostrich skills", 31, 4},
    {u"Elephant skills", 35, 5},
    {u"Snake skills", 40, 5},
};
constexpr int kMenuWindow = 3;
constexpr int kPageCount = sizeof(kMenuPages) / sizeof(kMenuPages[0]);

int page_of(int item) {
    for (int i = 0; i < kPageCount; i++)
        if (item < kMenuPages[i].first + kMenuPages[i].count) return i;
    return kPageCount - 1;
}
constexpr int kMenuText = 256;

struct Menu {
    int cursor;
    uintptr_t pane;
    char16_t saved[kMenuText];
    int saved_len;
    char16_t text[kMenuText];
    int len;
};
Menu g_menu;
uintptr_t g_menu_dk;

int skill_level(uintptr_t dk, int id) {
    int32_t v = id;
    return reinterpret_cast<int (*)(uintptr_t, int32_t*)>(g_main + game::kSkillLevel)(dk + 0x50, &v);
}

bool skill_set(uintptr_t dk, int id, int level) {
    uintptr_t iface = dk + 0x50;
    uintptr_t vt = rd<uintptr_t>(iface);
    if (!readable(vt + 0x10, 8)) return false;
    uintptr_t fn = rd<uintptr_t>(vt + 0x10);
    if (!in_main(fn)) return false;
    uintptr_t mgr = reinterpret_cast<uintptr_t (*)(uintptr_t)>(fn)(iface);
    if (!readable(mgr, 0x218) || rd<uint8_t>(mgr + 0x210)) return false;
    uintptr_t gdm = rd<uintptr_t>(mgr + 0x8);
    if (!readable(gdm, 0x168)) return false;
    reinterpret_cast<void (*)(uintptr_t, int32_t, uint32_t, int32_t)>(g_main + game::kSetIntArray)(gdm, level, game::kSkillHash, id);
    *reinterpret_cast<volatile uint8_t*>(mgr + 0x10) = 1;
    return true;
}

void skill_step(uintptr_t dk, const MenuItem& it, int dir) {
    int lv = skill_level(dk, it.skill);
    if (lv < 0 || lv > it.max) lv = 0;
    lv = (lv + dir + it.max + 1) % (it.max + 1);
    skill_set(dk, it.skill, lv);
}

uintptr_t hint_pane(uintptr_t dk) {
    uintptr_t si = rd<uintptr_t>(dk + 0x108);
    if (!readable(si, 0x70)) return 0;
    uintptr_t h = rd<uintptr_t>(si + 0x68);
    if (!readable(h, 0x18) || rd<uint32_t>(h + 0x8) <= 12) return 0;
    uintptr_t objs = rd<uintptr_t>(h + 0x10);
    if (!readable(objs + 12 * 8, 8)) return 0;
    uintptr_t lh = rd<uintptr_t>(objs + 12 * 8);
    if (!readable(lh, 0x128) || rd<uintptr_t>(lh) != g_main + game::kLayoutHolderVtable) return 0;
    uintptr_t hud = rd<uintptr_t>(lh + 0x120);
    if (!readable(hud, 0x1e8)) return 0;
    uintptr_t actor = rd<uintptr_t>(hud + 0x1e0);
    if (!readable(actor, 0xf0) || rd<uintptr_t>(actor) != g_main + game::kPartsLayoutVtable) return 0;
    uintptr_t keeper = rd<uintptr_t>(actor + 0xe8);
    if (!readable(keeper, 0x20)) return 0;
    uintptr_t layout = rd<uintptr_t>(keeper + 0x18);
    if (!readable(layout, 0x20)) return 0;
    uintptr_t root = rd<uintptr_t>(layout + 0x18);
    if (!readable(root, 0x118) || !in_main(rd<uintptr_t>(root))) return 0;
    uintptr_t find = rd<uintptr_t>(rd<uintptr_t>(root) + 0x78);
    if (find != g_main + game::kFindPane) return 0;
    uintptr_t p = reinterpret_cast<uintptr_t (*)(uintptr_t, const char*, bool)>(find)(root, "T_Hint_00", true);
    if (!readable(p, 0x118) || !in_main(rd<uintptr_t>(p))) return 0;
    uintptr_t vt = rd<uintptr_t>(p);
    if (!readable(vt + 0x148, 8) || rd<uintptr_t>(vt + 0x130) != g_main + game::kTextAllocShort) return 0;
    if (!in_main(rd<uintptr_t>(vt + 0x148)) || !rd<uintptr_t>(p + 0xf0) || rd<uint8_t>(p + 0x117)) return 0;
    return p;
}

int text_room(uintptr_t p) {
    int room = rd<uint16_t>(p + 0x110) - 1;
    uintptr_t draw = rd<uintptr_t>(p + 0x148);
    if (!readable(draw, 0xa0)) return 0;
    int glyphs = rd<int32_t>(draw + 0x98);
    return glyphs < room ? glyphs : room;
}

void text_set(uintptr_t p, const char16_t* t) {
    uintptr_t vt = rd<uintptr_t>(p);
    reinterpret_cast<uint16_t (*)(uintptr_t, const char16_t*, uint16_t)>(rd<uintptr_t>(vt + 0x148))(p, t, 0);
}

void put(const char16_t* s) {
    while (*s && g_menu.len < kMenuText - 1) g_menu.text[g_menu.len++] = *s++;
}

void put_num(int v) {
    char16_t t[8];
    int k = 0;
    if (v < 0) v = 0;
    do { t[k++] = char16_t(u'0' + v % 10); v /= 10; } while (v && k < 7);
    char16_t out[8];
    for (int i = 0; i < k; i++) out[i] = t[k - 1 - i];
    out[k] = 0;
    put(out);
}

void put_item(int i) {
    const MenuItem& it = kMenuItems[i];
    put(i == g_menu.cursor ? u"\n> " : u"\n  ");
    put(it.name);
    if (it.skill < 0) {
        put(*it.on ? u": On" : u": Off");
        return;
    }
    put(u": Lv ");
    put_num(skill_level(g_menu_dk, it.skill));
    put(u"/");
    put_num(it.max);
}

void menu_build(int room) {
    int pg = page_of(g_menu.cursor);
    const MenuPage& page = kMenuPages[pg];
    int show = page.count < kMenuWindow ? page.count : kMenuWindow;
    if (kMenuItems[page.first].skill >= 0) show = 1;
    for (; show >= 1; show--) {
        int first = g_menu.cursor - (show - 1) / 2;
        if (first > page.first + page.count - show) first = page.first + page.count - show;
        if (first < page.first) first = page.first;
        g_menu.len = 0;
        put(page.title);
        put(u"  ");
        put_num(pg + 1);
        put(u"/");
        put_num(kPageCount);
        for (int i = first; i < first + show; i++) put_item(i);
        if (g_menu.len <= room) break;
    }
    if (g_menu.len > room) g_menu.len = room > 0 ? room : 0;
    g_menu.text[g_menu.len] = 0;
}

void toast_build(int room) {
    g_menu.len = 0;
    put(g_toast);
    if (g_menu.len > room) g_menu.len = room > 0 ? room : 0;
    g_menu.text[g_menu.len] = 0;
}

bool menu_shown(uintptr_t p) {
    if (rd<uint16_t>(p + 0x112) != g_menu.len) return false;
    uintptr_t buf = rd<uintptr_t>(p + 0xd8);
    if (!readable(buf, g_menu.len * 2 + 2)) return false;
    for (int i = 0; i < g_menu.len; i++)
        if (rd<char16_t>(buf + i * 2) != g_menu.text[i]) return false;
    return true;
}

void hud_restore() {
    uintptr_t p = g_menu.pane;
    if (p && readable(p, 0x118) && menu_shown(p)) {
        g_menu.saved[g_menu.saved_len] = 0;
        text_set(p, g_menu.saved);
    }
    g_menu.pane = 0;
}

void menu_tick(uintptr_t dk) {
    bool req = g_menu_req;
    g_menu_req = false;
    uint64_t e = __atomic_exchange_n(&g_menu_edges, 0, __ATOMIC_RELAXED);
    if (req) {
        g_menu_open = !g_menu_open;
        if (g_menu_open) { g_toast_frames = 0; e = 0; }
    }
    if (g_menu_open && (e & kB)) { g_menu_open = false; e = 0; }
    if (!g_menu_open && g_toast_frames <= 0) {
        if (g_menu.pane) hud_restore();
        return;
    }
    uintptr_t p = hint_pane(dk);
    if (!p) {
        g_menu_open = false;
        g_toast_frames = 0;
        g_menu.pane = 0;
        return;
    }
    if (p != g_menu.pane) {
        uintptr_t buf = rd<uintptr_t>(p + 0xd8);
        int n = rd<uint16_t>(p + 0x112);
        if (n >= kMenuText || !readable(buf, n * 2 + 2)) n = 0;
        for (int i = 0; i < n; i++) g_menu.saved[i] = rd<char16_t>(buf + i * 2);
        g_menu.saved_len = n;
        g_menu.pane = p;
    }
    if (g_menu_open) {
        int pg = page_of(g_menu.cursor);
        if (e & kUp) g_menu.cursor = (g_menu.cursor + kMenuCount - 1) % kMenuCount;
        if (e & kDown) g_menu.cursor = (g_menu.cursor + 1) % kMenuCount;
        if (e & kLeft) g_menu.cursor = kMenuPages[(pg + kPageCount - 1) % kPageCount].first;
        if (e & kRight) g_menu.cursor = kMenuPages[(pg + 1) % kPageCount].first;
        const MenuItem& it = kMenuItems[g_menu.cursor];
        g_menu_dk = dk;
        if (it.skill >= 0) {
            if (e & kA) skill_step(dk, it, 1);
            if (e & kY) skill_step(dk, it, -1);
        } else if (e & kA) {
            run_action(it.act);
            if (!g_menu_open) { hud_restore(); return; }
        }
        menu_build(text_room(p));
    } else {
        g_toast_frames = g_toast_frames - 1;
        toast_build(text_room(p));
    }
    *reinterpret_cast<volatile uint8_t*>(p + 0x58) |= 1;
    if (!menu_shown(p)) text_set(p, g_menu.text);
}
}

namespace {
#define PRACTONE_VERSION u"0.3.1"

struct InfoPage { const char16_t* box[3]; };
const InfoPage kInfoPages[] = {
    {{u"practone " PRACTONE_VERSION u"\nSpeedrun practice mod",
      u"Press L3 while playing\nto open the mod menu.",
      u"Made for Donkey Kong Bananza 3.2.0"}},
    {{u"Made by B-Frawg\nTested by GD Husky",
      u"README help from TrulyOmega\nContribution Guidelines by Crazy Dog",
      u"Disc dupe trainer code by Wolfram"}},
    {{u"DK Bananza Speedrunning\ndiscord.gg/XCuprYFgZ5",
      u"Bananza Modding Hub\ndiscord.gg/u7rp6BJsd5",
      u"Updates: github.com/B-Frawg/practone"}},
};
constexpr int kInfoPageCount = sizeof(kInfoPages) / sizeof(kInfoPages[0]);
const char* const kInfoBoxes[3] = {"T_Note_00", "T_Note_01", "T_CareText_00"};
const char* const kButtonTexts[3] = {"T_Content_00", "T_Select_00", "T_Decide_00"};
const char* const kInfoHidden[] = {"P_NupLogo_00"};

struct Info { uintptr_t actor; uint64_t last; int page; bool owned; int refit; };
Info g_info;

uintptr_t actor_layout(uintptr_t actor) {
    if (!readable(actor, 0xf0)) return 0;
    uintptr_t keeper = rd<uintptr_t>(actor + 0xe8);
    if (!readable(keeper, 0x20)) return 0;
    uintptr_t layout = rd<uintptr_t>(keeper + 0x18);
    if (!readable(layout, 0x98) || !in_main(rd<uintptr_t>(layout))) return 0;
    return layout;
}

uintptr_t find_pane(uintptr_t layout, const char* name) {
    uintptr_t root = rd<uintptr_t>(layout + 0x18);
    if (!readable(root, 0x118) || !in_main(rd<uintptr_t>(root))) return 0;
    uintptr_t find = rd<uintptr_t>(rd<uintptr_t>(root) + 0x78);
    if (find != g_main + game::kFindPane) return 0;
    uintptr_t p = reinterpret_cast<uintptr_t (*)(uintptr_t, const char*, bool)>(find)(root, name, true);
    if (!readable(p, 0x118) || !in_main(rd<uintptr_t>(p))) return 0;
    return p;
}

uintptr_t find_text(uintptr_t layout, const char* name) {
    uintptr_t p = find_pane(layout, name);
    if (!p) return 0;
    uintptr_t vt = rd<uintptr_t>(p);
    if (!readable(vt + 0x148, 8) || rd<uintptr_t>(vt + 0x130) != g_main + game::kTextAllocShort) return 0;
    if (!in_main(rd<uintptr_t>(vt + 0x148)) || !rd<uintptr_t>(p + 0xf0) || rd<uint8_t>(p + 0x117)) return 0;
    return p;
}

uintptr_t part_layout(uintptr_t layout, const char* name) {
    uintptr_t end = layout + 0x48;
    uintptr_t node = rd<uintptr_t>(layout + 0x50);
    for (int i = 0; i < 64 && node != end && readable(node - 0x28, 0x40); i++, node = rd<uintptr_t>(node + 8)) {
        int k = 0;
        while (k < 0x27 && name[k] && rd<char>(node - 0x28 + k) == name[k]) k++;
        if (name[k] || rd<char>(node - 0x28 + k)) continue;
        uintptr_t sub = rd<uintptr_t>(node + 0x10);
        return readable(sub, 0x98) && in_main(rd<uintptr_t>(sub)) ? sub : 0;
    }
    return 0;
}

void refit(uintptr_t layout) {
    auto fit = reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kFitText);
    uint8_t f = rd<uint8_t>(layout + 0x90);
    if (f & 1) fit(layout, rd<uintptr_t>(layout + 0x18));
    if (!(f & 4)) return;
    uintptr_t parent = rd<uintptr_t>(layout + 0x88);
    if (readable(parent, 0x98) && in_main(rd<uintptr_t>(parent))) fit(parent, rd<uintptr_t>(parent + 0x18));
}

int ustr_len(const char16_t* s) {
    int n = 0;
    while (s[n]) n++;
    return n;
}

bool text_is(uintptr_t p, const char16_t* s, int n) {
    if (rd<uint16_t>(p + 0x112) != n) return false;
    uintptr_t buf = rd<uintptr_t>(p + 0xd8);
    if (!readable(buf, n * 2 + 2)) return false;
    for (int i = 0; i < n; i++)
        if (rd<char16_t>(buf + i * 2) != s[i]) return false;
    return true;
}

bool put_text(uintptr_t p, const char16_t* s) {
    char16_t out[160];
    int room = text_room(p);
    if (room <= 0) return false;
    if (room > 159) room = 159;
    int n = ustr_len(s);
    if (n > room) {
        int cut = room;
        while (cut > 0 && s[cut] != u'\n') cut--;
        n = cut > 0 ? cut : room;
    }
    if (n < 0) n = 0;
    for (int i = 0; i < n; i++) out[i] = s[i];
    out[n] = 0;
    if (text_is(p, out, n)) return false;
    text_set(p, out);
    return true;
}

bool put_label(uintptr_t layout, const char16_t* s, int min_room, const char16_t* fallback) {
    bool changed = false;
    for (int i = 0; i < 3; i++) {
        uintptr_t t = find_text(layout, kButtonTexts[i]);
        if (t && put_text(t, text_room(t) >= min_room ? s : fallback)) changed = true;
    }
    if (changed) refit(layout);
    return changed;
}

void put_num(char16_t*& o, int v) {
    if (v >= 10) *o++ = char16_t(u'0' + v / 10);
    *o++ = char16_t(u'0' + v % 10);
}

void info_render(uintptr_t m) {
    uintptr_t layout = actor_layout(m);
    if (!layout) return;
    const InfoPage& page = kInfoPages[g_info.page];
    bool changed = false;
    for (int i = 0; i < 3; i++) {
        uintptr_t p = find_text(layout, kInfoBoxes[i]);
        if (p && put_text(p, page.box[i])) changed = true;
    }
    for (const char* name : kInfoHidden) {
        uintptr_t pane = find_pane(layout, name);
        if (pane) *reinterpret_cast<volatile uint8_t*>(pane + 0x58) &= ~1;
    }
    if (changed) g_info.refit = 4;
    if (g_info.refit > 0) {
        g_info.refit--;
        refit(layout);
    }

    uintptr_t btn = rd<uintptr_t>(m + 0x138);
    if (!readable(btn, 0xf0) || rd<uintptr_t>(btn) != g_main + game::kPartsLayoutVtable) return;
    uintptr_t blayout = actor_layout(btn);
    if (!blayout) return;
    char16_t label[32];
    char16_t* o = label;
    for (const char16_t* h = u"< Page "; *h;) *o++ = *h++;
    put_num(o, g_info.page + 1);
    *o++ = u'/';
    put_num(o, kInfoPageCount);
    *o++ = u' ';
    *o++ = u'>';
    *o = 0;
    put_label(blayout, label, 0, label);
}

void info_turn(int step) {
    g_info.page = (g_info.page + kInfoPageCount + step) % kInfoPageCount;
}

void info_tick(uintptr_t m) {
    if (!readable(m, 0x150) || !rd<uint8_t>(m + 0x130)) return;
    uint64_t now = ticks();
    bool fresh = m != g_info.actor || now - g_info.last > tick_freq() / 5;
    g_info.actor = m;
    g_info.last = now;
    g_info_seen = now;
    uint64_t e = __atomic_exchange_n(&g_info_edges, 0, __ATOMIC_RELAXED);
    if (fresh) {
        g_info.page = 0;
        g_info.owned = reinterpret_cast<bool (*)(uintptr_t)>(g_main + game::kNupOwned)(m + 0x48);
        e = 0;
        if (!g_info.owned && readable(rd<uintptr_t>(m + 0xe8), 0x38)) {
            reinterpret_cast<void (*)(uintptr_t, const char*)>(g_main + game::kDisableButton)(m, "L_Btn_00");
            reinterpret_cast<void (*)(uintptr_t, const char*)>(g_main + game::kSelectButton)(m, "L_Btn_01");
        }
    }
    if (e & kLeft) info_turn(-1);
    if (e & kRight) info_turn(1);
    info_render(m);
}

void rename_info_button(uintptr_t actor) {
    if (!readable(actor, 0x140) || !rd<uint8_t>(actor + 0x130)) return;
    uintptr_t layout = actor_layout(actor);
    if (!layout) return;
    uintptr_t list = rd<uintptr_t>(layout + 0x80);
    if (!readable(list, 0x38)) return;
    uintptr_t h = rd<uintptr_t>(list + 0x30);
    if (!readable(h, 0x18)) return;
    uintptr_t node = rd<uintptr_t>(h + 0x10);
    for (int i = 0; i < 16 && node != h + 8 && readable(node - 8, 0x48); i++, node = rd<uintptr_t>(node + 8)) {
        if (rd<int32_t>(node - 8 + 0x44) != game::kNupInfoButton) continue;
        uintptr_t name = rd<uintptr_t>(node + 0x10);
        if (!readable(name, 0x20)) continue;
        uintptr_t sub = part_layout(layout, reinterpret_cast<const char*>(name));
        if (sub) put_label(sub, u"Mod Info", 8, u"Mod");
    }
}
}

extern "C" HIDDEN void menu_movement_hook(uintptr_t self) {
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kLayoutMovement)(self);
    if (g_version_ok) rename_info_button(self);
}

extern "C" HIDDEN void nup_movement_hook(uintptr_t self) {
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kLayoutMovement)(self);
    if (g_version_ok) info_tick(self);
}

extern "C" HIDDEN void nup_decided_hook(uintptr_t self, uintptr_t button) {
    auto is_button = reinterpret_cast<bool (*)(uintptr_t, const char*)>(g_main + game::kIsButton);
    if (!g_version_ok || is_button(button, "L_Btn_01")) {
        reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kNupDecided)(self, button);
        return;
    }
    *reinterpret_cast<volatile uint8_t*>(self + 0x148) = 1;
}

void layer_watch() {
    static int s_frames;
    if (++s_frames < 30) return;
    s_frames = 0;
    refresh_scene_from_dk();
    layer_of(current_stage());
}

struct Freecam { bool init; uintptr_t dk; Vec3 pos; Vec3 dir; float dist; };
Freecam g_cam;
constexpr float kCamMove = 0.3f;
constexpr float kCamTurn = 0.045f;

void small_sincos(float a, float& s, float& c) {
    float a2 = a * a;
    s = a * (1.0f - a2 / 6.0f + a2 * a2 / 120.0f);
    c = 1.0f - a2 / 2.0f + a2 * a2 / 24.0f;
}

void freecam_tick(uintptr_t dk) {
    if (g_fc_exit) { g_fc_exit = false; g_freecam = false; }
    if (!g_freecam) { g_cam.init = false; return; }
    if (g_cam.init && g_cam.dk != dk) g_cam.init = false;
    if (!g_cam.init || g_menu_open) return;
    float hx = g_cam.dir.x, hz = g_cam.dir.z;
    float c = fsqrt(hx * hx + hz * hz);
    float s = g_cam.dir.y;
    if (c > 0.0001f) { hx /= c; hz /= c; } else { hx = 0.0f; hz = 1.0f; }
    float rx = g_fc_rx, ry = g_fc_ry;
    if (rx != 0.0f) {
        float sa, ca;
        small_sincos(rx * kCamTurn, sa, ca);
        float nx = hx * ca - hz * sa, nz = hz * ca + hx * sa;
        float n = fsqrt(nx * nx + nz * nz);
        if (n > 0.0001f) { hx = nx / n; hz = nz / n; }
    }
    if (ry != 0.0f) {
        float sb, cb;
        small_sincos(ry * kCamTurn * 0.8f, sb, cb);
        float s2 = s * cb + c * sb;
        if (s2 > 0.97f) s2 = 0.97f;
        if (s2 < -0.97f) s2 = -0.97f;
        s = s2;
        c = fsqrt(1.0f - s * s);
    }
    g_cam.dir = {hx * c, s, hz * c};
    float speed = kCamMove * (g_fc_fast ? 4.0f : 1.0f);
    float lx = g_fc_lx * speed, ly = g_fc_ly * speed;
    g_cam.pos.x += g_cam.dir.x * ly - hz * lx;
    g_cam.pos.y += g_cam.dir.y * ly + g_fc_vert * speed;
    g_cam.pos.z += g_cam.dir.z * ly + hx * lx;
}

bool snapshot_mode(uintptr_t poser) {
    uintptr_t a = rd<uintptr_t>(poser + 0xb0);
    if (!readable(a, 0x68)) return false;
    uintptr_t b = rd<uintptr_t>(a + 0x60);
    return readable(b, 0x10) && rd<uint8_t>(b + 0xb);
}

void freecam_apply(uintptr_t poser, uintptr_t cam) {
    if (!g_freecam || !readable(cam, 0x90) || snapshot_mode(poser)) return;
    auto* f = reinterpret_cast<float*>(cam);
    if (!g_cam.init) {
        Vec3 p = {f[0x38 / 4], f[0x3c / 4], f[0x40 / 4]};
        float dx = f[0x44 / 4] - p.x, dy = f[0x48 / 4] - p.y, dz = f[0x4c / 4] - p.z;
        float len = fsqrt(dx * dx + dy * dy + dz * dz);
        if (len < 0.001f) { dx = 0.0f; dy = 0.0f; dz = 1.0f; len = 10.0f; }
        else { dx /= len; dy /= len; dz /= len; }
        if (dy > 0.97f) dy = 0.97f;
        if (dy < -0.97f) dy = -0.97f;
        g_cam.pos = p;
        g_cam.dir = {dx, dy, dz};
        g_cam.dist = len < 1.0f ? 1.0f : (len > 50.0f ? 50.0f : len);
        g_cam.dk = g_dk_seen;
        g_cam.init = true;
    }
    Vec3 at = {g_cam.pos.x + g_cam.dir.x * g_cam.dist, g_cam.pos.y + g_cam.dir.y * g_cam.dist,
               g_cam.pos.z + g_cam.dir.z * g_cam.dist};
    f[0x38 / 4] = g_cam.pos.x; f[0x3c / 4] = g_cam.pos.y; f[0x40 / 4] = g_cam.pos.z;
    f[0x44 / 4] = at.x; f[0x48 / 4] = at.y; f[0x4c / 4] = at.z;
    f[0x50 / 4] = 0.0f; f[0x54 / 4] = 1.0f; f[0x58 / 4] = 0.0f;
    auto* d = reinterpret_cast<double*>(cam + 0x60);
    d[0] = g_cam.pos.x; d[1] = g_cam.pos.y; d[2] = g_cam.pos.z;
    d[3] = at.x; d[4] = at.y; d[5] = at.z;
}

extern "C" HIDDEN void cam_hook(uintptr_t poser, uintptr_t cam) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kMakeLookAtCamera)(poser, cam);
    if (g_version_ok) freecam_apply(poser, cam);
}

extern "C" HIDDEN void cam_hook_alt(uintptr_t poser, uintptr_t cam) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kMakeLookAtCameraAlt)(poser, cam);
    if (g_version_ok) freecam_apply(poser, cam);
}

extern "C" HIDDEN void dk_movement_hook(uintptr_t self) {
    if (g_version_ok && is_dk(self)) freecam_tick(self);
    if (g_version_ok && is_dk(self)) layer_watch();
    if (g_version_ok && is_dk(self) && readable(self, 0x110)) menu_tick(self);
    if (g_version_ok && is_dk(self)) disc_dupe_tick();
    if (g_version_ok) { shops_tick(self); trunk_tick(self); }
    if (g_version_ok && is_dk(self)) { health_tick(self); bananza_tick(self); breath_tick(self); }
    if (g_version_ok && fly_tick(self)) return;
    reinterpret_cast<void (*)(uintptr_t)>(g_dk_orig_58)(self);
    if (g_version_ok && is_dk(self)) bananza_timer_tick(self);
}

extern "C" HIDDEN void dk_calcanim_hook(uintptr_t self) {
    if (g_version_ok && g_fly.on && self == g_fly.dk) {
        uintptr_t pose = rd<uintptr_t>(self + 0x60);
        if (readable(pose, 0x78) && in_main(rd<uintptr_t>(pose))) {
            uintptr_t vt = rd<uintptr_t>(pose);
            if (rd<uintptr_t>(vt + 0x90) == g_main + game::kPoseSetTransSimple ||
                (rd<uintptr_t>(vt + 0x90) == rd<uintptr_t>(g_main + game::kGotPoseSetTrans) &&
                 rd<uintptr_t>(vt + 0x38) == rd<uintptr_t>(g_main + game::kGotPoseUpdateMtx)))
                set_pose(self, pose, g_fly.pos);
            set_base_mtx(self, pose);
            if (rd<uintptr_t>(rd<uintptr_t>(self) + 0x128) == g_main + game::kDkRigReset)
                reinterpret_cast<ResetPositionFn>(g_main + game::kDkRigReset)(self, &g_fly.pos);
        }
    }
    reinterpret_cast<void (*)(uintptr_t)>(g_dk_orig_60)(self);
    if (!g_version_ok) return;
    if (g_fly.on && self == g_fly.dk) {
        hook_model_class();
        fix_models();
    } else if (!g_fly.on && is_dk(self)) {
        track_models(self);
    }
}

extern "C" HIDDEN void model_calcanim_hook(uintptr_t self) {
    auto orig = reinterpret_cast<void (*)(uintptr_t)>(g_model_orig_60);
    if (!g_version_ok || !g_fly.on || g_in_fix) { orig(self); return; }
    int i = model_index(self);
    if (i < 0) { orig(self); return; }
    Vec3 t;
    uintptr_t pose = rd<uintptr_t>(self + 0x60);
    if (model_target(i, t) && pose_fast(pose)) set_pose(self, pose, t);
    orig(self);
    if (model_target(i, t)) {
        g_in_fix = true;
        reinterpret_cast<ResetPositionFn>(g_main + game::kActorResetPosition)(self, &t);
        g_in_fix = false;
    }
}

extern "C" HIDDEN void dkp_module_init() {
    g_main = reinterpret_cast<uintptr_t>(&nnMain) - game::kNnMain;
    if (!check_build()) return;
    g_version_ok = true;
    install();
}
