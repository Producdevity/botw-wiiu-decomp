// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendMessageBroadCast.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SendMessageBroadCast* SendMessageBroadCast::construct(SendMessageBroadCast* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<SendMessageBroadCast*>(detail::allocObject(0x44u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0239a0ecu, self, arg);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u32>(self, 0x0c, 0x10098de8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x18));

    void* actor = detail::readPtr(self, 0x0);
    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x24, detail::guestAddrOf(actor) + 0x3d4u);
    detail::writeField<u32>(self, 0x30, 0x10098d98u);
    detail::writeField<u32>(self, 0x28, 0x08000040u);
    detail::writeField<u32>(self, 0x30, 0x10098db0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x34));
    detail::writeField<u32>(self, 0x40, 0u);
    return self;
}

bool SendMessageBroadCast::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a42cu, 0x1048a430u, 0x10098dc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x10098d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098d58u>>(type);
}

bool SendMessageBroadCast::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0239a1acu, this, heap);
}

void SendMessageBroadCast::calc_() {
    botw::abi::call<void>(0x0239a214u, this);
    if (static_cast<s32>(*detail::ptrOf(mSendTiming_s)) == 1 &&
        !botw::abi::call<bool>(0x0378da88u, mTargetLink)) {
        botw::abi::call<void>(0x02957330u, detail::ptrOf(mActor), &mMsgId, mTargetLink);
    }
}

void SendMessageBroadCast::leave_() { botw::abi::tail_call<void>(0x0239a218u, this); }

void SendMessageBroadCast::loadParams_() {
    botw::abi::call<void>(0x0239a238u, this);
    getStaticParam(&mMsgType_s, "MsgType");
}

BOTW_EXPORT(0x0239aa8c, &SendMessageBroadCast::construct);
BOTW_EXPORT(0x0239ad6c, &SendMessageBroadCast::loadParams_);
BOTW_EXPORT(0x0239ac3c, &SendMessageBroadCast::init_);
BOTW_EXPORT(0x0239ad00, &SendMessageBroadCast::calc_);
BOTW_EXPORT(0x0239ad68, &SendMessageBroadCast::leave_);
BOTW_EXPORT(0x0239b12c, &SendMessageBroadCast::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
