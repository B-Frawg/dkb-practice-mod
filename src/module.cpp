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
void sys_delegate_hook(uintptr_t dlg);
void fixmap_init_hook(uintptr_t actor, uintptr_t info);
void wallparts_init_hook(uintptr_t actor, uintptr_t info);
uintptr_t layer_step_hook(uintptr_t layer, uintptr_t info, uintptr_t a2, uintptr_t a3);
void krool_movement_hook(uintptr_t self);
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
constexpr uintptr_t kSetBoolArray = 0x740560;
constexpr uintptr_t kGetGameDataInt = 0x228538;
constexpr uintptr_t kStyleOwned = 0x1506140;
constexpr uint32_t kStyleOwnedHash = 0x59384c45;
constexpr uint32_t kStyleSelectHash = 0xb70eb6ed;
constexpr int kStyleCount = 5;
constexpr uintptr_t kMainHudVtable = 0x22e8ab8;
constexpr uintptr_t kHudStatusLayout = 0x148;
constexpr uintptr_t kHudStyleNum = 0x238;
constexpr uintptr_t kHudStylesOwned = 0x6cedb0;
constexpr uintptr_t kHudStyleRebuild = 0x229158;
constexpr uintptr_t kLayoutAnim = 0x229600;
constexpr uintptr_t kLayoutState = 0x37f3c0;
constexpr uintptr_t kNoStyleSelect = 0x18d;
constexpr uintptr_t kBalloonCount = 0x6cde60;
constexpr uintptr_t kRushBalloonAdd = 0x151532c;
constexpr uint32_t kBalloonHash = 0x2d1eb1d2;
constexpr uintptr_t kHudBalloonDirty = 0x321;
constexpr uint32_t kSkillHash = 0x511eb0de;
constexpr uintptr_t kMakeLookAtCamera = 0x21961c;
constexpr uintptr_t kMakeLookAtCameraAlt = 0x3774c8;
constexpr uintptr_t kAreaCubeInVolume = 0x183629c;
constexpr uintptr_t kAreaCylinderInVolume = 0x1836f00;
constexpr uintptr_t kAreaArgBool = 0x18346e0;
constexpr uintptr_t kPoserFovy = 0x70;
constexpr uintptr_t kSysDelegateVtable = 0x23cd540;
constexpr uintptr_t kSysDelegateInvoke = 0x30d598;
constexpr uintptr_t kPostDrawMainScreen = 0x30d5cc;
constexpr uintptr_t kSysTaskDrawCtx = 0xe8;
constexpr uintptr_t kSysTaskFlags = 0x7bc;
constexpr uintptr_t kGotDevShaders = 0x245bd38;
constexpr uint32_t kDevShaderCount = 0x3d;
constexpr uintptr_t kDevBegin = 0x159cb44;
constexpr uintptr_t kDevLine = 0x159cbf0;
constexpr uintptr_t kFixMapPartsVtable = 0x240bcf8;
constexpr uintptr_t kFixMapPartsInit = 0x22a450;
constexpr uintptr_t kWallPartsVtable = 0x23546c8;
constexpr uintptr_t kWallPartsInit = 0x133ada4;
constexpr uintptr_t kPlacementString = 0x2efd0;
constexpr uintptr_t kPoseTQSVVtable = 0x2409050;
constexpr uintptr_t kDevProgramImm = 0x1e0;
constexpr uintptr_t kDevUniform = 0x159d12c;
constexpr uintptr_t kDevUniformRaw = 0x15944bc;
constexpr uintptr_t kDevProgramSync = 0x793668;
constexpr uintptr_t kGotDrawArrays = 0x245a1e8;
constexpr uintptr_t kRenderStateInit = 0x120d0;
constexpr uintptr_t kRenderStateApply = 0x63780;
constexpr uintptr_t kLayer3DVtable = 0x23c7a98;
constexpr uintptr_t kLayerStepEnd = 0x160d334;
constexpr int kStepXlu = 5;
constexpr uintptr_t kInfoCamera = 0x38;
constexpr uintptr_t kInfoProjection = 0x40;
constexpr uintptr_t kInfoContext = 0x58;
constexpr uintptr_t kCameraMatrix = 0x8;
constexpr uintptr_t kProjectionDeviceMatrix = 0x4c;
constexpr uintptr_t kKRoolVtable = 0x2286070;
constexpr uintptr_t kKRoolMovement = 0xfced08;
constexpr uintptr_t kDkStates = 0x128;
constexpr uintptr_t kStateChunkJump = 0x1b0;
constexpr uintptr_t kChunkJumpVtable = 0x2397360;
constexpr uintptr_t kStateHost = 0x20;
constexpr uintptr_t kChunkJumpHold = 0x48;
constexpr uintptr_t kChunkJumpInput = 0x50;
constexpr uintptr_t kHoldObject = 0x80;
constexpr uintptr_t kChunkJumpReady = 0x1e;
constexpr uintptr_t kKRoolBattle = 0x140;
constexpr uintptr_t kKRoolLife = 0xa0;
constexpr uintptr_t kKRoolLifeRoot = 0x8;
constexpr uintptr_t kKRoolPhase = 0x58;
constexpr uintptr_t kHpVtable = 0x22802b0;
constexpr uintptr_t kHpChildCount = 0x8;
constexpr uintptr_t kHpChildren = 0x10;
constexpr uintptr_t kHpParent = 0x18;
constexpr uintptr_t kHpOwner = 0x20;
constexpr uintptr_t kHpMax = 0x28;
constexpr uintptr_t kHpCur = 0x2c;
constexpr uint32_t kEnemyGaugeObj = 0x16;
constexpr uintptr_t kGaugeSlots = 0x8;
constexpr uintptr_t kGaugeCurrent = 0x10;
constexpr uintptr_t kGaugeRate = 0xc;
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
    {0x2e595c, 0xf9408668},
    {0x2e5960, 0xf9400500},
    {0x2e5964, 0x91002122},
    {0x30176c, 0xb9403816},
    {0x301778, 0xb9402818},
    {0x301784, 0xf9401819},
    {0x3017a8, 0xf94006a1},
    {0x3017d0, 0xb94022a9},
    {0x3017fc, 0xb94012a8},
    {0x301804, 0xf9400ead},
    {0x301824, 0x3941f509},
    {0x30182c, 0xf9401509},
    {0x3018f0, 0xf940092d},
    {0x301944, 0x2d430920},
    {0x301948, 0xbd402123},
    {0x301958, 0xbd400923},
    {0x301960, 0xb9402929},
    {0x301a68, 0x1e232866},
    {0x301a74, 0x1e301005},
    {0x1430684, 0x97b06a5f},
    {0x14306a4, 0xf0003da2},
    {0x14306a8, 0x91320842},
    {0x14306b4, 0x9410100b},
    {0x18346e0, 0xf9403821},
    {0x183629c, 0xbd400020},
    {0x18362a0, 0xf9400808},
    {0x1836f00, 0xbd400020},
    {0x1836f04, 0xf9400808},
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
    {0x4d6d9c, 0x9101c288},
    {0x4d6da0, 0xbd400100},
    {0x4d6da8, 0xbd010660},
    {0x30d598, 0xf9400408},
    {0x30d5a0, 0xa9412801},
    {0x30d5b8, 0xd61f0020},
    {0x30d5cc, 0xb947bc08},
    {0x30d5d4, 0x6a28013f},
    {0x30d67c, 0x9103a261},
    {0x30d684, 0xd63f0100},
    {0x30d7d0, 0xf80e8e68},
    {0x788268, 0xf9029e73},
    {0x78826c, 0xf902a268},
    {0x159cb60, 0xf9469d08},
    {0x159cb70, 0xb9400909},
    {0x159cb74, 0x7100f53f},
    {0x159cba4, 0x940000d3},
    {0x159cbcc, 0x940000e7},
    {0x159cc18, 0xf9469d08},
    {0x159cc28, 0xb9400909},
    {0x159cc2c, 0x7100f53f},
    {0x159cc48, 0x94000139},
    {0x159cc78, 0x94000f2e},
    {0x159cc90, 0x97ffd025},
    {0x159ccac, 0xf9406e60},
    {0x22a470, 0xf9400020},
    {0x22a488, 0x91056842},
    {0x22a490, 0x97f812d0},
    {0x133adb8, 0xaa0003f3},
    {0x133adbc, 0x97bbbda5},
    {0x2eff4, 0x39403008},
    {0x2effc, 0x7103051f},
    {0x18c7378, 0x91008000},
    {0x618c24, 0x9100c000},
    {0x7d8670, 0xf9007280},
    {0x7d8684, 0x9100612a},
    {0x133b4a4, 0x911b2108},
    {0x15a0950, 0x91005000},
    {0x15a095c, 0x97c7cb43},
    {0x15a0960, 0xb9403aa8},
    {0x15a0964, 0x7100111f},
    {0x15a0968, 0xf94022a9},
    {0x15a0970, 0x8b081920},
    {0x15a09b4, 0x97ffcec2},
    {0x15944dc, 0xf9406c33},
    {0x15944f8, 0xb9400009},
    {0x159d140, 0x91005008},
    {0x159d150, 0xb9403808},
    {0x159d158, 0xf9402009},
    {0x120d0, 0x52802028},
    {0x120dc, 0xb9000008},
    {0x12140, 0x7900c808},
    {0x63a28, 0x39400281},
    {0x63a40, 0x39400681},
    {0x63ae0, 0x39419681},
    {0x637d4, 0xb9400688},
    {0x793668, 0xb8bfc008},
    {0x79366c, 0x35000068},
    {0x159cc9c, 0xf940f508},
    {0x1623930, 0x97a8ff94},
    {0x160d344, 0xf9400008},
    {0x160d350, 0xb9400021},
    {0x160d384, 0x7100083f},
    {0x160d070, 0x52800160},
    {0x321e88, 0x912d6108},
    {0x321e8c, 0xf861d900},
    {0x7144f0, 0x3905a27f},
    {0x714530, 0xf9000269},
    {0x13127c, 0xaa0103f5},
    {0x1313e0, 0xf9402ea1},
    {0xfced1c, 0xf940b400},
    {0xfced28, 0x97c3ab70},
    {0xfced40, 0xb9400801},
    {0xfce67c, 0x9101c108},
    {0xfce688, 0xa9002668},
    {0xfcf894, 0x52803000},
    {0x7a09fc, 0x913f1908},
    {0x7a0a08, 0x91220108},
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
    {0xf9fc60, 0xb0009709},
    {0xf9fc64, 0x910ac129},
    {0xf9fddc, 0x29450122},
    {0xf9fdec, 0xf9400929},
    {0xfceb00, 0xf900a276},
    {0xfe3ccc, 0xf9005277},
    {0xfdee24, 0xf81e8317},
    {0xfdf1e8, 0xb9805808},
    {0x2268b4, 0x7100591f},
    {0x226950, 0xbd400c00},
    {0x12856f0, 0xf940050a},
    {0x1285798, 0xb9001008},
    {0x617e3c, 0xf9409660},
    {0x619ea0, 0xf940210a},
    {0x619ea4, 0xf900da6a},
    {0x74e020, 0x91004115},
    {0x74e02c, 0xa9005815},
    {0x1416bb0, 0xf9409408},
    {0x1416bb8, 0xf940d900},
    {0x1456170, 0xf9402660},
    {0x14561f8, 0xf9402a60},
    {0x142ed2c, 0x39407808},
    {0x6e82ec, 0xf9404008},
    {0x1506140, 0x39484008},
    {0x1506160, 0x528988a2},
    {0x1506168, 0x72ab2702},
    {0x15060a0, 0x528988a2},
    {0x15060a8, 0x72ab2702},
    {0x15060d4, 0x5296dda2},
    {0x15060dc, 0x72b6e1c2},
    {0x15060e0, 0x940c2bd2},
    {0x740560, 0x34000722},
    {0x740580, 0xf9404008},
    {0x74058c, 0x12000037},
    {0x228538, 0x34000522},
    {0x229198, 0x97fffce8},
    {0x6cc7e4, 0x94000973},
    {0x6cc7e8, 0xf940a268},
    {0x6cc7ec, 0xb9023260},
    {0x6cc7fc, 0x97f2caf1},
    {0x6cc81c, 0x39463408},
    {0x6cc844, 0x97ed736f},
    {0x6cc894, 0x97ed7231},
    {0x6cd394, 0x97ed709b},
    {0x2275a0, 0xb9423a68},
    {0x2170bc, 0x912ae108},
    {0x2170ec, 0xa9002668},
    {0x6cedc8, 0x91012008},
    {0x6cde70, 0x39484008},
    {0x6cde80, 0x52963a42},
    {0x6cde88, 0x72a5a3c2},
    {0x150b7dc, 0x52963a42},
    {0x150b7e4, 0x72a5a3c2},
    {0x1515354, 0xb9420e88},
    {0x1515374, 0xb9020e88},
    {0x11a9474, 0xf9409008},
    {0x11a947c, 0x390c8509},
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
volatile bool g_speed;
volatile bool g_death_view;
volatile bool g_wall_view;
volatile bool g_death_fill;
volatile bool g_input_view;
volatile bool g_cps_a, g_cps_b;
volatile bool g_boss_hp;
volatile bool g_krool_freeze;
volatile bool g_inf_chunk;
volatile bool g_inf_balloon;
int g_balloon_keep = -1;
volatile float g_fc_lx, g_fc_ly, g_fc_rx, g_fc_ry, g_fc_vert;
volatile uint64_t g_in_btn;
volatile float g_in_lx, g_in_ly, g_in_rx, g_in_ry;
constexpr int kCpsHistory = 32;
uint64_t g_cps_time[2][kCpsHistory];
volatile uint32_t g_cps_next[2];

void cps_press(int i, uint64_t now) {
    uint32_t n = g_cps_next[i];
    g_cps_time[i][n % kCpsHistory] = now;
    g_cps_next[i] = n + 1;
}

int cps_count(int i, uint64_t now, uint64_t window) {
    uint32_t n = g_cps_next[i];
    int c = 0;
    for (int k = 1; k <= kCpsHistory && k <= int(n); k++) {
        uint64_t t = g_cps_time[i][(n - k) % kCpsHistory];
        if (now - t > window) break;
        c++;
    }
    return c;
}
volatile bool g_fc_fast, g_fc_exit, g_fc_home;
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

struct StageScenarios { const char* stage; const char16_t* name[7]; };
const StageScenarios kScenarios[] = {
    {"GroundLevelStage", {}},
    {"UnderLevelStage", {u"Before clear", u"After ending", u"Rebuilt"}},
    {"LakeLevelStage", {u"Before boss", u"After boss", u"Void chase", u"After ending"}},
    {"HillLevelStage", {u"Before clear", u"After clear", u"Void chase", u"After ending"}},
    {"WildLevelStage", {u"Before boss", u"After boss", u"After ending"}},
    {"BranchLevelStage", {u"Before Freezer+Forest", u"After Freezer+Forest", u"After ending"}},
    {"IceLevelStage", {u"Before boss", u"After boss", u"After ending"}},
    {"ForestLevelStage", {u"Before boss", u"After boss", u"After ending"}},
    {"FortLevelStage", {u"Before chase", u"Chase to Void", u"After Void fight", u"After ending"}},
    {"ResortLevelStage", {u"Before clear", u"After clear", u"After ending"}},
    {"StormLevelStage", {u"Before boss", u"After boss", u"After ending"}},
    {"ArenaLevelStage", {u"Before clear", u"After clear", u"After ending"}},
    {"RaceLevelStage", {u"Before clear", u"After clear", u"After ending"}},
    {"DesertLevelStage", {u"Before boss", u"After boss", u"After ending"}},
    {"SoundLevelStage", {u"Before clear", u"After clear", u"After ending", u"Speaker rebuilt"}},
    {"MeltLevelStage", {u"Before tower", u"Tower to boss", u"After boss", u"After ending"}},
    {"KeepOutLevelStage", {u"Before clear", u"After clear", u"After ending"}},
    {"CoreLevelStage", {u"Before ending", u"After ending"}},
    {"IslandLevelStage", {u"Day", u"Evening", nullptr, nullptr, u"Flashback", u"Ending", u"Void fight"}},
};

char g_scn_stage[96];
int g_travel = -1;
int g_scn;

const StageScenarios* scenarios_for(const char* st) {
    if (!st) return nullptr;
    for (const StageScenarios& s : kScenarios)
        if (str_eq(st, s.stage)) return &s;
    return nullptr;
}

bool scenario_valid(const StageScenarios* s, int n) {
    return s && n >= 1 && n <= 7 && s->name[n - 1];
}

int scenario_choice(const char* st) {
    return (g_scn && st && str_eq(st, g_scn_stage)) ? g_scn : 0;
}

void scenario_step(int dir) {
    const char* st = current_stage();
    const StageScenarios* s = scenarios_for(st);
    if (!s) return;
    int cur = scenario_choice(st);
    for (int k = 0; k < 8; k++) {
        cur = (cur + dir + 8) % 8;
        if (cur == 0 || scenario_valid(s, cur)) break;
    }
    g_scn = cur;
    copy_str(g_scn_stage, sizeof(g_scn_stage), st);
}

void apply_scenario(const char* stage) {
    int n = scenario_choice(stage);
    if (!n || !scenario_valid(scenarios_for(stage), n)) return;
    uintptr_t next = rd<uintptr_t>(g_holder + 0x20);
    if (!next || !writable(next + 0x20)) return;
    *reinterpret_cast<volatile int32_t*>(next + 0x20) = n;
    uintptr_t gd = rd<uintptr_t>(g_holder + 0x8);
    if (gd) reinterpret_cast<void (*)(uintptr_t, int, uint32_t)>(g_main + game::kSetGameDataInt)(gd, n, game::kKeyNextScenario);
}

bool change_stage(const char* stage) {
    if (!g_holder) return false;
    reinterpret_cast<ChangeStageFn>(g_main + game::kChangeStage)(g_holder, stage, "");
    if (str_eq(stage, "IslandLevelStage")) force_real_island();
    apply_scenario(stage);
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

uintptr_t scene_object(uintptr_t dk, uint32_t idx) {
    uintptr_t si = rd<uintptr_t>(dk + 0x108);
    if (!readable(si, 0x70)) return 0;
    uintptr_t h = rd<uintptr_t>(si + 0x68);
    if (!readable(h, 0x18) || rd<uint32_t>(h + 0x8) <= idx) return 0;
    uintptr_t objs = rd<uintptr_t>(h + 0x10);
    return readable(objs + idx * 8, 8) ? rd<uintptr_t>(objs + idx * 8) : 0;
}

bool in_sinkhole() {
    uintptr_t dk = current_dk();
    if (!dk) return false;
    uintptr_t state = scene_object(dk, 0x3a);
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

enum Action { kMenu, kSave, kLoad, kReset, kNextLayer, kPrevLayer, kResetToSaved, kNextSlot, kPrevSlot, kFly, kFlyKey, kShops, kTrunk, kNoSave, kDiscDupe, kHealth, kBananza, kBreath, kFreecam, kSpeed, kScenarioReload, kDeathView, kDeathFill, kWallView, kInputView, kCpsA, kCpsB, kBossHp, kKRoolFreeze, kChunkJump, kBalloon, kTravel };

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
    if ((a == kReset || a == kNextLayer || a == kPrevLayer || a == kResetToSaved || a == kTravel) &&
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
    case kTravel: {
        if (g_travel < 0 || g_travel >= game::kLayerCount) break;
        fly_cancel();
        ok = change_stage(game::kLayers[g_travel]);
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
    case kChunkJump:
        g_inf_chunk = !g_inf_chunk;
        return;
    case kBalloon:
        g_inf_balloon = !g_inf_balloon;
        return;
    case kKRoolFreeze:
        g_krool_freeze = !g_krool_freeze;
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
    case kSpeed:
        g_speed = !g_speed;
        return;
    case kDeathView:
        g_death_view = !g_death_view;
        return;
    case kDeathFill:
        g_death_fill = !g_death_fill;
        return;
    case kWallView:
        g_wall_view = !g_wall_view;
        return;
    case kInputView:
        g_input_view = !g_input_view;
        return;
    case kCpsA:
        g_cps_a = !g_cps_a;
        return;
    case kCpsB:
        g_cps_b = !g_cps_b;
        return;
    case kBossHp:
        g_boss_hp = !g_boss_hp;
        return;
    case kScenarioReload:
        g_menu_open = false;
        run_action(kReset);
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
        g_in_btn = btn;
        if (edges & kA) cps_press(0, now);
        if (edges & kB) cps_press(1, now);
        g_in_lx = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x10)) / 32767.0f;
        g_in_ly = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x14)) / 32767.0f;
        g_in_rx = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x18)) / 32767.0f;
        g_in_ry = static_cast<float>(*reinterpret_cast<int32_t*>(base + 0x1c)) / 32767.0f;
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
            if (edges & kY) g_fc_home = true;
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
    patch_class_slot(game::kSysDelegateVtable, 0x0, game::kSysDelegateInvoke, reinterpret_cast<uintptr_t>(&sys_delegate_hook));
    patch_class_slot(game::kFixMapPartsVtable, 0x28, game::kFixMapPartsInit, reinterpret_cast<uintptr_t>(&fixmap_init_hook));
    patch_class_slot(game::kWallPartsVtable, 0x28, game::kWallPartsInit, reinterpret_cast<uintptr_t>(&wallparts_init_hook));
    patch_class_slot(game::kLayer3DVtable, 0x68, game::kLayerStepEnd, reinterpret_cast<uintptr_t>(&layer_step_hook));
    patch_class_slot(game::kKRoolVtable, 0x58, game::kKRoolMovement, reinterpret_cast<uintptr_t>(&krool_movement_hook));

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

uintptr_t gamedata_mgr(uintptr_t dk) {
    uintptr_t iface = dk + 0x50;
    uintptr_t vt = rd<uintptr_t>(iface);
    if (!readable(vt + 0x10, 8)) return 0;
    uintptr_t fn = rd<uintptr_t>(vt + 0x10);
    if (!in_main(fn)) return 0;
    uintptr_t mgr = reinterpret_cast<uintptr_t (*)(uintptr_t)>(fn)(iface);
    return readable(mgr, 0x218) ? mgr : 0;
}

void balloon_tick(uintptr_t dk) {
    if (!g_inf_balloon) {
        g_balloon_keep = -1;
        return;
    }
    uintptr_t mgr = gamedata_mgr(dk);
    if (!mgr) return;
    int n = reinterpret_cast<int (*)(uintptr_t)>(g_main + game::kBalloonCount)(mgr);
    if (g_balloon_keep < 0) g_balloon_keep = n > 0 ? n : 1;
    if (n > g_balloon_keep) g_balloon_keep = n;
    if (n >= g_balloon_keep) return;
    if (rd<uint8_t>(mgr + 0x210)) {
        reinterpret_cast<void (*)(uintptr_t, int)>(g_main + game::kRushBalloonAdd)(mgr, g_balloon_keep - n);
    } else {
        uintptr_t gdm = rd<uintptr_t>(mgr + 0x8);
        if (!readable(gdm, 0x168)) return;
        reinterpret_cast<void (*)(uintptr_t, int, uint32_t)>(g_main + game::kSetGameDataInt)(gdm, g_balloon_keep, game::kBalloonHash);
        *reinterpret_cast<volatile uint8_t*>(mgr + 0x10) = 1;
    }
    uintptr_t lh = scene_object(dk, 12);
    if (!readable(lh, 0x128) || rd<uintptr_t>(lh) != g_main + game::kLayoutHolderVtable) return;
    uintptr_t hud = rd<uintptr_t>(lh + 0x120);
    if (readable(hud, game::kHudBalloonDirty + 1) && rd<uintptr_t>(hud) == g_main + game::kMainHudVtable)
        *reinterpret_cast<volatile uint8_t*>(hud + game::kHudBalloonDirty) = 1;
}

void chunk_jump_tick(uintptr_t dk) {
    if (!g_inf_chunk || !readable(dk + game::kDkStates, 8)) return;
    uintptr_t states = rd<uintptr_t>(dk + game::kDkStates);
    if (!readable(states + game::kStateChunkJump, 8)) return;
    uintptr_t s = rd<uintptr_t>(states + game::kStateChunkJump);
    if (!readable(s, 0x58) || rd<uintptr_t>(s) != g_main + game::kChunkJumpVtable || rd<uintptr_t>(s + game::kStateHost) != dk) return;
    uintptr_t hold = rd<uintptr_t>(s + game::kChunkJumpHold);
    uintptr_t in = rd<uintptr_t>(s + game::kChunkJumpInput);
    if (!readable(hold, game::kHoldObject + 8) || !rd<uintptr_t>(hold + game::kHoldObject)) return;
    if (writable(in + game::kChunkJumpReady)) *reinterpret_cast<volatile uint8_t*>(in + game::kChunkJumpReady) = 1;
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
    {u"Balloons", kBalloon, &g_inf_balloon, -1, 0},
    {u"Infinite trunk", kTrunk, &g_trunk_inf, -1, 0},
    {u"Infinite breath", kBreath, &g_inf_breath, -1, 0},
    {u"Levitate (tap L)", kFlyKey, &g_fly_key, -1, 0},
    {u"Disc dupe trainer", kDiscDupe, &g_disc_dupe, -1, 0},
    {u"Freeze K. Rool", kKRoolFreeze, &g_krool_freeze, -1, 0},
    {u"Infinite chunk jumps", kChunkJump, &g_inf_chunk, -1, 0},
    {u"Free shops", kShops, &g_free_shops, -1, 0},
    {u"No saving", kNoSave, &g_no_save, -1, 0},
    {u"Freecam", kFreecam, &g_freecam, -1, 0},
    {u"Speed display", kSpeed, &g_speed, -1, 0},
    {u"Death plane", kDeathView, &g_death_view, -1, 0},
    {u"Death plane fill", kDeathFill, &g_death_fill, -1, 0},
    {u"Invisible walls", kWallView, &g_wall_view, -1, 0},
    {u"Input display", kInputView, &g_input_view, -1, 0},
    {u"A CPS", kCpsA, &g_cps_a, -1, 0},
    {u"B CPS", kCpsB, &g_cps_b, -1, 0},
    {u"Boss HP", kBossHp, &g_boss_hp, -1, 0},
    {u"Ingot Isle", kTravel, nullptr, -3, 0},
    {u"Ingot Isle Cave-In", kTravel, nullptr, -3, 1},
    {u"Lagoon", kTravel, nullptr, -3, 2},
    {u"Hilltop", kTravel, nullptr, -3, 3},
    {u"Canyon", kTravel, nullptr, -3, 4},
    {u"The Divide", kTravel, nullptr, -3, 5},
    {u"Freezer", kTravel, nullptr, -3, 6},
    {u"Forest", kTravel, nullptr, -3, 7},
    {u"The Junction", kTravel, nullptr, -3, 8},
    {u"Resort", kTravel, nullptr, -3, 9},
    {u"Tempest", kTravel, nullptr, -3, 10},
    {u"Landfill", kTravel, nullptr, -3, 11},
    {u"Racing", kTravel, nullptr, -3, 12},
    {u"Radiance", kTravel, nullptr, -3, 13},
    {u"Groove", kTravel, nullptr, -3, 14},
    {u"Feast", kTravel, nullptr, -3, 15},
    {u"Forbidden", kTravel, nullptr, -3, 16},
    {u"Planet Core", kTravel, nullptr, -3, 17},
    {u"Root Tower", kTravel, nullptr, -3, 18},
    {u"New Donk City", kTravel, nullptr, -3, 19},
    {u"DK Island", kTravel, nullptr, -3, 20},
    {u"Scenario", kNoAction, nullptr, -2, 0},
    {u"Reload layer", kScenarioReload, nullptr, -1, 0},
    {u"Kong", kNoAction, nullptr, -4, 0},
    {u"Zebra", kNoAction, nullptr, -4, 1},
    {u"Ostrich", kNoAction, nullptr, -4, 2},
    {u"Elephant", kNoAction, nullptr, -4, 4},
    {u"Snake", kNoAction, nullptr, -4, 3},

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
    {u"Infinite", 0, 3},
    {u"Elephant", 3, 2},
    {u"Practice", 5, 4},
    {u"Game", 9, 2},
    {u"Display", 11, 9},
    {u"Travel", 20, 21},
    {u"Scenario", 41, 2},
    {u"Bananzas", 43, 5},
    {u"DK skills", 48, 10},
    {u"Chunk skills", 58, 3},
    {u"Kong skills", 61, 4},
    {u"Zebra skills", 65, 5},
    {u"Ostrich skills", 70, 4},
    {u"Elephant skills", 74, 5},
    {u"Snake skills", 79, 5},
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
    uintptr_t mgr = gamedata_mgr(dk);
    if (!mgr || rd<uint8_t>(mgr + 0x210)) return false;
    uintptr_t gdm = rd<uintptr_t>(mgr + 0x8);
    if (!readable(gdm, 0x168)) return false;
    reinterpret_cast<void (*)(uintptr_t, int32_t, uint32_t, int32_t)>(g_main + game::kSetIntArray)(gdm, level, game::kSkillHash, id);
    *reinterpret_cast<volatile uint8_t*>(mgr + 0x10) = 1;
    return true;
}

bool bananza_owned(uintptr_t mgr, int style) {
    return reinterpret_cast<bool (*)(uintptr_t, int)>(g_main + game::kStyleOwned)(mgr, style);
}

int bananza_state(uintptr_t dk, int style) {
    uintptr_t mgr = gamedata_mgr(dk);
    return mgr ? bananza_owned(mgr, style) : -1;
}

void bananza_hud_refresh(uintptr_t dk) {
    uintptr_t lh = scene_object(dk, 12);
    if (!readable(lh, 0x128) || rd<uintptr_t>(lh) != g_main + game::kLayoutHolderVtable) return;
    uintptr_t hud = rd<uintptr_t>(lh + 0x120);
    if (!readable(hud, 0x260) || rd<uintptr_t>(hud) != g_main + game::kMainHudVtable) return;
    uintptr_t lay = rd<uintptr_t>(hud + game::kHudStatusLayout);
    if (!readable(lay, 0x50)) return;
    if (reinterpret_cast<int (*)(uintptr_t)>(g_main + game::kLayoutState)(lay + 0x48) != 2) return;
    int n = reinterpret_cast<int (*)(uintptr_t)>(g_main + game::kHudStylesOwned)(hud);
    *reinterpret_cast<volatile int32_t*>(hud + game::kHudStyleNum) = n;
    uintptr_t st = scene_object(dk, 0x3a);
    bool blocked = !readable(st, game::kNoStyleSelect + 1) || rd<uint8_t>(st + game::kNoStyleSelect);
    auto anim = reinterpret_cast<void (*)(uintptr_t, const char*, const char*)>(g_main + game::kLayoutAnim);
    if (n <= 0 || n > game::kStyleCount || blocked) {
        anim(lay + 0x18, "HpOnly", "State");
        return;
    }
    char num[] = "StyleNum0";
    num[8] = char('0' + n);
    anim(lay + 0x18, "Normal", "State");
    anim(lay + 0x18, num, "StyleNum");
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kHudStyleRebuild)(hud);
}

void bananza_toggle(uintptr_t dk, int style) {
    uintptr_t mgr = gamedata_mgr(dk);
    if (!mgr || rd<uint8_t>(mgr + 0x210)) return;
    uintptr_t gdm = rd<uintptr_t>(mgr + 0x8);
    if (!readable(gdm, 0x168)) return;
    bool had_any = false;
    for (int s = 0; s < game::kStyleCount; s++)
        if (bananza_owned(mgr, s)) had_any = true;
    bool on = !bananza_owned(mgr, style);
    reinterpret_cast<void (*)(uintptr_t, bool, uint32_t, int32_t)>(g_main + game::kSetBoolArray)(gdm, on, game::kStyleOwnedHash, style);
    int32_t sel = -1;
    reinterpret_cast<void (*)(uintptr_t, int32_t*, uint32_t)>(g_main + game::kGetGameDataInt)(gdm, &sel, game::kStyleSelectHash);
    int next = -1;
    if (on && !had_any) {
        next = style;
    } else if (!on && sel == style) {
        for (int k = 1; k < game::kStyleCount && next < 0; k++)
            if (bananza_owned(mgr, (style + k) % game::kStyleCount)) next = (style + k) % game::kStyleCount;
    }
    if (next >= 0) reinterpret_cast<void (*)(uintptr_t, int, uint32_t)>(g_main + game::kSetGameDataInt)(gdm, next, game::kStyleSelectHash);
    *reinterpret_cast<volatile uint8_t*>(mgr + 0x10) = 1;
    bananza_hud_refresh(dk);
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
    if (it.skill == -2) {
        const char* st = current_stage();
        const StageScenarios* sc = scenarios_for(st);
        int n = scenario_choice(st);
        if (!sc || !sc->name[0]) {
            put(u": only one here");
        } else if (!scenario_valid(sc, n)) {
            put(u": Auto");
        } else {
            put(u": ");
            put_num(n);
            put(u" ");
            put(sc->name[n - 1]);
        }
        return;
    }
    if (it.skill == -3) {
        const char* st = current_stage();
        if (st && it.max >= 0 && it.max < game::kLayerCount && str_eq(st, game::kLayers[it.max])) put(u" (here)");
        return;
    }
    if (it.skill == -4) {
        int st = bananza_state(g_menu_dk, it.max);
        if (st >= 0) put(st ? u": On" : u": Off");
        return;
    }
    if (it.skill < 0) {
        if (it.on) put(*it.on ? u": On" : u": Off");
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

struct SpeedMeter {
    uintptr_t dk;
    Vec3 last;
    uint64_t last_tick;
    float dist_h, dist_v, secs;
    int frames;
    bool ready;
    char16_t text[40];
};
SpeedMeter g_spd;

void put_tenths(char16_t*& o, float v) {
    int t = static_cast<int>(v * 10.0f + (v < 0.0f ? -0.5f : 0.5f));
    if (t < 0) { *o++ = u'-'; t = -t; }
    char16_t d[8];
    int k = 0;
    int whole = t / 10;
    do { d[k++] = char16_t(u'0' + whole % 10); whole /= 10; } while (whole && k < 7);
    while (k) *o++ = d[--k];
    *o++ = u'.';
    *o++ = char16_t(u'0' + t % 10);
}

void speed_reset_window() {
    g_spd.dist_h = 0.0f;
    g_spd.dist_v = 0.0f;
    g_spd.secs = 0.0f;
    g_spd.frames = 0;
}

void speed_tick(uintptr_t dk) {
    if (!g_speed) { g_spd.dk = 0; g_spd.ready = false; return; }
    Vec3 p;
    uint64_t t = ticks();
    if (!actor_trans(dk, p)) { g_spd.dk = 0; return; }
    if (g_spd.dk != dk) {
        g_spd.dk = dk;
        g_spd.last = p;
        g_spd.last_tick = t;
        speed_reset_window();
        return;
    }
    float dx = p.x - g_spd.last.x, dy = p.y - g_spd.last.y, dz = p.z - g_spd.last.z;
    float dt = static_cast<float>(t - g_spd.last_tick) / static_cast<float>(tick_freq());
    g_spd.last = p;
    g_spd.last_tick = t;
    float dh = fsqrt(dx * dx + dz * dz);
    if (dt <= 0.0f || dt > 0.25f || dh > 30.0f || dy > 30.0f || dy < -30.0f) {
        speed_reset_window();
        return;
    }
    g_spd.dist_h += dh;
    g_spd.dist_v += dy;
    g_spd.secs += dt;
    if (++g_spd.frames < 6 || g_spd.secs <= 0.0f) return;
    char16_t* o = g_spd.text;
    for (const char16_t* s = u"Speed "; *s; s++) *o++ = *s;
    put_tenths(o, g_spd.dist_h / g_spd.secs);
    for (const char16_t* s = u"  Vert "; *s; s++) *o++ = *s;
    put_tenths(o, g_spd.dist_v / g_spd.secs);
    *o = 0;
    g_spd.ready = true;
    speed_reset_window();
}

struct AreaBox {
    const float* m;
    float sx, sy, sz, h;
    int origin;
    bool cylinder;
};

bool area_box(uintptr_t area, AreaBox& b) {
    if (!readable(area, 0x80) || !rd<uint8_t>(area + 0x7d)) return false;
    bool ignore = false;
    if (reinterpret_cast<bool (*)(bool*, uintptr_t, const char*)>(g_main + game::kAreaArgBool)(&ignore, area, "IsIgnoreArea") && ignore)
        return false;
    uintptr_t shape = rd<uintptr_t>(area + 0x28);
    if (!readable(shape, 0x30)) return false;
    uintptr_t vt = rd<uintptr_t>(shape);
    if (!readable(vt + 0x10, 8)) return false;
    uintptr_t fn = rd<uintptr_t>(vt + 0x10);
    if (fn == g_main + game::kAreaCubeInVolume) b.cylinder = false;
    else if (fn == g_main + game::kAreaCylinderInVolume) b.cylinder = true;
    else return false;
    uintptr_t m = rd<uintptr_t>(shape + 0x10);
    if (!readable(m, 0x30)) return false;
    b.m = reinterpret_cast<const float*>(m);
    b.h = rd<float>(shape + 0x8);
    b.sx = rd<float>(shape + 0x18);
    b.sy = rd<float>(shape + 0x1c);
    b.sz = rd<float>(shape + 0x20);
    b.origin = rd<int32_t>(shape + 0x28);
    return b.sx > 0.0f && b.sy > 0.0f && b.sz > 0.0f && b.h > 0.0f;
}

void area_y_range(const AreaBox& b, float& lo, float& hi) {
    float full = b.cylinder ? b.h : 2.0f * b.h;
    if (b.origin == 1) { lo = 0.0f; hi = full; }
    else if (b.origin == 2) { lo = -full; hi = 0.0f; }
    else { lo = -full * 0.5f; hi = full * 0.5f; }
}

bool clip_slab(float o, float d, float lo, float hi, float& t0, float& t1) {
    if (d > -1e-6f && d < 1e-6f) return o >= lo && o <= hi;
    float a = (lo - o) / d, c = (hi - o) / d;
    if (a > c) { float t = a; a = c; c = t; }
    if (a > t0) t0 = a;
    if (c < t1) t1 = c;
    return t0 <= t1;
}

bool area_drop(const AreaBox& b, const Vec3& p, float max_t, float& t_hit) {
    const float* m = b.m;
    float dx = p.x - m[3], dy = p.y - m[7], dz = p.z - m[11];
    float ox = (dx * m[0] + dy * m[4] + dz * m[8]) / b.sx;
    float oy = (dx * m[1] + dy * m[5] + dz * m[9]) / b.sy;
    float oz = (dx * m[2] + dy * m[6] + dz * m[10]) / b.sz;
    float vx = -m[4] / b.sx, vy = -m[5] / b.sy, vz = -m[6] / b.sz;
    float lo, hi;
    area_y_range(b, lo, hi);
    float t0 = 0.0f, t1 = max_t;
    if (!clip_slab(oy, vy, lo, hi, t0, t1)) return false;
    if (!b.cylinder) {
        if (!clip_slab(ox, vx, -b.h, b.h, t0, t1)) return false;
        if (!clip_slab(oz, vz, -b.h, b.h, t0, t1)) return false;
    } else {
        float a = vx * vx + vz * vz, k = ox * vx + oz * vz, c = ox * ox + oz * oz - b.h * b.h;
        if (a < 1e-12f) {
            if (c > 0.0f) return false;
        } else {
            float disc = k * k - a * c;
            if (disc < 0.0f) return false;
            float r = fsqrt(disc);
            float e0 = (-k - r) / a, e1 = (-k + r) / a;
            if (e0 > t0) t0 = e0;
            if (e1 < t1) t1 = e1;
            if (t0 > t1) return false;
        }
    }
    t_hit = t0;
    return true;
}

float area_distance(const AreaBox& b, const Vec3& p) {
    const float* m = b.m;
    float dx = p.x - m[3], dy = p.y - m[7], dz = p.z - m[11];
    float lx = dx * m[0] + dy * m[4] + dz * m[8];
    float ly = dx * m[1] + dy * m[5] + dz * m[9];
    float lz = dx * m[2] + dy * m[6] + dz * m[10];
    float lo, hi;
    area_y_range(b, lo, hi);
    lo *= b.sy;
    hi *= b.sy;
    float qy = ly < lo ? lo - ly : (ly > hi ? ly - hi : 0.0f);
    float q2;
    if (!b.cylinder) {
        float ex = b.h * b.sx, ez = b.h * b.sz;
        float qx = lx < 0.0f ? -lx : lx, qz = lz < 0.0f ? -lz : lz;
        qx = qx > ex ? qx - ex : 0.0f;
        qz = qz > ez ? qz - ez : 0.0f;
        q2 = qx * qx + qz * qz;
    } else {
        float r = b.h * (b.sx + b.sz) * 0.5f;
        float rd2 = fsqrt(lx * lx + lz * lz);
        float qr = rd2 > r ? rd2 - r : 0.0f;
        q2 = qr * qr;
    }
    return fsqrt(q2 + qy * qy);
}

uintptr_t area_group(uintptr_t dk, const char* name) {
    uintptr_t info = rd<uintptr_t>(dk + 0x108);
    if (!readable(info, 0x10)) return 0;
    uintptr_t dir = rd<uintptr_t>(info + 0x8);
    if (!readable(dir, 0x40)) return 0;
    int n = rd<int32_t>(dir + 0x38);
    uintptr_t arr = rd<uintptr_t>(dir + 0x30);
    if (n <= 0 || n > 512 || !readable(arr, n * 8)) return 0;
    for (int i = 0; i < n; i++) {
        uintptr_t g = rd<uintptr_t>(arr + i * 8);
        if (!readable(g, 0x28)) continue;
        uintptr_t gname = rd<uintptr_t>(g + 0x8);
        if (readable(gname, 1) && str_eq(reinterpret_cast<const char*>(gname), name)) return g;
    }
    return 0;
}

}
bool freecam_probe(Vec3& out);
namespace {

struct DeathMeter { int frames; bool ready; char16_t text[48]; };
DeathMeter g_dth;
constexpr float kDeathLookDown = 5000.0f;
constexpr int kOverlayMaxLines = 720;
constexpr int kDeathLineBudget = 400;
constexpr int kDeathMaxAreas = 128;
constexpr int kRingSegs = 16;
constexpr int kBoxLines = 12;
constexpr int kCylLines = kRingSegs * 2 + 4;
constexpr float kRingCos = 0.92387953f;
constexpr float kRingSin = 0.38268343f;
constexpr int kMaxWalls = 512;
constexpr float kWallHalf = 5.0f;
constexpr float kWallGrid = 20.0f;
constexpr int kWallGridMax = 8;
constexpr int kOverlayMaxTris = 512;
constexpr int kBoxTris = 12;
constexpr int kCylTris = kRingSegs * 2 + (kRingSegs - 2) * 2;

struct DeathLines { int n, n_death, nt; Vec3 p[kOverlayMaxLines * 2]; Vec3 t[kOverlayMaxTris * 3]; };
DeathLines g_dl[2];
volatile int g_dl_pub = -1;
volatile uint32_t g_dl_tick;

struct DeathNear { AreaBox b; float d; };
DeathNear g_dnear[kDeathMaxAreas];

struct Wall { Vec3 c, u, v; float hu, hv; };
Wall g_walls[kMaxWalls];
int g_wall_count;
uint64_t g_wall_calls = ~0ull;
volatile int g_wall_lock;
struct WallNear { int i; float d; };
WallNear g_wnear[kMaxWalls];

void wall_lock() { while (__atomic_exchange_n(&g_wall_lock, 1, __ATOMIC_ACQUIRE)) {} }
void wall_unlock() { __atomic_store_n(&g_wall_lock, 0, __ATOMIC_RELEASE); }

float dot3(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vec3 cross3(const Vec3& a, const Vec3& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
float fabs1(float v) { return v < 0.0f ? -v : v; }

bool unit3(Vec3& v) {
    float l = fsqrt(dot3(v, v));
    if (l < 1e-6f) return false;
    v = {v.x / l, v.y / l, v.z / l};
    return true;
}

bool is_wall_unit(const char* s) { return str_eq(s, "TransparentWall") || str_eq(s, "MoveLimitPlane"); }

void wall_register(uintptr_t actor, uintptr_t info) {
    uint64_t calls = g_dk_calls;
    wall_lock();
    if (calls != g_wall_calls) {
        g_wall_calls = calls;
        g_wall_count = 0;
    }
    wall_unlock();
    if (!readable(info, 8)) return;
    uintptr_t iter = rd<uintptr_t>(info);
    const char* unit = nullptr;
    if (!readable(iter, 0x10) ||
        !reinterpret_cast<bool (*)(uintptr_t, const char**, const char*)>(g_main + game::kPlacementString)(iter, &unit, "UnitConfigName"))
        return;
    if (!unit || !readable(reinterpret_cast<uintptr_t>(unit), 1) || !is_wall_unit(unit)) return;
    uintptr_t pose = rd<uintptr_t>(actor + 0x60);
    if (!readable(pose, 0x3c) || rd<uintptr_t>(pose) != g_main + game::kPoseTQSVVtable) return;
    Vec3 s = rdv(pose + 0x30);
    float x = rd<float>(pose + 0x20), y = rd<float>(pose + 0x24), z = rd<float>(pose + 0x28), w = rd<float>(pose + 0x2c);
    Wall wl;
    wl.c = rdv(pose + 0x8);
    wl.u = {1.0f - 2.0f * (y * y + z * z), 2.0f * (x * y + z * w), 2.0f * (x * z - y * w)};
    wl.v = {2.0f * (x * y - z * w), 1.0f - 2.0f * (x * x + z * z), 2.0f * (y * z + x * w)};
    wl.hu = kWallHalf * fabs1(s.x);
    wl.hv = kWallHalf * fabs1(s.y);
    if (!unit3(wl.u) || !unit3(wl.v) || wl.hu <= 0.0f || wl.hv <= 0.0f) return;
    wall_lock();
    if (g_wall_count < kMaxWalls) g_walls[g_wall_count++] = wl;
    wall_unlock();
}

float wall_distance(const Wall& w, const Vec3& p) {
    Vec3 d = {p.x - w.c.x, p.y - w.c.y, p.z - w.c.z};
    float a = dot3(d, w.u), b = dot3(d, w.v);
    a = a < -w.hu ? -w.hu : (a > w.hu ? w.hu : a);
    b = b < -w.hv ? -w.hv : (b > w.hv ? w.hv : b);
    Vec3 q = {d.x - w.u.x * a - w.v.x * b, d.y - w.u.y * a - w.v.y * b, d.z - w.u.z * a - w.v.z * b};
    return fsqrt(dot3(q, q));
}

int wall_divs(float half) {
    int k = int(2.0f * half / kWallGrid);
    return k < 1 ? 1 : (k > kWallGridMax ? kWallGridMax : k);
}

int wall_lines(const Wall& w, Vec3* out) {
    auto at = [&](float a, float b) {
        return Vec3{w.c.x + w.u.x * a + w.v.x * b, w.c.y + w.u.y * a + w.v.y * b, w.c.z + w.u.z * a + w.v.z * b};
    };
    int n = 0;
    auto seg = [&](const Vec3& a, const Vec3& c) { out[n * 2] = a; out[n * 2 + 1] = c; n++; };
    int nu = wall_divs(w.hu), nv = wall_divs(w.hv);
    for (int i = 0; i <= nu; i++) {
        float a = -w.hu + 2.0f * w.hu * float(i) / float(nu);
        seg(at(a, -w.hv), at(a, w.hv));
    }
    for (int j = 0; j <= nv; j++) {
        float b = -w.hv + 2.0f * w.hv * float(j) / float(nv);
        seg(at(-w.hu, b), at(w.hu, b));
    }
    return n;
}

void wall_publish(DeathLines& L, const Vec3& p) {
    wall_lock();
    int kept = 0;
    for (int i = 0; i < g_wall_count; i++) g_wnear[kept++] = {i, wall_distance(g_walls[i], p)};
    while (kept > 0) {
        int bi = 0;
        for (int i = 1; i < kept; i++)
            if (g_wnear[i].d < g_wnear[bi].d) bi = i;
        const Wall& w = g_walls[g_wnear[bi].i];
        if (L.n + wall_divs(w.hu) + wall_divs(w.hv) + 2 > kOverlayMaxLines) break;
        L.n += wall_lines(w, L.p + L.n * 2);
        g_wnear[bi] = g_wnear[--kept];
    }
    wall_unlock();
}

Vec3 area_point(const AreaBox& b, float lx, float ly, float lz) {
    const float* m = b.m;
    lx *= b.sx;
    ly *= b.sy;
    lz *= b.sz;
    return {m[3] + m[0] * lx + m[1] * ly + m[2] * lz,
            m[7] + m[4] * lx + m[5] * ly + m[6] * lz,
            m[11] + m[8] * lx + m[9] * ly + m[10] * lz};
}

int area_lines(const AreaBox& b, Vec3* out) {
    float lo, hi;
    area_y_range(b, lo, hi);
    int n = 0;
    auto seg = [&](const Vec3& a, const Vec3& c) { out[n * 2] = a; out[n * 2 + 1] = c; n++; };
    if (!b.cylinder) {
        Vec3 c[8];
        for (int i = 0; i < 8; i++)
            c[i] = area_point(b, (i & 1) ? b.h : -b.h, (i & 2) ? hi : lo, (i & 4) ? b.h : -b.h);
        for (int i = 0; i < 8; i++)
            for (int bit = 1; bit < 8; bit <<= 1)
                if (!(i & bit)) seg(c[i], c[i | bit]);
        return n;
    }
    Vec3 bot[kRingSegs], top[kRingSegs];
    float cx = 1.0f, cz = 0.0f;
    for (int k = 0; k < kRingSegs; k++) {
        bot[k] = area_point(b, cx * b.h, lo, cz * b.h);
        top[k] = area_point(b, cx * b.h, hi, cz * b.h);
        float nx = cx * kRingCos - cz * kRingSin;
        cz = cz * kRingCos + cx * kRingSin;
        cx = nx;
    }
    for (int k = 0; k < kRingSegs; k++) {
        int j = (k + 1) % kRingSegs;
        seg(bot[k], bot[j]);
        seg(top[k], top[j]);
        if (k % (kRingSegs / 4) == 0) seg(bot[k], top[k]);
    }
    return n;
}

int area_tris(const AreaBox& b, Vec3* out) {
    float lo, hi;
    area_y_range(b, lo, hi);
    int n = 0;
    auto tri = [&](const Vec3& a, const Vec3& c, const Vec3& d) { out[n * 3] = a; out[n * 3 + 1] = c; out[n * 3 + 2] = d; n++; };
    auto quad = [&](const Vec3& a, const Vec3& c, const Vec3& d, const Vec3& e) { tri(a, c, d); tri(a, d, e); };
    if (!b.cylinder) {
        Vec3 c[8];
        for (int i = 0; i < 8; i++)
            c[i] = area_point(b, (i & 1) ? b.h : -b.h, (i & 2) ? hi : lo, (i & 4) ? b.h : -b.h);
        quad(c[0], c[2], c[6], c[4]);
        quad(c[1], c[3], c[7], c[5]);
        quad(c[0], c[1], c[5], c[4]);
        quad(c[2], c[3], c[7], c[6]);
        quad(c[0], c[1], c[3], c[2]);
        quad(c[4], c[5], c[7], c[6]);
        return n;
    }
    Vec3 bot[kRingSegs], top[kRingSegs];
    float cx = 1.0f, cz = 0.0f;
    for (int k = 0; k < kRingSegs; k++) {
        bot[k] = area_point(b, cx * b.h, lo, cz * b.h);
        top[k] = area_point(b, cx * b.h, hi, cz * b.h);
        float nx = cx * kRingCos - cz * kRingSin;
        cz = cz * kRingCos + cx * kRingSin;
        cx = nx;
    }
    for (int k = 0; k < kRingSegs; k++) {
        int j = (k + 1) % kRingSegs;
        quad(bot[k], bot[j], top[j], top[k]);
    }
    for (int k = 1; k + 1 < kRingSegs; k++) {
        tri(bot[0], bot[k], bot[k + 1]);
        tri(top[0], top[k], top[k + 1]);
    }
    return n;
}

void death_publish(int kept, const Vec3& p) {
    int w = __atomic_load_n(&g_dl_pub, __ATOMIC_RELAXED) == 0 ? 1 : 0;
    DeathLines& L = g_dl[w];
    L.n = 0;
    L.nt = 0;
    bool fill = g_death_fill;
    while (kept > 0) {
        int bi = 0;
        for (int i = 1; i < kept; i++)
            if (g_dnear[i].d < g_dnear[bi].d) bi = i;
        const AreaBox& b = g_dnear[bi].b;
        if (L.n + (b.cylinder ? kCylLines : kBoxLines) > kDeathLineBudget) break;
        L.n += area_lines(b, L.p + L.n * 2);
        if (fill && L.nt + (b.cylinder ? kCylTris : kBoxTris) <= kOverlayMaxTris) L.nt += area_tris(b, L.t + L.nt * 3);
        g_dnear[bi] = g_dnear[--kept];
    }
    L.n_death = L.n;
    if (g_wall_view) wall_publish(L, p);
    __atomic_store_n(&g_dl_pub, w, __ATOMIC_RELEASE);
}

int death_scan(uintptr_t dk, const Vec3& p, bool cam) {
    uintptr_t g = area_group(dk, "DeathArea");
    int n = g ? rd<int32_t>(g + 0x20) : 0;
    uintptr_t arr = g ? rd<uintptr_t>(g + 0x18) : 0;
    bool found = false, any = false;
    float best = kDeathLookDown, nearest = 0.0f;
    int kept = 0;
    if (n > 0 && n <= 4096 && readable(arr, n * 8)) {
        for (int i = 0; i < n; i++) {
            AreaBox b;
            if (!area_box(rd<uintptr_t>(arr + i * 8), b)) continue;
            float t;
            if (area_drop(b, p, best, t) && (!found || t < best)) {
                best = t;
                found = true;
            }
            float dd = area_distance(b, p);
            if (!any || dd < nearest) {
                nearest = dd;
                any = true;
            }
            if (kept < kDeathMaxAreas) g_dnear[kept++] = {b, dd};
        }
    }
    char16_t* o = g_dth.text;
    auto str = [&](const char16_t* s) { while (*s) *o++ = *s++; };
    if (cam) str(u"Cam ");
    if (!any) {
        str(u"No death areas here");
    } else if (nearest <= 0.0f || (found && best <= 0.0f)) {
        str(u"In a death area");
    } else {
        str(cam ? u"death: " : u"Death: ");
        if (found) put_tenths(o, best);
        else str(u"none");
        str(u" below, ");
        put_tenths(o, nearest);
        str(u" away");
    }
    *o = 0;
    g_dth.ready = true;
    return kept;
}

void death_tick(uintptr_t dk) {
    if (!g_death_view) g_dth.ready = false;
    if (!g_death_view && !g_wall_view) {
        g_dth.frames = 0;
        __atomic_store_n(&g_dl_pub, -1, __ATOMIC_RELEASE);
        return;
    }
    g_dl_tick = g_dl_tick + 1;
    if (++g_dth.frames < 6) return;
    g_dth.frames = 0;
    Vec3 p;
    bool cam = freecam_probe(p);
    if (!cam && !actor_trans(dk, p)) return;
    death_publish(g_death_view ? death_scan(dk, p, cam) : 0, p);
}

struct BossMeter { int frames; bool ready; uintptr_t actor, root, lo, hi; char16_t text[96]; };
BossMeter g_boss;
struct HpSum { int cur, max, phase, phases, pcur, pmax; };

bool in_block(uintptr_t p, size_t n) {
    return !(p & 7) && p >= g_boss.lo && p + n <= g_boss.hi;
}

bool hp_node(uintptr_t p) {
    return in_block(p, 0x38) && rd<uintptr_t>(p) == g_main + game::kHpVtable;
}

bool hp_owned(uintptr_t p, uintptr_t actor) {
    return hp_node(p) && rd<uintptr_t>(p + game::kHpOwner) == actor;
}

bool gauge_current(uintptr_t dk, uintptr_t& actor, float& rate) {
    uintptr_t t = scene_object(dk, game::kEnemyGaugeObj);
    if (!readable(t, 0x18)) return false;
    int32_t i = rd<int32_t>(t + game::kGaugeCurrent);
    uintptr_t s = rd<uintptr_t>(t + game::kGaugeSlots);
    if (i < 0 || !readable(s, 0x10) || static_cast<uint32_t>(i) >= rd<uint32_t>(s)) return false;
    uintptr_t arr = rd<uintptr_t>(s + 0x8);
    if (!readable(arr + i * 8, 8)) return false;
    uintptr_t e = rd<uintptr_t>(arr + i * 8);
    if (!readable(e, 0x10)) return false;
    actor = rd<uintptr_t>(e);
    rate = rd<float>(e + game::kGaugeRate);
    return actor != 0;
}

uintptr_t krool_life(uintptr_t actor) {
    if (!in_block(actor, game::kKRoolBattle + 8) || rd<uintptr_t>(actor) != g_main + game::kKRoolVtable) return 0;
    uintptr_t b = rd<uintptr_t>(actor + game::kKRoolBattle);
    if (!in_block(b, game::kKRoolLife + 8)) return 0;
    uintptr_t l = rd<uintptr_t>(b + game::kKRoolLife);
    return in_block(l, game::kKRoolPhase + 4) ? l : 0;
}

uintptr_t hp_find(uintptr_t actor) {
    if (uintptr_t l = krool_life(actor)) {
        uintptr_t r = rd<uintptr_t>(l + game::kKRoolLifeRoot);
        if (hp_owned(r, actor)) return r;
    }
    constexpr uintptr_t kActorScan = 0x800, kPartScan = 0x200;
    if (!in_block(actor, kActorScan)) return 0;
    for (uintptr_t o = 8; o < kActorScan; o += 8) {
        uintptr_t p = rd<uintptr_t>(actor + o);
        if (hp_owned(p, actor)) return p;
    }
    for (uintptr_t o = 8; o < kActorScan; o += 8) {
        uintptr_t c = rd<uintptr_t>(actor + o);
        if (c == actor || !in_block(c, kPartScan) || !in_main(rd<uintptr_t>(c))) continue;
        for (uintptr_t k = 8; k < kPartScan; k += 8) {
            uintptr_t p = rd<uintptr_t>(c + k);
            if (hp_owned(p, actor)) return p;
        }
    }
    return 0;
}

uintptr_t hp_root(uintptr_t n) {
    for (int k = 0; k < 4; k++) {
        uintptr_t up = rd<uintptr_t>(n + game::kHpParent);
        if (!hp_node(up)) break;
        n = up;
    }
    return n;
}

bool hp_sum(uintptr_t root, uintptr_t life, HpSum& s) {
    s = {rd<int32_t>(root + game::kHpCur), rd<int32_t>(root + game::kHpMax), 0, 0, 0, 0};
    int n = rd<int32_t>(root + game::kHpChildCount);
    uintptr_t arr = rd<uintptr_t>(root + game::kHpChildren);
    if (n < 0 || n > 16 || (n && !in_block(arr, n * 8))) return false;
    int live = -1;
    for (int i = 0; i < n; i++) {
        uintptr_t c = rd<uintptr_t>(arr + i * 8);
        if (!hp_node(c)) return false;
        int cur = rd<int32_t>(c + game::kHpCur);
        s.cur += cur;
        s.max += rd<int32_t>(c + game::kHpMax);
        if (live < 0 && cur > 0) live = i;
    }
    if (n >= 2) {
        int ph = life ? rd<int32_t>(life + game::kKRoolPhase) : live;
        if (ph < 0 || ph >= n) ph = n - 1;
        uintptr_t c = rd<uintptr_t>(arr + ph * 8);
        s.phase = ph + 1;
        s.phases = n;
        s.pcur = rd<int32_t>(c + game::kHpCur);
        s.pmax = rd<int32_t>(c + game::kHpMax);
    }
    return s.max > 0;
}

void put_int(char16_t*& o, int v) {
    if (v < 0) v = 0;
    char16_t d[10];
    int k = 0;
    do { d[k++] = char16_t(u'0' + v % 10); v /= 10; } while (v && k < 10);
    while (k) *o++ = d[--k];
}

void boss_tick(uintptr_t dk) {
    if (!g_boss_hp) {
        g_boss.ready = false;
        g_boss.frames = 0;
        g_boss.actor = g_boss.root = 0;
        return;
    }
    if (++g_boss.frames < 6) return;
    g_boss.frames = 0;
    char16_t* o = g_boss.text;
    auto str = [&](const char16_t* s) { while (*s) *o++ = *s++; };
    str(u"Boss HP: ");
    uintptr_t actor = 0;
    float rate = 0.0f;
    if (!gauge_current(dk, actor, rate)) {
        g_boss.actor = g_boss.root = 0;
        str(u"no boss");
    } else {
        if (actor != g_boss.actor) {
            g_boss.actor = actor;
            g_boss.root = 0;
            MemoryInfo mi;
            bool ok = query(actor, mi) && mi.type && (mi.perm & 1);
            g_boss.lo = ok ? mi.addr : 0;
            g_boss.hi = ok ? mi.addr + mi.size : 0;
        }
        if (!hp_node(g_boss.root)) {
            uintptr_t n = hp_find(actor);
            g_boss.root = n ? hp_root(n) : 0;
        }
        HpSum s;
        if (g_boss.root && hp_sum(g_boss.root, krool_life(actor), s)) {
            put_int(o, s.cur);
            str(u" / ");
            put_int(o, s.max);
            if (s.phases) {
                str(u"  Phase ");
                put_int(o, s.phase);
                str(u": ");
                put_int(o, s.pcur);
                str(u" / ");
                put_int(o, s.pmax);
            }
        } else {
            float pct = rate * 100.0f + 0.5f;
            put_int(o, pct > 100.0f ? 100 : static_cast<int>(pct));
            *o++ = u'%';
        }
    }
    *o = 0;
    g_boss.ready = true;
}

void speed_build(int room) {
    g_menu.len = 0;
    if (g_speed && g_spd.ready) put(g_spd.text);
    if (g_cps_a || g_cps_b) {
        uint64_t now = ticks(), window = tick_freq();
        if (g_menu.len) put(u"\n");
        put(u"CPS:");
        if (g_cps_a) {
            put(u" A ");
            put_num(cps_count(0, now, window));
        }
        if (g_cps_b) {
            put(g_cps_a ? u"  B " : u" B ");
            put_num(cps_count(1, now, window));
        }
    }
    if (g_boss_hp && g_boss.ready) {
        if (g_menu.len) put(u"\n");
        put(g_boss.text);
    }
    if (g_death_view && g_dth.ready) {
        if (g_menu.len) put(u"\n");
        put(g_dth.text);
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
    bool speed_shown = (g_speed && g_spd.ready) || (g_death_view && g_dth.ready) || g_cps_a || g_cps_b || (g_boss_hp && g_boss.ready);
    if (!g_menu_open && g_toast_frames <= 0 && !speed_shown) {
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
        } else if (it.skill == -2) {
            if (e & kA) scenario_step(1);
            if (e & kY) scenario_step(-1);
        } else if (it.skill == -4) {
            if (e & kA) bananza_toggle(dk, it.max);
        } else if (it.skill == -3) {
            if (e & kA) {
                g_travel = it.max;
                g_menu_open = false;
                run_action(kTravel);
                hud_restore();
                return;
            }
        } else if (e & kA) {
            run_action(it.act);
            if (!g_menu_open) { hud_restore(); return; }
        }
        menu_build(text_room(p));
    } else if (g_toast_frames > 0) {
        g_toast_frames = g_toast_frames - 1;
        toast_build(text_room(p));
    } else {
        speed_build(text_room(p));
    }
    *reinterpret_cast<volatile uint8_t*>(p + 0x58) |= 1;
    if (!menu_shown(p)) text_set(p, g_menu.text);
}
}

namespace {
#define PRACTONE_VERSION u"0.3.2"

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
    if (g_fc_home) { g_fc_home = false; g_cam.init = false; }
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

bool freecam_probe(Vec3& out) {
    if (!g_freecam || !g_cam.init) return false;
    out = g_cam.pos;
    return true;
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

struct ViewSnap { Vec3 pos, at, up; float fovy; };
ViewSnap g_view;
volatile bool g_view_ok;
constexpr float kPi = 3.14159265f;
constexpr float kAspect = 16.0f / 9.0f;
constexpr float kNear = 1.0f;
constexpr float kFar = 1000000.0f;
constexpr int kDeathStaleFrames = 20;
constexpr float kDeathLineWidth = 2.0f;
alignas(16) const float kDeathColor[4] = {1.0f, 0.15f, 0.1f, 1.0f};
alignas(16) const float kWallColor[4] = {1.0f, 0.85f, 0.1f, 1.0f};
alignas(16) const float kFillColor[4] = {1.0f, 0.1f, 0.05f, 0.3f};
constexpr int kNvnTriangles = 4;
constexpr uint8_t kDepthLessEqual = 4;
constexpr uint8_t kDepthGreaterEqual = 7;
constexpr int kImmPositionSlot = 4;
constexpr int kImmColorSlot = 3;
constexpr size_t kRenderStateSize = 0x80;

void view_capture(uintptr_t poser, uintptr_t cam) {
    if (!g_death_view && !g_wall_view) { g_view_ok = false; return; }
    if (!readable(cam, 0x5c) || !readable(poser, game::kPoserFovy + 4)) return;
    auto* f = reinterpret_cast<const float*>(cam);
    g_view.pos = {f[0x38 / 4], f[0x3c / 4], f[0x40 / 4]};
    g_view.at = {f[0x44 / 4], f[0x48 / 4], f[0x4c / 4]};
    g_view.up = {f[0x50 / 4], f[0x54 / 4], f[0x58 / 4]};
    g_view.fovy = rd<float>(poser + game::kPoserFovy);
    g_view_ok = true;
}

void sin_cos(float a, float& s, float& c) {
    float a2 = a * a;
    s = a * (1.0f - a2 / 6.0f * (1.0f - a2 / 20.0f * (1.0f - a2 / 42.0f)));
    c = 1.0f - a2 / 2.0f * (1.0f - a2 / 12.0f * (1.0f - a2 / 30.0f * (1.0f - a2 / 56.0f)));
}

bool view_matrices(float* v, float* pr) {
    ViewSnap s = g_view;
    Vec3 z = {s.pos.x - s.at.x, s.pos.y - s.at.y, s.pos.z - s.at.z};
    if (!unit3(z)) return false;
    Vec3 x = cross3(s.up, z);
    if (!unit3(x)) {
        x = cross3({0.0f, 1.0f, 0.0f}, z);
        if (!unit3(x)) return false;
    }
    Vec3 y = cross3(z, x);
    const Vec3* rows[3] = {&x, &y, &z};
    for (int r = 0; r < 3; r++) {
        v[r * 4] = rows[r]->x;
        v[r * 4 + 1] = rows[r]->y;
        v[r * 4 + 2] = rows[r]->z;
        v[r * 4 + 3] = -dot3(*rows[r], s.pos);
    }
    float fovy = s.fovy > 1.0f && s.fovy < 170.0f ? s.fovy : 45.0f;
    float sn, cs;
    sin_cos(fovy * (kPi / 360.0f), sn, cs);
    float f = cs / sn;
    for (int i = 0; i < 16; i++) pr[i] = 0.0f;
    pr[0] = f / kAspect;
    pr[5] = f;
    pr[10] = -kFar / (kFar - kNear);
    pr[11] = -kFar * kNear / (kFar - kNear);
    pr[14] = -1.0f;
    return true;
}

using DevBeginFn = void (*)(uintptr_t, const float*, const float*);
using DevLineFn = void (*)(uintptr_t, const Vec3*, const Vec3*, const float*, float);
using DevUniformFn = void (*)(uintptr_t, uintptr_t, int, const float*);
using DevUniformRawFn = void (*)(uintptr_t, uintptr_t, uint32_t, const float*);
using DrawArraysFn = void (*)(uintptr_t, int, int, int);
using RenderStateFn = void (*)(void*);
using RenderStateApplyFn = void (*)(const void*, uintptr_t);

enum OverlayState { kStateDefault, kStateTop, kStateScene, kStateSceneReversed };

void overlay_state(uintptr_t ctx, OverlayState st) {
    alignas(16) uint8_t rs[kRenderStateSize];
    reinterpret_cast<RenderStateFn>(g_main + game::kRenderStateInit)(rs);
    if (st != kStateDefault) {
        rs[0x0] = st != kStateTop;
        rs[0x1] = 0;
        rs[0x64] = st == kStateSceneReversed ? kDepthGreaterEqual : kDepthLessEqual;
        rs[0x65] = 0;
    }
    reinterpret_cast<RenderStateApplyFn>(g_main + game::kRenderStateApply)(rs, ctx);
}

bool depth_reversed(const float* pm) {
    auto ndc = [&](float z) {
        float w = pm[14] * z + pm[15];
        return w > 1e-6f || w < -1e-6f ? (pm[10] * z + pm[11]) / w : 0.0f;
    };
    return ndc(-1.0f) > ndc(-100.0f);
}

uintptr_t dev_shaders() {
    uintptr_t var = rd<uintptr_t>(g_main + game::kGotDevShaders);
    if (!readable(var, 8)) return 0;
    uintptr_t holder = rd<uintptr_t>(var);
    if (!readable(holder, 0x18) || rd<uint32_t>(holder + 8) < game::kDevShaderCount) return 0;
    return holder;
}

volatile int g_dev_lock;

void dev_lock() { while (__atomic_exchange_n(&g_dev_lock, 1, __ATOMIC_ACQUIRE)) {} }
void dev_unlock() { __atomic_store_n(&g_dev_lock, 0, __ATOMIC_RELEASE); }

bool overlay_fresh(uint32_t& seen, uint32_t& still) {
    uint32_t t = g_dl_tick;
    if (t != seen) { seen = t; still = 0; }
    else if (still <= uint32_t(kDeathStaleFrames)) still++;
    return still <= uint32_t(kDeathStaleFrames);
}

struct ImmDraw {
    uintptr_t ctx, cmd, shader, loc;
    DrawArraysFn draw;

    bool init(uintptr_t c, uintptr_t holder) {
        ctx = c;
        cmd = rd<uintptr_t>(ctx + 0xd8);
        shader = rd<uintptr_t>(rd<uintptr_t>(holder + 0x10) + game::kDevProgramImm);
        if (!readable(shader, 0x48)) return false;
        reinterpret_cast<int (*)(uintptr_t, uintptr_t)>(g_main + game::kDevProgramSync)(shader + 0x14, shader);
        uint32_t slots = rd<uint32_t>(shader + 0x38);
        uintptr_t table = rd<uintptr_t>(shader + 0x40);
        if (slots <= uint32_t(kImmPositionSlot) || !readable(table, (kImmPositionSlot + 1) * 0x10)) return false;
        uintptr_t loc = table + kImmPositionSlot * 0x10;
        if (rd<int32_t>(loc) == -1) return false;
        this->loc = loc;
        draw = reinterpret_cast<DrawArraysFn>(rd<uintptr_t>(rd<uintptr_t>(g_main + game::kGotDrawArrays)));
        return true;
    }
    void color(const float* c) const { reinterpret_cast<DevUniformFn>(g_main + game::kDevUniform)(shader, ctx, kImmColorSlot, c); }
    void tri(const Vec3& a, const Vec3& b, const Vec3& c) const {
        alignas(16) float v[12] = {a.x, a.y, a.z, 0.0f, b.x, b.y, b.z, 0.0f, c.x, c.y, c.z, 0.0f};
        reinterpret_cast<DevUniformRawFn>(g_main + game::kDevUniformRaw)(loc, ctx, 12, v);
        draw(cmd, kNvnTriangles, 0, 3);
    }
};

void draw_fills(uintptr_t ctx, uintptr_t holder, const DeathLines& L, int nt) {
    ImmDraw d;
    if (!d.init(ctx, holder)) return;
    d.color(kFillColor);
    for (int i = 0; i < nt; i++) d.tri(L.t[i * 3], L.t[i * 3 + 1], L.t[i * 3 + 2]);
}

void fill_draw_scene(uintptr_t info) {
    static uint32_t s_tick, s_still;
    bool fresh = overlay_fresh(s_tick, s_still);
    int r = __atomic_load_n(&g_dl_pub, __ATOMIC_ACQUIRE);
    if (r < 0 || !fresh) return;
    const DeathLines& L = g_dl[r];
    int nt = L.nt;
    if (nt <= 0) return;
    if (nt > kOverlayMaxTris) nt = kOverlayMaxTris;
    uintptr_t ctx = rd<uintptr_t>(info + game::kInfoContext);
    uintptr_t cam = rd<uintptr_t>(info + game::kInfoCamera);
    uintptr_t proj = rd<uintptr_t>(info + game::kInfoProjection);
    if (!readable(ctx, 0xe0) || !rd<uintptr_t>(ctx + 0xd8) || !readable(cam, 0x38) || !readable(proj, 0x90)) return;
    uintptr_t holder = dev_shaders();
    if (!holder) return;
    const float* pm = reinterpret_cast<const float*>(proj + game::kProjectionDeviceMatrix);
    dev_lock();
    overlay_state(ctx, depth_reversed(pm) ? kStateSceneReversed : kStateScene);
    reinterpret_cast<DevBeginFn>(g_main + game::kDevBegin)(ctx, reinterpret_cast<const float*>(cam + game::kCameraMatrix), pm);
    draw_fills(ctx, holder, L, nt);
    dev_unlock();
}

void death_lines(uintptr_t ctx) {
    static uint32_t s_tick, s_still;
    bool fresh = overlay_fresh(s_tick, s_still);
    int r = __atomic_load_n(&g_dl_pub, __ATOMIC_ACQUIRE);
    if (r < 0 || !fresh || !g_view_ok) return;
    const DeathLines& L = g_dl[r];
    int n = L.n, nd = L.n_death;
    if (n <= 0) return;
    if (n > kOverlayMaxLines) n = kOverlayMaxLines;
    alignas(16) float view[12];
    alignas(16) float proj[16];
    if (!view_matrices(view, proj)) return;
    reinterpret_cast<DevBeginFn>(g_main + game::kDevBegin)(ctx, view, proj);
    auto line = reinterpret_cast<DevLineFn>(g_main + game::kDevLine);
    for (int i = 0; i < n; i++) line(ctx, &L.p[i * 2], &L.p[i * 2 + 1], i < nd ? kDeathColor : kWallColor, kDeathLineWidth);
}

constexpr float kScreenW = 1920.0f;
constexpr float kScreenH = 1080.0f;
constexpr float kInScale = 0.75f;
constexpr float kInMargin = 24.0f;
constexpr float kInPanelW = 440.0f;
constexpr float kInPanelH = 230.0f;
constexpr float kInLineWidth = 2.0f;
alignas(16) const float kInPanel[4] = {0.0f, 0.0f, 0.0f, 0.45f};
alignas(16) const float kInIdle[4] = {1.0f, 1.0f, 1.0f, 0.2f};
alignas(16) const float kInHeld[4] = {1.0f, 1.0f, 1.0f, 0.95f};
alignas(16) const float kInLabel[4] = {1.0f, 1.0f, 1.0f, 0.8f};
alignas(16) const float kInLabelHeld[4] = {0.0f, 0.0f, 0.0f, 0.9f};
alignas(16) const float kInRing[4] = {1.0f, 1.0f, 1.0f, 0.55f};
alignas(16) const float kInRingHeld[4] = {1.0f, 0.8f, 0.2f, 1.0f};

struct Glyph { char c; uint8_t n; uint8_t seg[10][4]; };
constexpr Glyph kGlyphs[] = {
    {'A', 3, {{0, 10, 5, 0}, {5, 0, 10, 10}, {2, 6, 8, 6}}},
    {'B', 10, {{0, 0, 0, 10}, {0, 0, 7, 0}, {7, 0, 9, 2}, {9, 2, 9, 3}, {9, 3, 7, 5}, {7, 5, 0, 5}, {7, 5, 10, 7}, {10, 7, 10, 8}, {10, 8, 8, 10}, {8, 10, 0, 10}}},
    {'X', 2, {{0, 0, 10, 10}, {10, 0, 0, 10}}},
    {'Y', 3, {{0, 0, 5, 5}, {10, 0, 5, 5}, {5, 5, 5, 10}}},
    {'L', 2, {{0, 0, 0, 10}, {0, 10, 8, 10}}},
    {'R', 7, {{0, 0, 0, 10}, {0, 0, 7, 0}, {7, 0, 10, 2}, {10, 2, 10, 3}, {10, 3, 7, 5}, {7, 5, 0, 5}, {4, 5, 10, 10}}},
    {'Z', 3, {{0, 0, 10, 0}, {10, 0, 0, 10}, {0, 10, 10, 10}}},
    {'+', 2, {{5, 1, 5, 9}, {1, 5, 9, 5}}},
    {'-', 1, {{1, 5, 9, 5}}},
};

struct InputPainter {
    ImmDraw d;
    float ox, oy, sc;
    Vec3 circle[kRingSegs];

    Vec3 at(float x, float y) const { return {ox + x * sc, oy + y * sc, 0.0f}; }
    void rect(float x0, float y0, float x1, float y1, const float* c) const {
        d.color(c);
        Vec3 a = at(x0, y0), b = at(x1, y0), e = at(x1, y1), f = at(x0, y1);
        d.tri(a, b, e);
        d.tri(a, e, f);
    }
    void disc(float cx, float cy, float r, const float* c) const {
        d.color(c);
        Vec3 m = at(cx, cy);
        for (int k = 0; k < kRingSegs; k++) {
            const Vec3& p = circle[k];
            const Vec3& q = circle[(k + 1) % kRingSegs];
            d.tri(m, at(cx + p.x * r, cy + p.y * r), at(cx + q.x * r, cy + q.y * r));
        }
    }
    void ring(float cx, float cy, float r, const float* c) const {
        auto line = reinterpret_cast<DevLineFn>(g_main + game::kDevLine);
        for (int k = 0; k < kRingSegs; k++) {
            const Vec3& p = circle[k];
            const Vec3& q = circle[(k + 1) % kRingSegs];
            Vec3 a = at(cx + p.x * r, cy + p.y * r), b = at(cx + q.x * r, cy + q.y * r);
            line(d.ctx, &a, &b, c, kInLineWidth);
        }
    }
    void label(const char* t, float cx, float cy, float h, const float* c) const {
        auto line = reinterpret_cast<DevLineFn>(g_main + game::kDevLine);
        int len = 0;
        while (t[len]) len++;
        float w = h * 0.6f, gap = h * 0.25f;
        float x = cx - (len * w + (len - 1) * gap) * 0.5f, y = cy - h * 0.5f;
        for (int i = 0; i < len; i++, x += w + gap) {
            for (const Glyph& g : kGlyphs) {
                if (g.c != t[i]) continue;
                for (int k = 0; k < g.n; k++) {
                    Vec3 a = at(x + g.seg[k][0] * w / 10.0f, y + g.seg[k][1] * h / 10.0f);
                    Vec3 b = at(x + g.seg[k][2] * w / 10.0f, y + g.seg[k][3] * h / 10.0f);
                    line(d.ctx, &a, &b, c, kInLineWidth);
                }
            }
        }
    }
    void button(const char* t, float x0, float y0, float x1, float y1, bool on) const {
        rect(x0, y0, x1, y1, on ? kInHeld : kInIdle);
        label(t, (x0 + x1) * 0.5f, (y0 + y1) * 0.5f, 14.0f, on ? kInLabelHeld : kInLabel);
    }
    void round_button(const char* t, float cx, float cy, float r, bool on) const {
        disc(cx, cy, r, on ? kInHeld : kInIdle);
        label(t, cx, cy, r * 0.9f, on ? kInLabelHeld : kInLabel);
    }
    void stick(float cx, float cy, float r, float sx, float sy, bool click) const {
        if (click) disc(cx, cy, r, kInIdle);
        ring(cx, cy, r, click ? kInRingHeld : kInRing);
        float l = fsqrt(sx * sx + sy * sy);
        if (l > 1.0f) { sx /= l; sy /= l; }
        float travel = r * 0.7f;
        disc(cx + sx * travel, cy - sy * travel, r * 0.3f, kInHeld);
    }
};

void input_draw(uintptr_t ctx, uintptr_t holder) {
    InputPainter ip;
    if (!ip.d.init(ctx, holder)) return;
    ip.sc = kInScale;
    ip.ox = kInMargin;
    ip.oy = kScreenH - kInMargin - kInPanelH * kInScale;
    float cx = 1.0f, cy = 0.0f;
    for (int k = 0; k < kRingSegs; k++) {
        ip.circle[k] = {cx, cy, 0.0f};
        float nx = cx * kRingCos - cy * kRingSin;
        cy = cy * kRingCos + cx * kRingSin;
        cx = nx;
    }
    alignas(16) const float view[12] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f};
    alignas(16) const float ortho[16] = {2.0f / kScreenW, 0.0f, 0.0f, -1.0f, 0.0f, -2.0f / kScreenH, 0.0f, 1.0f,
                                         0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f};
    overlay_state(ctx, kStateTop);
    reinterpret_cast<DevBeginFn>(g_main + game::kDevBegin)(ctx, view, ortho);
    uint64_t b = g_in_btn;
    ip.rect(0.0f, 0.0f, kInPanelW, kInPanelH, kInPanel);
    ip.button("ZL", 20.0f, 14.0f, 95.0f, 40.0f, b & kZL);
    ip.button("L", 105.0f, 14.0f, 180.0f, 40.0f, b & kL);
    ip.button("R", 260.0f, 14.0f, 335.0f, 40.0f, b & kR);
    ip.button("ZR", 345.0f, 14.0f, 420.0f, 40.0f, b & kZR);
    ip.round_button("-", 185.0f, 75.0f, 11.0f, b & kMinus);
    ip.round_button("+", 255.0f, 75.0f, 11.0f, b & kPlus);
    ip.stick(85.0f, 105.0f, 42.0f, g_in_lx, g_in_ly, b & kLS);
    ip.stick(290.0f, 175.0f, 36.0f, g_in_rx, g_in_ry, b & kRS);
    const float dx = 150.0f, dy = 175.0f;
    ip.rect(dx - 12.0f, dy - 36.0f, dx + 12.0f, dy - 12.0f, (b & kUp) ? kInHeld : kInIdle);
    ip.rect(dx - 12.0f, dy + 12.0f, dx + 12.0f, dy + 36.0f, (b & kDown) ? kInHeld : kInIdle);
    ip.rect(dx - 36.0f, dy - 12.0f, dx - 12.0f, dy + 12.0f, (b & kLeft) ? kInHeld : kInIdle);
    ip.rect(dx + 12.0f, dy - 12.0f, dx + 36.0f, dy + 12.0f, (b & kRight) ? kInHeld : kInIdle);
    ip.round_button("X", 365.0f, 73.0f, 15.0f, b & kX);
    ip.round_button("A", 397.0f, 105.0f, 15.0f, b & kA);
    ip.round_button("B", 365.0f, 137.0f, 15.0f, b & kB);
    ip.round_button("Y", 333.0f, 105.0f, 15.0f, b & kY);
}

void post_overlay(uintptr_t ctx) {
    uintptr_t holder = dev_shaders();
    if (!holder || !readable(ctx, 0xe0) || !rd<uintptr_t>(ctx + 0xd8)) return;
    dev_lock();
    if (g_death_view || g_wall_view) death_lines(ctx);
    if (g_input_view) input_draw(ctx, holder);
    dev_unlock();
}

extern "C" HIDDEN void cam_hook(uintptr_t poser, uintptr_t cam) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kMakeLookAtCamera)(poser, cam);
    if (g_version_ok) { freecam_apply(poser, cam); view_capture(poser, cam); }
}

extern "C" HIDDEN void cam_hook_alt(uintptr_t poser, uintptr_t cam) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kMakeLookAtCameraAlt)(poser, cam);
    if (g_version_ok) { freecam_apply(poser, cam); view_capture(poser, cam); }
}

extern "C" HIDDEN uintptr_t layer_step_hook(uintptr_t layer, uintptr_t info, uintptr_t a2, uintptr_t a3) {
    uintptr_t r = reinterpret_cast<uintptr_t (*)(uintptr_t, uintptr_t, uintptr_t, uintptr_t)>(g_main + game::kLayerStepEnd)(layer, info, a2, a3);
    if (g_version_ok && g_death_view && g_death_fill && rd<int32_t>(info) == game::kStepXlu) fill_draw_scene(info);
    return r;
}

extern "C" HIDDEN void krool_movement_hook(uintptr_t self) {
    if (g_version_ok && g_krool_freeze) return;
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kKRoolMovement)(self);
}

extern "C" HIDDEN void fixmap_init_hook(uintptr_t actor, uintptr_t info) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kFixMapPartsInit)(actor, info);
    if (g_version_ok) wall_register(actor, info);
}

extern "C" HIDDEN void wallparts_init_hook(uintptr_t actor, uintptr_t info) {
    reinterpret_cast<void (*)(uintptr_t, uintptr_t)>(g_main + game::kWallPartsInit)(actor, info);
    if (g_version_ok) wall_register(actor, info);
}

extern "C" HIDDEN void sys_delegate_hook(uintptr_t dlg) {
    reinterpret_cast<void (*)(uintptr_t)>(g_main + game::kSysDelegateInvoke)(dlg);
    if (!g_version_ok || !(g_death_view || g_wall_view || g_input_view) || rd<uintptr_t>(dlg + 0x10) != g_main + game::kPostDrawMainScreen) return;
    uintptr_t task = rd<uintptr_t>(dlg + 0x8);
    if (!readable(task, 0x800) || (rd<uint32_t>(task + game::kSysTaskFlags) & 3) != 3) return;
    post_overlay(task + game::kSysTaskDrawCtx);
}

extern "C" HIDDEN void dk_movement_hook(uintptr_t self) {
    if (g_version_ok && is_dk(self)) freecam_tick(self);
    if (g_version_ok && is_dk(self)) speed_tick(self);
    if (g_version_ok && is_dk(self)) death_tick(self);
    if (g_version_ok && is_dk(self)) boss_tick(self);
    if (g_version_ok && is_dk(self)) layer_watch();
    if (g_version_ok && is_dk(self) && readable(self, 0x110)) menu_tick(self);
    if (g_version_ok && is_dk(self)) disc_dupe_tick();
    if (g_version_ok) { shops_tick(self); trunk_tick(self); }
    if (g_version_ok && is_dk(self)) { health_tick(self); bananza_tick(self); breath_tick(self); chunk_jump_tick(self); balloon_tick(self); }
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
