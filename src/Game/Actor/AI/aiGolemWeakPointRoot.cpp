#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGolemWeakPointRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GolemWeakPointRoot* GolemWeakPointRoot::construct(GolemWeakPointRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GolemWeakPointRoot*>(detail::allocObject(0x158u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0296da68u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10104144u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0xec), 3u, 0xcu, 0x02667028u);

    detail::writeGuestPtr(self, 0x130, 0x101040ccu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x110));
    detail::writeField<u32>(self, 0x11c, 0xffffffffu);
    detail::writeField<u32>(self, 0x120, 0xffffffffu);
    detail::writeField<u32>(self, 0x124, 0u);
    detail::writeField<u32>(self, 0x128, 0u);
    detail::writeField<u8>(self, 0x12c, 0u);
    detail::writeGuestPtr(self, 0x130, 0x101040fcu);

    detail::writeField<u32>(self, 0x140, 0u);
    detail::writeField<u32>(self, 0x144, 0u);
    detail::writeField<u32>(self, 0x148, 0u);
    detail::writeField<u32>(self, 0x14c, detail::guestAddrOf(detail::addOffset(self, 0x144)));
    detail::writeField<u32>(self, 0x150, 0u);
    detail::writeGuestPtr(self, 0x154, 0x10104134u);
    return self;
}

void GolemWeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296df70u, this, params);
    auto* actor = rawPtr(mActor);
    auto* view = actorView(actor);
    mStartPosX = static_cast<f32>(view->mPosX);
    mStartPosY = static_cast<f32>(view->mPosY);
    mStartPosZ = static_cast<f32>(view->mPosZ);
    botw::abi::call<void>(0x02c1b484u, actor, mField144);
    auto* parent = botw::abi::call<ksys::act::Actor*>(0x0378de50u, mParentLink, 0u, rawPtr(mActor));
    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101040bcu>;
    if (auto* target = dynamicCast<ActorType>(parent, 0xe8u)) {
        const f32 scale = virtualCall<f32>(target, 0xe8u, 138u);
        botw::abi::call<void>(0x037b13acu, rawPtr(mActor), scale);
    }
}

bool GolemWeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2c4u, 0x1048c2c8u, 0x101040ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x101040acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010409cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010408cu>>(type);
}

void GolemWeakPointRoot::loadParams_() { botw::abi::call<void>(0x0296edc0u, this); }

bool GolemWeakPointRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x080000aau) {
        fieldAt<u8>(this, 0x12cu) = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(msg));
        for (u32 i = 0; i < 4u; ++i)
            fieldAt<be<u32>>(this, 0x11cu + i * 4u) = sender[i];
        return true;
    }
    return botw::abi::call<bool>(0x0296ee94u, this, &msg);
}

BOTW_EXPORT(0x0266615c, &GolemWeakPointRoot::construct);
BOTW_EXPORT(0x02666568, &GolemWeakPointRoot::enter_);
BOTW_EXPORT(0x02667104, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02667140, &aiPostLeave);
BOTW_EXPORT(0x02667150, &GolemWeakPointRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026669e4, &GolemWeakPointRoot::loadParams_);
BOTW_EXPORT(0x026669e8, &GolemWeakPointRoot::handleMessage_);

} // namespace uking::ai
