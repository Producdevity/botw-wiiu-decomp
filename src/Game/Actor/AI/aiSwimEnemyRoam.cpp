// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwimEnemyRoam.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

SwimEnemyRoam* SwimEnemyRoam::construct(SwimEnemyRoam* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SwimEnemyRoam*>(detail::allocObject(0x88u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x101629e8u);
    for (s32 off = 0x20; off < 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 val_0 = detail::readGlobal<u32>(0x10162930u);
    const u32 val_1 = detail::readGlobal<u32>(0x10162934u);
    for (s32 off = 0x30; off <= 0x48; off += 4)
        detail::writeField<u32>(self, off, val_0);
    detail::writeField<u32>(self, 0x7c, val_0);
    detail::writeField<u32>(self, 0x80, val_0);
    detail::writeField<u32>(self, 0x84, val_1);
    return self;
}

bool SwimEnemyRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd70u, 0x1048dd6cu, 0x10162920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162900u>>(type);
}

void SwimEnemyRoam::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

void SwimEnemyRoam::loadParams_() {
    getStaticParam(&mRoamRadius_s, "RoamRadius");
    getStaticParam(&mRoamRatio_s, "RoamRatio");
    getStaticParam(&mRoamXRadius_s, "RoamXRadius");
    getStaticParam(&mRoamZRadius_s, "RoamZRadius");
}

bool SwimEnemyRoam::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x029115f8, &SwimEnemyRoam::construct);
BOTW_EXPORT(0x029127bc, &SwimEnemyRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02911760, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02912330, &SwimEnemyRoam::leave_);
BOTW_EXPORT(0x02912338, &SwimEnemyRoam::loadParams_);

BOTW_EXPORT(0x02912878, &SwimEnemyRoam::isChangeable);

} // namespace uking::ai
