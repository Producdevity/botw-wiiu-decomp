// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMagnetSubject.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerMagnetSubject::loadParams_() { getStaticParam(&mDRCEnergy_s, "DRCEnergy"); }

bool PlayerMagnetSubject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb0u, 0x10491050u, 0x101d41b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d41a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4178u>>(type);
}

bool PlayerMagnetSubject::isChangeable() const { return false; }

BOTW_EXPORT(0x02cb1334, &PlayerMagnetSubject::loadParams_);

BOTW_EXPORT(0x02cb162c, &PlayerMagnetSubject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb176c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb17c0, &PlayerMagnetSubject::isChangeable);

BOTW_EXPORT(0x02caffb4,
            &constructActionWithPad<PlayerMagnetSubject, 0x101d4264u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
