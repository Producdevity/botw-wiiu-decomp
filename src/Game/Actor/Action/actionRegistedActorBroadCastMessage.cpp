// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRegistedActorBroadCastMessage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct BroadcastActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(BroadcastActorRef, 0x0c);

struct BroadcastTransceiverId {
    be<u32> mLo{};
    be<u32> mHi{};
};
BOTW_CHECK_SIZE(BroadcastTransceiverId, 0x08);

struct BroadcastActorView {
    BOTW_PAD(0x00, 0x3d4);
    u8 mTransceiver[0x10];
};
BOTW_CHECK_OFFSET(BroadcastActorView, mTransceiver, 0x3d4);

} // namespace

bool RegistedActorBroadCastMessage::handleMessage_(const ksys::Message& message) {
    if (botw::abi::call<u32>(0x02b0f8b8u, detail::fieldPtr(this, 0x10), &message) != 0)
        return true;

    for (u32 i = 0; i < 32u; ++i) {
        auto* link = &mLinks[i];
        if (botw::abi::call<u32>(0x0378da88u, link) == 0)
            continue;

        botw::GuestLocal<BroadcastActorRef> actor_ref;
        actor_ref->mFlag8 = 0;
        actor_ref->mPtr4 = nullptr;
        actor_ref->mFlag0 = 0;

        if (static_cast<s32>(link->mId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mPool));
            void* obj =
                botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mPool),
                                       static_cast<s32>(link->mId), static_cast<u8>(link->mFlag8));
            if (obj != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10091fecu);
                }
                if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0)
                    obj = nullptr;
                botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), obj);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), nullptr);
        }

        const auto* sender_id =
            detail::vcallAt<const BroadcastTransceiverId*>(&message, 0x00, 0x14);
        const auto* target_id =
            botw::abi::call<const BroadcastTransceiverId*>(0x030e0414u, actor_ref.ptr());
        if (static_cast<u32>(sender_id->mLo) != static_cast<u32>(target_id->mLo) ||
            static_cast<u32>(sender_id->mHi) != static_cast<u32>(target_id->mHi)) {
            auto* actor = reinterpret_cast<BroadcastActorView*>(detail::ptrOf(mActor));
            const auto* recv_id =
                botw::abi::call<const BroadcastTransceiverId*>(0x030e0414u, actor_ref.ptr());
            const void* msg_type = detail::vcallAt<const void*>(&message, 0x00, 0x24);
            const void* msg_data = detail::vcallAt<const void*>(&message, 0x00, 0x2c);
            detail::vcallAt<void>(actor->mTransceiver, 0x08, 0x1c, recv_id, msg_type, msg_data, 1u);
        }

        botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
    }
    return true;
}

bool RegistedActorBroadCastMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a200u, 0x1048a204u, 0x1009200cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a1f0u, 0x1048a1f4u, 0x10091ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091fccu>>(type);
}

bool RegistedActorBroadCastMessage::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02371a44u, this, heap);
}
void RegistedActorBroadCastMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02371a4cu, this, params);
}
void RegistedActorBroadCastMessage::calc_() { botw::abi::tail_call<void>(0x02371a5cu, this); }
void RegistedActorBroadCastMessage::leave_() { botw::abi::tail_call<void>(0x02371a64u, this); }
void RegistedActorBroadCastMessage::loadParams_() { botw::abi::tail_call<void>(0x02371a68u, this); }

BOTW_EXPORT(0x02371170, &RegistedActorBroadCastMessage::init_);
BOTW_EXPORT(0x02371174, &RegistedActorBroadCastMessage::enter_);
BOTW_EXPORT(0x02371178, &RegistedActorBroadCastMessage::calc_);
BOTW_EXPORT(0x0237117c, &RegistedActorBroadCastMessage::leave_);
BOTW_EXPORT(0x02371180, &RegistedActorBroadCastMessage::loadParams_);
BOTW_EXPORT(0x02371184, &RegistedActorBroadCastMessage::handleMessage_);
BOTW_EXPORT(0x0237111c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023719e4u>);
BOTW_EXPORT(0x02371468, &RegistedActorBroadCastMessage::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x023710b8,
    &constructActionWithPad<RegistedActorBroadCastMessage, 0x10092024u, 0x0237196cu, 0x294u>);

} // namespace uking::action
