#include "Game/Actor/AI/aiSiteBossNormalRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossNormalRoot::isChangeable() const {
    const auto* res = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86);
    if (res != nullptr && static_cast<s32>(*res) <= 0)
        return true;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (child != nullptr)
        return aiIsChildChangeable(child);
    return false;
}

bool SiteBossNormalRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db28u, 0x1048db2cu, 0x101570ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101570bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101570acu>>(type);
}

BOTW_EXPORT(0x028be4e8, (&constructAiZero<SiteBossNormalRoot, kAiCtor, 0x101570fcu>));
BOTW_EXPORT(0x028be54c, &SiteBossNormalRoot::isChangeable);
BOTW_EXPORT(0x028be5f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028be7fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be838, &aiPostLeave);
BOTW_EXPORT(0x028be844, &SiteBossNormalRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
