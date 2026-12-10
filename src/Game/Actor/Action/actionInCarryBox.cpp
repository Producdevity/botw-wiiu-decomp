// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInCarryBox.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void InCarryBox::loadParams_() { getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox"); }

bool InCarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487facu, 0x10487fb0u, 0x10071bccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071bbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071bacu>>(type);
}

void InCarryBox::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x14);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x18);
    if ((((val_2 & 1u) ^ 1u) & 0xffu) == 0u) {
        botw::abi::call<void>(0x02a0cc4cu, val_1, detail::ptrOf(mActor));
        detail::setFinished(this);
        return;
    }
    botw::abi::call<void>(0x02a0ddf0u, val_1, detail::ptrOf(mActor));
    u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x03196510u, res_3);
}

BOTW_EXPORT(0x022a80b8, &InCarryBox::calc_);
BOTW_EXPORT(0x022a7f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a82e0, &InCarryBox::loadParams_);
BOTW_EXPORT(0x022a8614, &InCarryBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
