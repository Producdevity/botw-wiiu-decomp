// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartShiekSensorGaugeDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StartShiekSensorGaugeDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a960u, 0x1048a964u, 0x100a925cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a924cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a923cu>>(type);
}

bool StartShiekSensorGaugeDemo::init_(sead::Heap* heap) { return true; }

void StartShiekSensorGaugeDemo::leave_() {}

void StartShiekSensorGaugeDemo::loadParams_() { getDynamicParam(&mReactionNum_d, "ReactionNum"); }

void StartShiekSensorGaugeDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x14, static_cast<u32>(0u));
}

void StartShiekSensorGaugeDemo::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x14);
    if (static_cast<s32>(val_1) != 1) {
        if (val_1 != 0) {
            return;
        }
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mReactionNum_d), 0x0);
        botw::abi::call<void>(0x0307ddd8u, val_2);
        u32 val_3 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(this, 0x14, static_cast<u32>((val_3 + 1u)));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0307de20u, this);
        if (res_4 != 0) {
            u32 val_5 = detail::readField<u32>(this, 0x14);
            if (val_5 != 0) {
                return;
            }
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mReactionNum_d), 0x0);
            botw::abi::call<void>(0x0307ddd8u, val_6);
            u32 val_7 = detail::readField<u32>(this, 0x14);
            detail::writeField<u32>(this, 0x14, static_cast<u32>((val_7 + 1u)));
            return;
        } else {
            detail::setFinished(this);
            u32 val_8 = detail::readField<u32>(this, 0x14);
            if (val_8 != 0) {
                return;
            }
            u32 val_9 = detail::readField<u32>(detail::ptrOf(mReactionNum_d), 0x0);
            botw::abi::call<void>(0x0307ddd8u, val_9);
            u32 val_10 = detail::readField<u32>(this, 0x14);
            detail::writeField<u32>(this, 0x14, static_cast<u32>((val_10 + 1u)));
            return;
        }
    }
}

BOTW_EXPORT(0x023f90b8, &StartShiekSensorGaugeDemo::enter_);
BOTW_EXPORT(0x023f90c4, &StartShiekSensorGaugeDemo::calc_);
BOTW_EXPORT(0x023f9724, &StartShiekSensorGaugeDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023f905c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f90b0, &StartShiekSensorGaugeDemo::init_);
BOTW_EXPORT(0x023f9130, &StartShiekSensorGaugeDemo::leave_);
BOTW_EXPORT(0x023f9134, &StartShiekSensorGaugeDemo::loadParams_);

} // namespace uking::action
