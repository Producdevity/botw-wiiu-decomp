// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetRequestAttention.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SetRequestAttention::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a54cu, 0x1048a550u, 0x1009c264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c244u>>(type);
}

bool SetRequestAttention::init_(sead::Heap* heap) { return true; }

void SetRequestAttention::leave_() {}

void SetRequestAttention::loadParams_() {
    getStaticParam(&mIsOn_s, "IsOn");
    getStaticParam(&mIsAll_s, "IsAll");
    getStaticParam(&mAttName_s, "AttName");
}

void SetRequestAttention::calc_() {}

void SetRequestAttention::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsOn_s), 0x0);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsAll_s), 0x0);
    if (val_1 == 0) {
        if (val_2 == 0) {
            botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), &mAttName_s);
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            detail::setFinished(this);
            return;
        }
    } else {
        if (val_2 == 0) {
            botw::abi::call<void>(0x0339bd18u, detail::ptrOf(mActor), &mAttName_s);
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
            detail::setFinished(this);
            return;
        }
    }
}

BOTW_EXPORT(0x023a8fec, &SetRequestAttention::enter_);
BOTW_EXPORT(0x023a9200, &SetRequestAttention::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a8f90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a8fe4, &SetRequestAttention::init_);
BOTW_EXPORT(0x023a9088, &SetRequestAttention::leave_);
BOTW_EXPORT(0x023a908c, &SetRequestAttention::loadParams_);

BOTW_EXPORT(0x023a9084, &SetRequestAttention::calc_);

} // namespace uking::action
