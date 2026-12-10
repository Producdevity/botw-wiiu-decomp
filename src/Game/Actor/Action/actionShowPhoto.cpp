// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShowPhoto.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ShowPhoto::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool ShowPhoto::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a604u, 0x1048a608u, 0x1009e2ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e2ccu>>(type);
}

bool ShowPhoto::oneShot_() {
    void* ptr_1 = detail::readPtr(this, 0x10);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return true;
    }
    botw::abi::call<void>(0x0307da30u, &mActorName_d);
    return true;
}

BOTW_EXPORT(0x023b3f84, &ShowPhoto::oneShot_);
BOTW_EXPORT(0x023b3f30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b3fcc, &ShowPhoto::loadParams_);
BOTW_EXPORT(0x023b45a4, &ShowPhoto::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
