// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMimic.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool Mimic::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a90u, 0x10489a94u, 0x1007c448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1007c438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007c428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c408u>>(type);
}

void Mimic::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mMimicTime_s, "MimicTime");
    getStaticParam(&mMimicRate_s, "MimicRate");
    getStaticParam(&mMimicStartASName_s, "MimicStartASName");
    getStaticParam(&mMimicLoopASName_s, "MimicLoopASName");
    getStaticParam(&mMimicEndASName_s, "MimicEndASName");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

void Mimic::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    botw::abi::call<void>(0x022f62b8u, this);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
}

void Mimic::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);
    botw::abi::call<void>(0x022f6920u, this);
}

void Mimic::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mMimicryMaterial_a), 0x0);
    if (static_cast<s32>(val_1) < 0) {
        botw::abi::call<void>(0x02953114u, detail::ptrOf(mActor), 1u);
        botw::abi::call<void>(0x023fec98u, this);
        return;
    }
    botw::abi::call<void>(0x02953000u, detail::ptrOf(mActor), val_1, 0.0f);
    botw::abi::call<void>(0x02953114u, detail::ptrOf(mActor), 1u);
    botw::abi::call<void>(0x023fec98u, this);
}

BOTW_EXPORT(0x022f632c, &Mimic::enter_);
BOTW_EXPORT(0x022f6a54, &Mimic::calc_);
BOTW_EXPORT(0x022f6a88, &Mimic::leave_);
BOTW_EXPORT(0x022f6cfc, &Mimic::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022f6264, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f6ae4, &Mimic::loadParams_);

} // namespace uking::action
