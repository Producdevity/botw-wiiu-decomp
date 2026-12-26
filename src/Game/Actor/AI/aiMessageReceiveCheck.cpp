#include "Game/Actor/AI/aiMessageReceiveCheck.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

MessageReceiveCheck* MessageReceiveCheck::construct(MessageReceiveCheck* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<MessageReceiveCheck*>(kOperatorNew, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02761d18u, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x101272a8u);
    fieldAt<be<u32>>(self, 0x24u) = 0u;

    fieldAt<be<u32>>(self, 0x48u) = 0x10127248u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x28u);
    fieldAt<be<s32>>(self, 0x34u) = -1;
    fieldAt<be<s32>>(self, 0x38u) = -1;
    fieldAt<be<u32>>(self, 0x3cu) = 0u;
    fieldAt<be<u32>>(self, 0x40u) = 0u;
    fieldAt<u8>(self, 0x44u) = 0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x10127278u;

    const u32 actor = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x4cu) = actor + 0x3d4u;
    fieldAt<be<u32>>(self, 0x50u) = 0x08000040u;
    fieldAt<u8>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x10127230u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x5cu);
    fieldAt<be<u32>>(self, 0x68u) = 0u;
#else
    (void)arg;
#endif
    return self;
}

bool MessageReceiveCheck::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02761dd8u, this, heap);
}

void MessageReceiveCheck::leave_() { botw::abi::call<void>(0x02761f8cu, this); }

bool MessageReceiveCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc38u, 0x1048cc3cu, 0x10127268u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cc30u, 0x1048cc34u, 0x10127208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101271f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101271e8u>>(type);
}

bool MessageReceiveCheck::handleMessage_(const ksys::Message* message) {
    enum MsgType : u32 { MsgType_Link = 0, MsgType_Simple = 1 };
    constexpr u32 kLinkMessage = 0x08000045u;
    constexpr u32 kSimpleMessage = 0x08000004u;
    switch (static_cast<u32>(static_cast<s32>(*mMsgType_s))) {
    case MsgType_Link:
        return mLinkReceiver.receive(message, kLinkMessage);
    case MsgType_Simple:
        if (actor::getMessageType(message) != kSimpleMessage)
            return false;
        mIsReceived = 1;
        return true;
    default:
        return false;
    }
}

BOTW_EXPORT(0x02761574, &MessageReceiveCheck::construct);
BOTW_EXPORT(0x027617cc, &MessageReceiveCheck::init_);
BOTW_EXPORT(0x027618cc, &MessageReceiveCheck::leave_);
BOTW_EXPORT(0x02761a54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02761bb0, &aiPostLeave);
BOTW_EXPORT(0x02761bbc, &MessageReceiveCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02761924, &MessageReceiveCheck::handleMessage_);

} // namespace uking::ai
