#include "Game/Actor/AI/aiTargetActorGrabAdapter.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101647e8u>;

struct GrabLinkEntry {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(GrabLinkEntry, 0x0c);

struct GrabActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GrabActorRef, 0x0c);

struct GrabMtx34View {
    BOTW_PAD(0x00, 0x0c);
    be<f32> mPosX{};
    BOTW_PAD(0x10, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x20, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(GrabMtx34View, mPosX, 0x0c);
BOTW_CHECK_OFFSET(GrabMtx34View, mPosY, 0x1c);
BOTW_CHECK_OFFSET(GrabMtx34View, mPosZ, 0x2c);

struct GrabChildNodeView {
    BOTW_PAD(0x00, 0x04);
    u8 mSub4[0x07]{};
    u8 mFlags0B{};
};
BOTW_CHECK_OFFSET(GrabChildNodeView, mSub4, 0x04);
BOTW_CHECK_OFFSET(GrabChildNodeView, mFlags0B, 0x0b);

struct GrabMemberFnPtr {
    be<s16> mDelta{};
    be<s16> mIndex{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(GrabMemberFnPtr, 0x08);

} // namespace

void TargetActorGrabAdapter::calc_() {
    auto* child = vcallSelf<GrabChildNodeView*, 0xd4u>(this);
    auto* link = reinterpret_cast<GrabLinkEntry*>(rawPtr(mTargetLink20));

    botw::GuestLocal<GrabActorRef> ref;
    ref->mFlag0 = 0u;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;

    if (static_cast<s32>(link->mIndex) == -1) {
        botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mMgr));
        void* raw_target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mMgr), static_cast<s32>(link->mIndex),
                                   static_cast<u32>(link->mFlag));
        if (raw_target != nullptr) {
            void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    auto* mtx = botw::abi::call<GrabMtx34View*>(0x030e3a9cu, ref.ptr());
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = mtx->mPosX;
    pos->y = mtx->mPosY;
    pos->z = mtx->mPosZ;

    {
        botw::GuestLocal<sead::SafeString> key_pos(rodataStr<0x10164824u>("TargetPos"));
        GrabMemberFnPtr fn{};
        fn.mDelta = 0;
        fn.mIndex = -1;
        fn.mAddr = 0x02919054u;

        auto* node = child;
        do {
            if ((node->mFlags0B & 0x80u) != 0u) {
                const s32 count = virtualCall<s32>(node, 0x0cu, 23);
                for (s32 i = 0; i < count; ++i) {
                    void* sub = virtualCall<void*>(node, 0x0cu, 29, i);
                    botw::GuestLocal<GrabMemberFnPtr> fn_copy;
                    *fn_copy = fn;
                    botw::abi::call<void>(0x0291938cu, sub, pos.ptr(), key_pos.ptr(),
                                          fn_copy.ptr());
                }
                break;
            }
            botw::abi::call<void>(0x02919054u, node->mSub4, pos.ptr(), key_pos.ptr());
            if ((node->mFlags0B & 0x10u) == 0u)
                break;
            node = virtualCall<GrabChildNodeView*>(node, 0x0cu, 25);
        } while (node != nullptr);
    }

    {
        void* link_ptr = rawPtr(mTargetLink20);
        botw::GuestLocal<sead::SafeString> key_actor(rodataStr<0x10164818u>("TargetActor"));
        GrabMemberFnPtr fn{};
        fn.mDelta = 0;
        fn.mIndex = -1;
        fn.mAddr = 0x030ec3d8u;

        auto* node = child;
        do {
            if ((node->mFlags0B & 0x80u) != 0u) {
                const s32 count = virtualCall<s32>(node, 0x0cu, 23);
                for (s32 i = 0; i < count; ++i) {
                    void* sub = virtualCall<void*>(node, 0x0cu, 29, i);
                    botw::GuestLocal<GrabMemberFnPtr> fn_copy;
                    *fn_copy = fn;
                    botw::abi::call<void>(0x029194d8u, sub, link_ptr, key_actor.ptr(),
                                          fn_copy.ptr());
                }
                break;
            }
            botw::abi::call<void>(0x030ec3d8u, node->mSub4, link_ptr, key_actor.ptr());
            if ((node->mFlags0B & 0x10u) == 0u)
                break;
            node = virtualCall<GrabChildNodeView*>(node, 0x0cu, 25);
        } while (node != nullptr);
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool TargetActorGrabAdapter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4d0u, 0x1048b4d4u, 0x101647d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101647c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101647b8u>>(type);
}

bool TargetActorGrabAdapter::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool TargetActorGrabAdapter::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0291887c, (&constructAiZero<TargetActorGrabAdapter, kAiCtor, 0x10164844u>));
BOTW_EXPORT(0x029188e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02918b54, &TargetActorGrabAdapter::calc_);
BOTW_EXPORT(0x02919624, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02919660, &aiPostLeave);
BOTW_EXPORT(0x0291966c, &TargetActorGrabAdapter::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02919728, &TargetActorGrabAdapter::isFinished);
BOTW_EXPORT(0x0291978c, &TargetActorGrabAdapter::isFailed);

} // namespace uking::ai
