// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseTerrorBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct HorseActorView {
    BOTW_PAD(0x000, 0x0e8);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(HorseActorView, mVtable, 0x0e8);

struct TerrorInfoView {
    BOTW_PAD(0x00, 0x0d);
    u8 mLvl13;
    u8 mSub14;
    u8 mLvl15;
    BOTW_PAD(0x10, 0xdc);
    be<f32> mScale;
    BOTW_PAD(0xf0, 0x04);
    gptr<const be<f32>> mTable;
    be<s32> mTableCount;
};
BOTW_CHECK_OFFSET(TerrorInfoView, mLvl13, 0x0d);
BOTW_CHECK_OFFSET(TerrorInfoView, mSub14, 0x0e);
BOTW_CHECK_OFFSET(TerrorInfoView, mLvl15, 0x0f);
BOTW_CHECK_OFFSET(TerrorInfoView, mScale, 0xec);
BOTW_CHECK_OFFSET(TerrorInfoView, mTable, 0xf4);
BOTW_CHECK_OFFSET(TerrorInfoView, mTableCount, 0xf8);

struct TerrorEmitterLayoutView {
    BOTW_PAD(0x00, 0x0c);
    u8 mFlag0C;
    BOTW_PAD(0x0d, 0x03);
    u8 mSub10[0x50];
    be<f32> mVec60[3];
};
BOTW_CHECK_OFFSET(TerrorEmitterLayoutView, mFlag0C, 0x0c);
BOTW_CHECK_OFFSET(TerrorEmitterLayoutView, mSub10, 0x10);
BOTW_CHECK_OFFSET(TerrorEmitterLayoutView, mVec60, 0x60);
#endif
} // namespace

void HorseTerrorBehavior::destroy(HorseTerrorBehavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0332cd24u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void HorseTerrorBehavior::calc() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<HorseActorView*>(mActor.get());
    const u32 get_fn = static_cast<u32>(actor->mVtable[263]);
    auto* info = botw::abi::call<TerrorInfoView*>(get_fn, actor);
    if (!info)
        return;

    u8 lvl = info->mLvl15;
    if (lvl == 0u)
        lvl = info->mLvl13;

    s32 param_val = 0;
    switch (lvl) {
    case 0u:
        param_val = static_cast<s32>(*mLevelParam);
        break;
    case 1u:
        param_val = static_cast<s32>(*mParamD8);
        break;
    case 2u:
        param_val = static_cast<s32>(*mParamDC);
        break;
    case 3u:
        param_val = static_cast<s32>(*mParamE0);
        break;
    case 4u:
        param_val = static_cast<s32>(*mParamE4);
        break;
    default:
        break;
    }

    u8 flag = info->mLvl15;
    u32 row = info->mSub14;
    if (flag == 0u)
        flag = info->mLvl13;

    f32 mult = 0.0f;
    if (flag != 0u && info->mTable) {
        if (static_cast<s32>(row) >= static_cast<s32>(info->mTableCount))
            row = 0u;
        const u32 entry_addr = botw::host_to_guest(info->mTable.get()) + (row << 5) +
                               (static_cast<u32>(flag) << 3) - 4u;
        mult = static_cast<f32>(*botw::guest_to_host<const be<f32>>(entry_addr));
    } else {
        mult = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1054d580u));
    }

    const f32 result = (mult * static_cast<f32>(info->mScale)) * static_cast<f32>(*mParamE8);
    auto* ctx = botw::abi::call<void*>(0x0332cddcu, this);
    auto* emitter_view = reinterpret_cast<TerrorEmitterLayoutView*>(&mEmitter);
    emitter_view->mFlag0C = 0u;
    botw::abi::call<void>(0x03176350u, &emitter_view->mSub10[0]);

    botw::GuestLocal<be<s32>> mode(2);
    botw::abi::call<void>(0x03177af8u, &mEmitter, mode.ptr(), ctx, static_cast<f32>(param_val));

    const f32 c_zero = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ab320u));
    emitter_view->mVec60[1] = c_zero;
    emitter_view->mVec60[2] = result;
    emitter_view->mVec60[0] = c_zero;
    botw::abi::call<void>(0x03177a70u, &mEmitter, static_cast<f32>(*mRadiusParam));
#endif
}

bool HorseTerrorBehavior::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (auto* emitter = static_cast<void*>(mTerrorEmitter)) {
        if (botw::abi::call<s32>(0x03485c18u, emitter) != 0)
            return false;
    }
#endif
    return true;
}

BOTW_EXPORT(0x032dfee4, &HorseTerrorBehavior::destroy);
BOTW_EXPORT(0x032dff40, &HorseTerrorBehavior::calc);
BOTW_EXPORT(0x032e0348, &HorseTerrorBehavior::updateForPreDelete);

} // namespace uking::behavior
