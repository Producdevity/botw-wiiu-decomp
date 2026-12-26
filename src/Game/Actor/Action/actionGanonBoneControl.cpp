// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBoneControl.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GanonBoneControl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f88u, 0x10488f8cu, 0x1005f648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f628u>>(type);
}

bool GanonBoneControl::init_(sead::Heap* heap) { return true; }

void GanonBoneControl::loadParams_() { getDynamicParam(&mIsBattleModeOn_d, "IsBattleModeOn"); }

bool GanonBoneControl::oneShot_() {
    botw::abi::call<void>(0x02b7580cu, detail::ptrOf(mActor));
    const u32 result = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), result);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsBattleModeOn_d), 0x0);
    if (val_2 == 0) {
        return true;
    }
    botw::abi::call<void>(0x0294c4d4u, detail::ptrOf(mActor), result, 0x1u, 0x1u);
    return true;
}

BOTW_EXPORT(0x0223ea6c, &GanonBoneControl::oneShot_);
BOTW_EXPORT(0x0223ef1c, &GanonBoneControl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0223ea18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223eae0, &GanonBoneControl::init_);
BOTW_EXPORT(0x0223eae8, &GanonBoneControl::loadParams_);

BOTW_EXPORT(0x0223e9ac, &constructAction<GanonBoneControl, 0x1005f670u>);

} // namespace uking::action
