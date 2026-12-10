// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNeckSpin.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NeckSpin::loadParams_() {
    botw::abi::call<void>(0x023fe630u, this); // base::loadParams_
    getStaticParam(&mSpinSpeed_s, "SpinSpeed");
    getStaticParam(&mNeckUDAngle_s, "NeckUDAngle");
}

bool NeckSpin::init_(sead::Heap* heap) { return true; }

bool NeckSpin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487964u, 0x10487968u, 0x10080c44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x10080c34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10080c24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10080c14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080bf4u>>(type);
}

void NeckSpin::leave_() {
    botw::abi::call<void>(0x029509acu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x023fe894u, this);
}

BOTW_EXPORT(0x02309b60, &NeckSpin::leave_);
BOTW_EXPORT(0x02309b98, &NeckSpin::loadParams_);

BOTW_EXPORT(0x02309a80, &NeckSpin::init_);
BOTW_EXPORT(0x02309d64, &NeckSpin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
