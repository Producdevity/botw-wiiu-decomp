// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBattle.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

s32 truncF32ToS32(f32 v) {
    if (v >= 2147483648.0f)
        return 0x7fffffff;
    if (v <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (!(v == v))
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(v);
}

} // namespace

void AssassinBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag58 = static_cast<u8>((botw::abi::call<u32>(0x024e6b30u, this) ^ 1u) & 0xffu);

    const s32 base = *mTiredTime_s;
    const s32 scaled = truncF32ToS32(static_cast<f32>(base) * 1.2f);
    const s32 lo = (base < scaled) ? base : scaled;
    const s32 hi = (base > scaled) ? base : scaled;
    mTiredMin50 = lo;
    mTiredMax54 = hi;

    const s32 chosen = (lo == hi)
                           ? lo
                           : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(hi - lo)) +
                                              static_cast<u32>(lo));
    mTiredTimer4C = static_cast<f32>(chosen);

    void* actor = rawPtr(mActor);
    void* target_pos = botw::abi::call<void*>(0x0294e940u, actor);
    if (botw::abi::call<u32>(0x02b67ffcu, actor, target_pos, 0u, 3.0f) != 0u) {
        if (botw::abi::call<u32>(0x024e6bd8u, this, 1u) != 0u) {
            botw::abi::call<void>(0x024e6cc4u, this);
            mFlag5A = 0u;
            return;
        }
    }

    if (botw::abi::call<u32>(0x024e6cd4u, this) != 0u)
        botw::abi::call<void>(0x024e6db0u, this);
    else
        botw::abi::call<void>(0x024e6fc0u, this);
    mFlag5A = 0u;
}

bool AssassinBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3ccu, 0x1048b3c8u, 0x100ccd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ccd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ccd20u>>(type);
}

bool AssassinBattle::init_(sead::Heap* heap) { return true; }

void AssassinBattle::leave_() {}

void AssassinBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mBattleBaseDist_s, "BattleBaseDist");
    getStaticParam(&mFirstAttackResetDist_s, "FirstAttackResetDist");
    getStaticParam(&mBattleDistOutDist_s, "BattleDistOutDist");
    getStaticParam(&mFirstAttackAngle_s, "FirstAttackAngle");
    getStaticParam(&mTiredDist_s, "TiredDist");
    getStaticParam(&mFirstAttackDist_s, "FirstAttackDist");
    getStaticParam(&mNearTiredOffset_s, "NearTiredOffset");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

BOTW_EXPORT(0x024e85a8, &AssassinBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024e6ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e6b28, &AssassinBattle::init_);
BOTW_EXPORT(0x024e7040, &AssassinBattle::enter_);
BOTW_EXPORT(0x024e8068, &AssassinBattle::leave_);
BOTW_EXPORT(0x024e806c, &AssassinBattle::loadParams_);

} // namespace uking::ai
