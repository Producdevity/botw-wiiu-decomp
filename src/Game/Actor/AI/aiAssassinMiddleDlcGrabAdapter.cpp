#include "Game/Actor/AI/aiAssassinMiddleDlcGrabAdapter.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100d0df0u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

bool AssassinMiddleDlcGrabAdapter::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0291893cu, this, heap);
}

void AssassinMiddleDlcGrabAdapter::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02918944u, this, params);
    mIsMatched = 0u;
    botw::GuestLocal<ActorLinkLocal> ref{};
    ref.ptr()->acquired = 0u;
    ref.ptr()->flag = 0u;
    ref.ptr()->actor = 0u;

    auto* link = static_cast<ActorLinkData*>(rawPtr(mTargetLink));
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    auto* name = botw::abi::call<sead::SafeString*>(0x030e0578u, ref.ptr());
    virtualCall<void>(name, 0x4u, 2);
    virtualCall<void>(name, 0x4u, 2);
    const char* a = name->cstr();
    auto* target_str = botw::global_ptr_at<sead::SafeString, 0x104cd9d0u>();
    virtualCall<void>(target_str, 0x4u, 2);
    const char* b = target_str->cstr();

    bool eq = (a == b);
    if (!eq) {
        const char* p1 = name->cstr();
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(p1[i]);
            const u8 c2 = static_cast<u8>(b[i]);
            if (c1 != c2)
                break;
            if (c1 == 0u) {
                eq = true;
                break;
            }
        }
    }
    if (eq)
        mIsMatched = 1u;
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool AssassinMiddleDlcGrabAdapter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d8u, 0x1048b4dcu, 0x100d0d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d0u, 0x1048b4d4u, 0x100d0d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d0d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d0d48u>>(type);
}

bool AssassinMiddleDlcGrabAdapter::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool AssassinMiddleDlcGrabAdapter::isFailed() const {
    return forwardOrFlagBool<0x02u, 0x24u>(this);
}

BOTW_EXPORT(0x024ff484, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029188e8u>);
BOTW_EXPORT(0x024ff4d8, &AssassinMiddleDlcGrabAdapter::init_);
BOTW_EXPORT(0x024ff4dc, &AssassinMiddleDlcGrabAdapter::enter_);
BOTW_EXPORT(0x024fffd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02500010, &aiPostLeave);
BOTW_EXPORT(0x025000e4, &AssassinMiddleDlcGrabAdapter::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250001c, &AssassinMiddleDlcGrabAdapter::isFinished);
BOTW_EXPORT(0x02500080, &AssassinMiddleDlcGrabAdapter::isFailed);

} // namespace uking::ai
