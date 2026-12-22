// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearchHorse.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

EnemySearchHorse* EnemySearchHorse::construct(EnemySearchHorse* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<EnemySearchHorse*>(kOperatorNew, 0xc4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100f1d04u);
    self->mRepathTime_s = nullptr;
    self->mSearchDist_s = nullptr;
    self->mRideRadius_s = nullptr;
    self->mNoWeaponRiding_s = nullptr;
    auto* base = reinterpret_cast<u8*>(self);
    botw::abi::call<void>(0x0378dca0u, base + 0x30u);

    for (u32 off = 0x3cu; off <= 0x48u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0420cbd8u, base + 0x4cu, 8u, 0x0cu, 0x025efdc4u);
    fieldAt<be<u32>>(self, 0x3cu) = botw::host_to_guest(base + 0x4cu);
    fieldAt<be<u32>>(self, 0x40u) = 8u;
    fieldAt<be<u32>>(self, 0x44u) = 0u;
    fieldAt<be<u32>>(self, 0x48u) = 0u;

    const f32 init_f = static_cast<f32>(botw::global_at<be<f32>, 0x100f1c18u>());
    fieldAt<sead::Vector3f>(self, 0xacu) = sead::Vector3f{init_f, init_f, init_f};
    botw::abi::call<void>(0x0378dca0u, base + 0xb8u);
#else
    (void)arg;
#endif
    return self;
}

bool EnemySearchHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be2cu, 0x1048be30u, 0x100f1ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f1b88u>>(type);
}

bool EnemySearchHorse::init_(sead::Heap* heap) { return true; }

void EnemySearchHorse::leave_() {}

void EnemySearchHorse::loadParams_() {
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mRideRadius_s, "RideRadius");
    getStaticParam(&mNoWeaponRiding_s, "NoWeaponRiding");
}

BOTW_EXPORT(0x025ee060, &EnemySearchHorse::construct);
BOTW_EXPORT(0x025f0130, &EnemySearchHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ee260, &EnemySearchHorse::init_);
BOTW_EXPORT(0x025efa7c, &EnemySearchHorse::leave_);
BOTW_EXPORT(0x025efa80, &EnemySearchHorse::loadParams_);

} // namespace uking::ai
