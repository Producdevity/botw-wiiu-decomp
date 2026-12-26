// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendPlayerNoticeMessage.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SendPlayerNoticeMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a444u, 0x1048a448u, 0x10099178u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a43cu, 0x1048a440u, 0x10099168u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x10099148u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10099138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10099128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10099118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10099108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100990f8u>>(type);
}

bool SendPlayerNoticeMessage::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0239b508u, this, heap);
}
void SendPlayerNoticeMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0239b510u, this, params);
}
void SendPlayerNoticeMessage::calc_() { botw::abi::tail_call<void>(0x0239b58cu, this); }
void SendPlayerNoticeMessage::leave_() { botw::abi::tail_call<void>(0x0239b590u, this); }
void SendPlayerNoticeMessage::loadParams_() { botw::abi::tail_call<void>(0x0239b594u, this); }

bool SendPlayerNoticeMessage::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0239bf84, &SendPlayerNoticeMessage::isFinished);
BOTW_EXPORT(0x0239bacc, &SendPlayerNoticeMessage::init_);
BOTW_EXPORT(0x0239bad0, &SendPlayerNoticeMessage::enter_);
BOTW_EXPORT(0x0239bad4, &SendPlayerNoticeMessage::calc_);
BOTW_EXPORT(0x0239bad8, &SendPlayerNoticeMessage::leave_);
BOTW_EXPORT(0x0239badc, &SendPlayerNoticeMessage::loadParams_);
BOTW_EXPORT(0x0239ba78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0239b494u>);
BOTW_EXPORT(0x0239bfd4, &SendPlayerNoticeMessage::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0239ba14,
            &constructActionWithPad<SendPlayerNoticeMessage, 0x1009919cu, 0x0239b2d4u, 0x60u>);

} // namespace uking::action
