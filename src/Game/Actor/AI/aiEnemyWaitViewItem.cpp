#include "Game/Actor/AI/aiEnemyWaitViewItem.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WaitViewProcLinkView {
    gptr<void> mProcMgr;
    be<s32> mId;
    u8 mFlag8;
    u8 mPad9[3];
};
BOTW_CHECK_SIZE(WaitViewProcLinkView, 0xc);

struct WaitViewActorLink {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(WaitViewActorLink, 0xc);

struct WaitViewMtx {
    BOTW_PAD(0x0, 0xc);
    be<f32> mPosX;
    BOTW_PAD(0x10, 0xc);
    be<f32> mPosY;
    BOTW_PAD(0x20, 0xc);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(WaitViewMtx, mPosX, 0xc);
BOTW_CHECK_OFFSET(WaitViewMtx, mPosY, 0x1c);
BOTW_CHECK_OFFSET(WaitViewMtx, mPosZ, 0x2c);

struct MemberFnPtr {
    be<s16> delta;
    be<s16> index;
    be<u32> fn;
};
BOTW_CHECK_SIZE(MemberFnPtr, 0x8);

} // namespace

void EnemyWaitViewItem::calc_() {
    if (botw::abi::call<u32>(0x0378da88u, rawPtr(mTargetActor_d)) == 0u)
        aiSetFailed(this);

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0Cu, 25u);
    if (virtualCall<u32>(child, 0x0Cu, 5u) != 0u)
        botw::abi::call<void>(0x025fec54u, this, 0u);

    const auto* link_src = reinterpret_cast<const WaitViewProcLinkView*>(rawPtr(mTargetActor_d));
    botw::GuestLocal<WaitViewActorLink> link;
    link->mActor = nullptr;
    link->mFlag0 = 0u;
    link->mFlag8 = 0u;

    if (static_cast<s32>(link_src->mId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link_src->mProcMgr));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link_src->mProcMgr),
                                            static_cast<s32>(link_src->mId),
                                            static_cast<u32>(link_src->mFlag8));
        if (proc != nullptr) {
            const auto* type =
                sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f42f0u>::get();
            void* casted = (virtualCall<u32>(proc, 0xe8u, 0u, type) != 0u) ? proc : nullptr;
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), casted);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
    }

    const auto* mtx = botw::abi::call<const WaitViewMtx*>(0x030e3a9cu, link.ptr());
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = mtx->mPosX;
    pos->y = mtx->mPosY;
    pos->z = mtx->mPosZ;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100f4390u>("TargetPos"));
    while (child != nullptr) {
        if ((child->mFlags.getDirect() & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0Cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 29u, i);
                botw::GuestLocal<MemberFnPtr> fn_ptr;
                fn_ptr->delta = 0;
                fn_ptr->index = -1;
                fn_ptr->fn = 0x025ff4acu;
                botw::abi::call<void>(0x025ff7e4u, sub, pos.ptr(), key.ptr(), fn_ptr.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x025ff4acu, &child->mParams, pos.ptr(), key.ptr());
        if ((child->mFlags.getDirect() & 0x10u) == 0u)
            break;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 25u);
    }

    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

bool EnemyWaitViewItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bce0u, 0x1048bce4u, 0x100f42e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f42d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f42c0u>>(type);
}

bool EnemyWaitViewItem::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyWaitViewItem::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025fe40c, (&constructAiZero<EnemyWaitViewItem, kAiCtor, 0x100f43b0u>));
BOTW_EXPORT(0x025fe478, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025fef18, &EnemyWaitViewItem::calc_);
BOTW_EXPORT(0x025ff930, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ff96c, &aiPostLeave);
BOTW_EXPORT(0x025ff978, &EnemyWaitViewItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ffaa4, &EnemyWaitViewItem::isChangeable);

BOTW_EXPORT(0x025ffa40, &EnemyWaitViewItem::isFailed);

} // namespace uking::ai
