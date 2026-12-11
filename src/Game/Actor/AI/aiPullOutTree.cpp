#include "Game/Actor/AI/aiPullOutTree.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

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

bool PullOutTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5e0u, 0x1048d5e4u, 0x10143f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143f40u>>(type);
}

BOTW_EXPORT(0x02844e48, &PullOutTree::enter_);
BOTW_EXPORT(0x0284553c, &PullOutTree::leave_);
BOTW_EXPORT(0x028456d8, &PullOutTree::loadParams_);
BOTW_EXPORT(0x02845ca4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02845ce0, &aiPostLeave);
BOTW_EXPORT(0x02845cf0, &PullOutTree::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
