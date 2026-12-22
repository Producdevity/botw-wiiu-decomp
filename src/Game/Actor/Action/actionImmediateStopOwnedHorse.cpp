// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionImmediateStopOwnedHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

} // namespace

bool ImmediateStopOwnedHorse::oneShot_() {
    if (void* player = botw::abi::call<void*>(0x02b62e38u)) {
        if (void* horse = botw::abi::call<void*>(0x0330c2b0u, player)) {
            if (void* horse_ctrl = detail::vcallAt<void*>(horse, 0xe8, 0x41c)) {
                detail::writeField<u32>(horse_ctrl, 0x108,
                                        detail::readField<u32>(horse_ctrl, 0x108) | 0x2u);
                if (detail::readBool(*rawPtr(mResetChargeNum_d))) {
                    detail::writeField<u32>(horse_ctrl, 0x00,
                                            detail::readField<u32>(horse_ctrl, 0x00) | 0x1000u);
                }
            }
        }
    }
    return true;
}

bool ImmediateStopOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489668u, 0x1048966cu, 0x10071a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071a64u>>(type);
}

bool ImmediateStopOwnedHorse::init_(sead::Heap* heap) { return true; }

void ImmediateStopOwnedHorse::loadParams_() {
    getDynamicParam(&mResetChargeNum_d, "ResetChargeNum");
}

BOTW_EXPORT(0x022a7de4, &ImmediateStopOwnedHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a78ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a7900, &ImmediateStopOwnedHorse::oneShot_);
BOTW_EXPORT(0x022a79a8, &ImmediateStopOwnedHorse::init_);
BOTW_EXPORT(0x022a79b0, &ImmediateStopOwnedHorse::loadParams_);

BOTW_EXPORT(0x022a7840, &constructAction<ImmediateStopOwnedHorse, 0x10071aacu>);

} // namespace uking::action
