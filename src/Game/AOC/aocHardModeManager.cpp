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
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kSafeStringCstr = 0x0316e19cu;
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

[[maybe_unused]] bool safeStringStartsWithLit(const sead::SafeString* self, const char* prefix) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const char* s = self->cstr();
    const char* p = botw::guest_rodata_cstr(prefix);
    for (s32 i = 0;; ++i) {
        const u8 cp = static_cast<u8>(p[i]);
        if (cp == nul)
            return true;
        if (static_cast<u8>(s[i]) != cp)
            return false;
    }
#else
    const char* s = self->cstr();
    for (s32 i = 0; prefix[i] != '\0'; ++i) {
        if (s[i] != prefix[i])
            return false;
    }
    return true;
#endif
}

} // namespace

bool HardModeManager::isTestOfStrengthShrine() const {
    if (!safeStringEqualsLit(&mMapType, "CDungeon"))
        return false;

    if (safeStringStartsWithLit(&mMapName, "Dungeon07") ||
        safeStringStartsWithLit(&mMapName, "Dungeon08")) {
        return true;
    }

    return safeStringEqualsLit(&mMapName, "Dungeon135");
}

bool HardModeManager::rankUpEnemy(const sead::SafeString& actor_name, const ksys::map::Object& obj,
                                  gptr<const char>* new_name) const {
    if ((static_cast<u16>(obj.mFlags) & ksys::map::Object::kFlagHasUniqueName) != 0u ||
        (static_cast<u8>(obj.mHardModeFlags) & ksys::map::Object::kHardModeFlagDisableRankup) !=
            0u) {
        return false;
    }

    if (!safeStringStartsWithLit(&actor_name, "Enemy"))
        return false;

#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<bool>(kIsTestOfStrengthShrine, this))
        return false;
#else
    if (isTestOfStrengthShrine())
        return false;
#endif

    botw::GuestLocal<sead::SafeString> next(botw::guest_rodata_cstr(""));

    if (!safeStringStartsWithLit(&actor_name, "Enemy")) {
        destroyHardModeSafeString(next.ptr(), 2u);
        return false;
    }

    const char* replacement = nullptr;
    if (safeStringEqualsLit(&actor_name, "Enemy_Assassin_Junior"))
        replacement = "Enemy_Assassin_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Assassin_Middle"))
        replacement = "Enemy_Assassin_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Assassin_Shooter_Junior"))
        replacement = "Enemy_Assassin_Shooter_Azito_Junior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Junior"))
        replacement = "Enemy_Bokoblin_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Middle"))
        replacement = "Enemy_Bokoblin_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Senior"))
        replacement = "Enemy_Bokoblin_Dark";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Dark"))
        replacement = "Enemy_Bokoblin_Gold";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Guard_Junior"))
        replacement = "Enemy_Bokoblin_Guard_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Guard_Junior_Ambush"))
        replacement = "Enemy_Bokoblin_Guard_Middle_Ambush";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Guard_Junior_TreeHouseTop"))
        replacement = "Enemy_Bokoblin_Guard_Middle_TreeHouseTop";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Bokoblin_Guard_Junior_Ambush"))
        replacement = "Enemy_Bokoblin_Guard_Middle_Ambush";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Electric_Junior"))
        replacement = "Enemy_Chuchu_Electric_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Electric_Middle"))
        replacement = "Enemy_Chuchu_Electric_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Fire_Junior"))
        replacement = "Enemy_Chuchu_Fire_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Fire_Middle"))
        replacement = "Enemy_Chuchu_Fire_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Ice_Junior"))
        replacement = "Enemy_Chuchu_Ice_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Ice_Middle"))
        replacement = "Enemy_Chuchu_Ice_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Junior"))
        replacement = "Enemy_Chuchu_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Chuchu_Middle"))
        replacement = "Enemy_Chuchu_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Giant_Junior"))
        replacement = "Enemy_Giant_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Giant_Middle"))
        replacement = "Enemy_Giant_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Golem_Junior"))
        replacement = "Enemy_Golem_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Golem_Middle"))
        replacement = "Enemy_Golem_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Guardian_Mini_Baby"))
        replacement = "Enemy_Guardian_Mini_Junior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Guardian_Mini_Junior"))
        replacement = "Enemy_Guardian_Mini_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Guardian_Mini_Middle"))
        replacement = "Enemy_Guardian_Mini_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Guardian_Mini_Junior_DetachLineBeam"))
        replacement = "Enemy_Guardian_Mini_Middle_DetachLineBeam";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Junior"))
        replacement = "Enemy_Lizalfos_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Middle"))
        replacement = "Enemy_Lizalfos_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Senior"))
        replacement = "Enemy_Lizalfos_Dark";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Dark"))
        replacement = "Enemy_Lizalfos_Gold";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Guard_Junior"))
        replacement = "Enemy_Lizalfos_Guard_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Guard_Junior_LongVisibility"))
        replacement = "Enemy_Lizalfos_Guard_Middle_LongVisibility";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lizalfos_Junior_Guard_Ambush"))
        replacement = "Enemy_Lizalfos_Middle_Guard_Ambush";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lynel_Junior"))
        replacement = "Enemy_Lynel_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lynel_Middle"))
        replacement = "Enemy_Lynel_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lynel_Senior"))
        replacement = "Enemy_Lynel_Dark";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Lynel_Dark"))
        replacement = "Enemy_Lynel_Gold";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Moriblin_Junior"))
        replacement = "Enemy_Moriblin_Middle";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Moriblin_Middle"))
        replacement = "Enemy_Moriblin_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Moriblin_Senior"))
        replacement = "Enemy_Moriblin_Dark";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Moriblin_Dark"))
        replacement = "Enemy_Moriblin_Gold";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Wizzrobe_Electric"))
        replacement = "Enemy_Wizzrobe_Electric_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Wizzrobe_Fire"))
        replacement = "Enemy_Wizzrobe_Fire_Senior";
    else if (safeStringEqualsLit(&actor_name, "Enemy_Wizzrobe_Ice"))
        replacement = "Enemy_Wizzrobe_Ice_Senior";

    if (replacement) {
        botw::GuestLocal<sead::SafeString> tmp(botw::guest_rodata_cstr(replacement));
#if BOTW_GUEST_LAYOUT
        botw::abi::call<sead::SafeString*>(kSafeStringAssign, next.ptr(), tmp.ptr());
#else
        *next.ptr() = *tmp.ptr();
#endif
    }

    if (isHardModeSafeStringEmpty(next.ptr())) {
        destroyHardModeSafeString(next.ptr(), 2u);
        return false;
    }

#if BOTW_GUEST_LAYOUT
    *new_name = botw::abi::call<const char*>(kSafeStringCstr, next.ptr());
#else
    *new_name = next->cstr();
#endif
    destroyHardModeSafeString(next.ptr(), 2u);
    return true;
}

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

BOTW_EXPORT(0x0213b3c0, &safeStringEquals);
BOTW_EXPORT(0x02294918, &safeStringEquals);
BOTW_EXPORT(0x02c3ef68, &safeStringEquals);
BOTW_EXPORT(0x02cc7b6c, &safeStringEquals);
BOTW_EXPORT(0x02cfe6a4, &safeStringEquals);
BOTW_EXPORT(0x02d78670, &safeStringEquals);
BOTW_EXPORT(0x02d81288, &safeStringEquals);
BOTW_EXPORT(0x02db44bc, &safeStringEquals);
BOTW_EXPORT(0x02dc3b30, &safeStringEquals);
BOTW_EXPORT(0x02ddbda4, &safeStringEquals);
BOTW_EXPORT(0x0306ba48, &safeStringEquals);
BOTW_EXPORT(0x030d24b4, &safeStringEquals);
BOTW_EXPORT(0x030f25fc, &safeStringEquals);
BOTW_EXPORT(0x030fe4bc, &safeStringEquals);
BOTW_EXPORT(0x0310940c, &safeStringEquals);
BOTW_EXPORT(0x03148690, &safeStringEquals);
BOTW_EXPORT(0x03169d70, &HardModeManager::isTestOfStrengthShrine);
BOTW_EXPORT(0x0316a00c, &HardModeManager::rankUpEnemy);
BOTW_EXPORT(0x0316bee8, &HardModeManager::shouldApplyMasterModeDamageMultiplier);
BOTW_EXPORT(0x0316e188, &destroyHardModeSafeString);
BOTW_EXPORT(0x0316e1d8, &safeStringEquals);
BOTW_EXPORT(0x0316e2c0, &isHardModeSafeStringEmpty);
BOTW_EXPORT(0x0316e2e0, &constructHardModeSafeString);
BOTW_EXPORT(0x03300178, &safeStringEquals);
BOTW_EXPORT(0x035e0280, &safeStringEquals);
BOTW_EXPORT(0x038383d8, &safeStringEquals);
BOTW_EXPORT(0x03853110, &safeStringEquals);
BOTW_EXPORT(0x0386c99c, &safeStringEquals);
BOTW_EXPORT(0x0388e304, &safeStringEquals);

} // namespace uking::aoc
