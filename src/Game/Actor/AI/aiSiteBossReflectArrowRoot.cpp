#include "Game/Actor/AI/aiSiteBossReflectArrowRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossReflectArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028cae1cu, this, heap);
}

void SiteBossReflectArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028caf1cu, this, params);

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10157d44u>;
    auto* site_boss = dynamicCast<SiteBossType>(rawPtr(mActor), 0xe8u);
    if (!site_boss || (reinterpret_cast<u8*>(site_boss) + 0xf04u) == nullptr) {
        setFailed();
        return;
    }

    mArrowCount = 0u;
    const be<u32> active_timer_bits = botw::global_at<be<u32>, 0x10157d64u>();
    const be<u32> inactive_timer_bits = botw::global_at<be<u32>, 0x10157d68u>();
    const u8* base_slots = reinterpret_cast<const u8*>(site_boss) + 0x1030u;

    for (u32 i = 0u; i < 20u; ++i) {
        const u8* slot = base_slots + i * 12u;
        bool resolved = false;

        if (botw::abi::call<u32>(0x0378da88u, slot) != 0u) {
            botw::GuestLocal<props::ActorHandle> link{};
            if (fieldAt<be<s32>>(slot, 4u) == -1) {
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
            } else {
                const u32 pool_id = static_cast<u32>(fieldAt<be<u32>>(slot, 0u));
                void* lock = botw::abi::call<void*>(0x0378d87cu, pool_id);
                void* proc = botw::abi::call<void*>(0x0378d8dcu, pool_id,
                                                    static_cast<u32>(fieldAt<be<u32>>(slot, 4u)),
                                                    fieldAt<u8>(slot, 8u));
                if (proc != nullptr) {
                    using ActorType =
                        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10157d04u>;
                    proc = dynamicCast<ActorType>(proc, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, link.ptr(), proc);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            }

            if (botw::abi::call<u32>(0x030e0facu, link.ptr()) != 0u) {
                mArrowCount = static_cast<u32>(mArrowCount) + 1u;
                mArrowInactiveFlags[i] = 0u;
                mArrowField320[i] = 0u;
                mArrowTimers[i] = active_timer_bits;
                resolved = true;
            }
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        }

        if (!resolved) {
            mArrowInactiveFlags[i] = 1u;
            mArrowField320[i] = 0u;
            mArrowTimers[i] = inactive_timer_bits;
        }
    }

    if (static_cast<u32>(mArrowCount) > 20u) {
        mArrowCount = 20u;
    } else if (static_cast<u32>(mArrowCount) == 0u) {
        setFinished();
    }
    mField388 = -1;
    mField38c = -1;
}

bool SiteBossReflectArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048daa8u, 0x1048daacu, 0x10157d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048daa0u, 0x1048daa4u, 0x10157cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157cd4u>>(type);
}

void SiteBossReflectArrowRoot::loadParams_() {
    botw::abi::call<void>(0x28cc020u, this);
    getDynamicParam(&mIsReflectAmongChild_d, "IsReflectAmongChild");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x028c3c90, &SiteBossReflectArrowRoot::loadParams_);
BOTW_EXPORT(0x028c3348, &SiteBossReflectArrowRoot::init_);
BOTW_EXPORT(0x028c334c, &SiteBossReflectArrowRoot::enter_);
BOTW_EXPORT(0x028c4eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c4ef0, &aiPostLeave);
BOTW_EXPORT(0x028c4f08, &SiteBossReflectArrowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
