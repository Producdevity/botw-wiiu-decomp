#include "Game/Actor/AI/aiPullOutTree.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10143f70u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct ActorLinkView {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    u8 pad[3]{};
};
BOTW_CHECK_SIZE(ActorLinkView, 0x0c);

} // namespace

PullOutTree* PullOutTree::construct(PullOutTree* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PullOutTree*>(detail::allocObject(0x6cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101440a0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);

    void* slot = detail::addOffset(self, 0x28);
    detail::writeField<u32>(slot, 0x00, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x04, 0x08000018u);
    detail::writeField<u8>(slot, 0x08, 0u);
    detail::writeGuestPtr(slot, 0x0c, 0x10143f80u);
    detail::writeGuestPtr(slot, 0x0c, 0x10143fb8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(slot, 0x10));
    detail::writeField<u32>(slot, 0x1c, 0u);
    detail::writeField<u32>(slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(slot, 0x10), detail::globalPtr(actor_addr),
                          0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(slot, 0x1c, 0u);

    void* link = detail::addOffset(self, 0x48);
    detail::writeGuestPtr(link, 0x20, 0x10143f98u);
    botw::abi::call<void>(0x0378dca0u, link);
    detail::writeField<u32>(link, 0x0c, 0xffffffffu);
    detail::writeField<u32>(link, 0x10, 0xffffffffu);
    detail::writeField<u32>(link, 0x14, 0u);
    detail::writeField<u32>(link, 0x18, 0u);
    detail::writeField<u8>(link, 0x1c, 0u);
    detail::writeGuestPtr(link, 0x20, 0x10143fd0u);
    return self;
}

void PullOutTree::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b38a6cu, mField28, rawPtr(mTargetActor_d), 1);
    if (botw::abi::call<bool>(0x02844c90u, this))
        botw::abi::call<void>(0x02844ce0u, this);
    else
        botw::abi::call<void>(0x02844d94u, this);
}

void PullOutTree::leave_() {
    mTreeLink.mFlag = 0;
    botw::abi::call<void>(0x0378da14u, &mTreeLink);
    virtualCall<void>(&mTreeLink, 0x20u, 2);

    if (botw::abi::call<u32>(0x0378db34u, rawPtr(mTargetActor_d)) == 0)
        return;

    botw::GuestLocal<ActorAcquireHandle> ref;
    ref->ptr4 = 0;
    ref->flag0 = 0;
    ref->flag8 = 0;

    auto* link = reinterpret_cast<ActorLinkView*>(rawPtr(mTargetActor_d));
    if (static_cast<s32>(link->id) == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* rawActor =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->id),
                                   static_cast<u32>(link->flag));
        if (rawActor != nullptr) {
            void* castActor = dynamicCast<ActorTypeNode>(rawActor, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), castActor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    botw::GuestLocal<be<u32>> msgId;
    *msgId = 0x08000019u;
    void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
    botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msgId.ptr(), 0, 0);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
}

void PullOutTree::loadParams_() {
    getStaticParam(&mTurnAng_s, "TurnAng");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool PullOutTree::handleMessage_(const ksys::Message* message) {
    if (mTreeLink.mFlag == 0u && msgType(*message) == 0x0800001au) {
        mTreeLink.mFlag = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(*message));
        auto* dst = reinterpret_cast<be<u32>*>(mTreeLink.mData + 0x0c);
        dst[0] = sender[0];
        dst[1] = sender[1];
        dst[2] = sender[2];
        dst[3] = sender[3];
        return true;
    }
    return false;
}

bool PullOutTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5e0u, 0x1048d5e4u, 0x10143f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143f40u>>(type);
}

BOTW_EXPORT(0x028448b0, &PullOutTree::construct);
BOTW_EXPORT(0x02844e48, &PullOutTree::enter_);
BOTW_EXPORT(0x0284553c, &PullOutTree::leave_);
BOTW_EXPORT(0x028456d8, &PullOutTree::loadParams_);
BOTW_EXPORT(0x0284585c, &PullOutTree::handleMessage_);
BOTW_EXPORT(0x02845ca4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02845ce0, &aiPostLeave);
BOTW_EXPORT(0x02845cf0, &PullOutTree::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
