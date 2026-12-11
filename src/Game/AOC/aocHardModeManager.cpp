// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/AOC/aocHardModeManager.h"

#include "utility/aglParameter.h"

namespace uking::aoc {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kHardModeMgrInstance = 0x1046ce34u;
static constexpr u32 kHasConnectedCalcParent = 0x030e29d8u;
static constexpr u32 kAcquireConnectedCalcParent = 0x030e2e4cu;
static constexpr u32 kAccessorDtor = 0x031f9d70u;
static constexpr u32 kAccessorHasTag = 0x030e0790u;
static constexpr u32 kIsTestOfStrengthShrine = 0x03169d70u;
static constexpr u32 kAccessorGetProfile = 0x030e04c8u;
static constexpr u32 kAccessorGetName = 0x030e0578u;
static constexpr u32 kTagIsMasterModeDamageMultiplierActor = 0x49b834f7u;
static constexpr u32 kTagAncientGuardTarget = 0x3a61e2a9u;
#endif

[[maybe_unused]] void destroyHardModeSafeString(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0u)
        botw::abi::tail_call<void>(agl::utl::kOperatorDelete, self);
}

[[maybe_unused]] sead::SafeString* constructHardModeSafeString(sead::SafeString* self,
                                                               const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

[[maybe_unused]] bool isHardModeSafeStringEmpty(const sead::SafeString* self) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    return static_cast<u8>(*self->cstr()) == nul;
#else
    return self->cstr()[0] == '\0';
#endif
}

[[maybe_unused]] bool safeStringEquals(const sead::SafeString* lhs, const sead::SafeString* rhs) {
#if BOTW_GUEST_LAYOUT
    u32 fn1 = *botw::guest_to_host<be<u32>>(lhs->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn1, lhs);
    u32 fn2 = *botw::guest_to_host<be<u32>>(lhs->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn2, lhs);
    const char* a = lhs->cstr();
    u32 fn3 = *botw::guest_to_host<be<u32>>(rhs->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(fn3, rhs);
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    for (s32 i = 0; i <= 0x80000; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
#else
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    for (s32 i = 0; i <= 0x80000; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == '\0')
            return true;
    }
    return false;
#endif
}

[[maybe_unused]] bool safeStringEqualsLit(const sead::SafeString* lhs, const char* lit) {
    botw::GuestLocal<sead::SafeString> rhs(botw::guest_rodata_cstr(lit));
    return safeStringEquals(lhs, rhs.ptr());
}

} // namespace

bool HardModeManager::shouldApplyMasterModeDamageMultiplier(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (!static_cast<void*>(accessor.mProc))
        return false;

#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<ksys::act::ActorLinkConstDataAccess> parent;
    parent->mUnknown8 = 0;
    parent->mUnknown0 = 0;
    parent->mProc = nullptr;

    if (botw::abi::call<bool>(kHasConnectedCalcParent, &accessor) &&
        botw::abi::call<bool>(kAcquireConnectedCalcParent, &accessor, parent.ptr())) {
        const bool ret = botw::abi::call<bool>(0x0316bee8u, parent.ptr());
        botw::abi::call<void>(kAccessorDtor, parent.ptr(), 2u);
        return ret;
    }

    if (botw::abi::call<bool>(kAccessorHasTag, &accessor, kTagIsMasterModeDamageMultiplierActor)) {
        botw::abi::call<void>(kAccessorDtor, parent.ptr(), 2u);
        return true;
    }

    if (HardModeManager* inst = *botw::guest_to_host<gptr<HardModeManager>>(kHardModeMgrInstance)) {
        if (botw::abi::call<bool>(kIsTestOfStrengthShrine, inst) &&
            botw::abi::call<bool>(kAccessorHasTag, &accessor, kTagAncientGuardTarget)) {
            botw::abi::call<void>(kAccessorDtor, parent.ptr(), 2u);
            return true;
        }
    }

    const auto* profile = botw::abi::call<const sead::SafeString*>(kAccessorGetProfile, &accessor);
    const auto* name = botw::abi::call<const sead::SafeString*>(kAccessorGetName, &accessor);

    bool result = false;
    if (safeStringEqualsLit(profile, "LastBoss") || safeStringEqualsLit(profile, "SiteBoss")) {
        result = true;
    } else if (safeStringEqualsLit(name, "Enemy_GanonBeast") ||
               safeStringEqualsLit(name, "GanonShockWave") ||
               safeStringEqualsLit(name, "EnemyGanonShockWave") ||
               safeStringEqualsLit(name, "GanonSeaOfFlame") ||
               safeStringEqualsLit(name, "GanonFlameBall") ||
               safeStringEqualsLit(name, "GanonPillarOfFlame") ||
               safeStringEqualsLit(name, "GanonNormalArrow") ||
               safeStringEqualsLit(name, "GanonSpearForThrowing") ||
               safeStringEqualsLit(name, "CurseGanonBeam") ||
               safeStringEqualsLit(name, "GanonBeam") ||
               safeStringEqualsLit(name, "GanonIceBullet") ||
               safeStringEqualsLit(name, "GanonThunder") ||
               safeStringEqualsLit(name, "GanonIronPile") ||
               safeStringEqualsLit(name, "GanonTornado") ||
               safeStringEqualsLit(name, "GanonBeastBeam") ||
               safeStringEqualsLit(name, "SiteBossSeaOfFlame") ||
               safeStringEqualsLit(name, "SiteBossSeaOfFlameRotate") ||
               safeStringEqualsLit(name, "SiteBossFlameBall") ||
               safeStringEqualsLit(name, "SiteBossBigFlameBall") ||
               safeStringEqualsLit(name, "SiteBossPillarOfFlame") ||
               safeStringEqualsLit(name, "SiteBossWearFlame") ||
               safeStringEqualsLit(name, "SiteBossDrawingFlameTornado") ||
               safeStringEqualsLit(name, "SiteBossGaleArrow") ||
               safeStringEqualsLit(name, "SiteBossNormalArrow") ||
               safeStringEqualsLit(name, "SiteBossSpearForThrowing") ||
               safeStringEqualsLit(name, "SiteBossReflectArrow") ||
               safeStringEqualsLit(name, "ArrowRainChild") ||
               safeStringEqualsLit(name, "SiteBossSpearIceBullet") ||
               safeStringEqualsLit(name, "SiteBossTornado") ||
               safeStringEqualsLit(name, "LastBossThunder") ||
               safeStringEqualsLit(name, "Enemy_Assassin_Senior") ||
               safeStringEqualsLit(name, "AssassinRockBall") ||
               safeStringEqualsLit(name, "AssassinIronBall")) {
        result = true;
    }

    botw::abi::call<void>(kAccessorDtor, parent.ptr(), 2u);
    return result;
#else
    return false;
#endif
}

BOTW_EXPORT(0x0316bee8, &HardModeManager::shouldApplyMasterModeDamageMultiplier);
BOTW_EXPORT(0x0316e188, &destroyHardModeSafeString);
BOTW_EXPORT(0x0316e1d8, &safeStringEquals);
BOTW_EXPORT(0x0316e2c0, &isHardModeSafeStringEmpty);
BOTW_EXPORT(0x0316e2e0, &constructHardModeSafeString);

} // namespace uking::aoc
