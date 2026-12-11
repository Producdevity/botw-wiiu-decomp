#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiUrbosasFuryDamageSelector.h"

namespace uking::ai {

void UrbosasFuryDamageSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* dmg_mgr = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    using DmgMgrType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x1016d220u>;
    auto* dmg = dynamicCast<DmgMgrType>(dmg_mgr, 0x1cu);
    if (dmg && virtualCall<bool>(dmg, 0x1cu, 8u, 22u)) {
        aiChangeChildRaw(this, rodataStr<0x1016d230u>("ウルボザの怒り由来である"), params);
    } else {
        aiChangeChildRaw(this, rodataStr<0x1016d258u>("ウルボザの怒り由来でない"), params);
    }
}

bool UrbosasFuryDamageSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e128u, 0x1048e12cu, 0x1016d200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016d1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016d1e0u>>(type);
}

BOTW_EXPORT(0x0294b628, (&constructAiZero<UrbosasFuryDamageSelector, kAiCtor, 0x1016d288u>));
BOTW_EXPORT(0x0294b68c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0294b6e8, &UrbosasFuryDamageSelector::enter_);
BOTW_EXPORT(0x0294b988, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294b9c4, &aiPostLeave);
BOTW_EXPORT(0x0294b9d0, &UrbosasFuryDamageSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
