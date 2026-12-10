// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindWithAS.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ArmorBindWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbd4u, 0x10492900u, 0x102999bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x102999acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029999cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029998cu>>(type);
}

void ArmorBindWithAS::loadParams_() {
    botw::abi::call<void>(0x0325ff5cu, this);
    getDynamicParam(&mASName_d, "ASName");
}

void ArmorBindWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0325f828u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0370d704u, val_1, &mASName_d);
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x0370dcf8u, val_1, &mASName_d, 0u, 1u, 1u, -1.0f, -1.0f);
}

void ArmorBindWithAS::leave_() {
    botw::abi::call<void>(0x0325fd38u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0370d704u, val_1, &mASName_d);
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x0370d910u, val_1, 0u, 1u, 1u);
}

BOTW_EXPORT(0x03260d68, &ArmorBindWithAS::enter_);
BOTW_EXPORT(0x03260de4, &ArmorBindWithAS::leave_);
BOTW_EXPORT(0x03260e50, &ArmorBindWithAS::loadParams_);
BOTW_EXPORT(0x03260d14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0325f420u>);
BOTW_EXPORT(0x03261004, &ArmorBindWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
