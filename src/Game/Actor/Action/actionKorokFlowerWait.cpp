// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokFlowerWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void KorokFlowerWait::calc_() {
    constexpr u32 kActorCheckBasicSig = 0x0339a0d0u;
    ksys::act::Actor* actor = mActor;
    if (botw::abi::call<bool>(kActorCheckBasicSig, actor)) {
        mFlags.set(Flag_Changeable);
        detail::setFinished(this);
    }
}

bool KorokFlowerWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489870u, 0x10489874u, 0x10076108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100760f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100760e8u>>(type);
}

BOTW_EXPORT(0x022c8ba4, &constructAction<KorokFlowerWait, 0x1007612cu>);
BOTW_EXPORT(0x022c8c08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c8c68, &KorokFlowerWait::calc_);
BOTW_EXPORT(0x022c8f84, &KorokFlowerWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
