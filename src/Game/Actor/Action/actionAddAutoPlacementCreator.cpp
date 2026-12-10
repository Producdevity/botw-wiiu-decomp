// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddAutoPlacementCreator.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487280u, 0x1048727cu, 0x10014e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10014e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10014e60u>>(type);
}

void AddAutoPlacementCreator::loadParams_() {
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mActorName_m, "ActorName");
    getMapUnitParam(&mShape_m, "Shape");
}

void AddAutoPlacementCreator::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x24);
    if (val_1 == 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x10463578u);
    if (gval_2 == nullptr) {
        detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
        return;
    } else {
        botw::abi::call<void>(0x029fcb58u, gval_2, detail::ptrOf(mActor));
        detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
        return;
    }
}

BOTW_EXPORT(0x020b4398, &AddAutoPlacementCreator::leave_);
BOTW_EXPORT(0x020b43ec, &AddAutoPlacementCreator::loadParams_);
BOTW_EXPORT(0x020b3f9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b4574, &AddAutoPlacementCreator::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
