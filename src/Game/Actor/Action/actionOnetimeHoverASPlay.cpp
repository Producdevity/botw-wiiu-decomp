// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeHoverASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OnetimeHoverASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895ccu, 0x104895c8u, 0x1008a654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x1008a644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x1008a634u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a614u>>(type);
}

bool OnetimeHoverASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a01c0u, this, heap);
}
void OnetimeHoverASPlay::leave_() { botw::abi::tail_call<void>(0x022a02a8u, this); }

void OnetimeHoverASPlay::loadParams_() {
    botw::abi::call<void>(0x022a02acu, this);
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASName_s, "ASName");
}

void OnetimeHoverASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022a01c4u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x2c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    u8 val_2 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_2 & 0xfffffffbu)));
}

void OnetimeHoverASPlay::calc_() {
    botw::abi::call<void>(0x022a01fcu, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

bool OnetimeHoverASPlay::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x02343eb4, &OnetimeHoverASPlay::enter_);
BOTW_EXPORT(0x02343f20, &OnetimeHoverASPlay::calc_);
BOTW_EXPORT(0x023441c0, &OnetimeHoverASPlay::isFinished);
BOTW_EXPORT(0x02343f70, &OnetimeHoverASPlay::loadParams_);
BOTW_EXPORT(0x02343eb0, &OnetimeHoverASPlay::init_);
BOTW_EXPORT(0x02343f6c, &OnetimeHoverASPlay::leave_);
BOTW_EXPORT(0x02343e5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x02344080, &OnetimeHoverASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
