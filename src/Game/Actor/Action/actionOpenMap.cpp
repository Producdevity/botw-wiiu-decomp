// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMap.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void OpenMap::loadParams_() {
    getDynamicParam(&mScaleLevel_d, "ScaleLevel");
    getDynamicParam(&mWorldPos_d, "WorldPos");
}

bool OpenMap::init_(sead::Heap* heap) { return true; }

bool OpenMap::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a014u, 0x1048a018u, 0x1008c65cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c64cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c63cu>>(type);
}

bool OpenMap::oneShot_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mScaleLevel_d), 0x0);
    botw::abi::call<void>(0x030779c0u, detail::ptrOf(mWorldPos_d), val_1);
    return true;
}

BOTW_EXPORT(0x0234ee08, &OpenMap::oneShot_);
BOTW_EXPORT(0x0234ee40, &OpenMap::loadParams_);

BOTW_EXPORT(0x0234ed44, &constructAction<OpenMap, 0x1008c698u>);
BOTW_EXPORT(0x0234edb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234ee38, &OpenMap::init_);
BOTW_EXPORT(0x0234f70c, &OpenMap::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
