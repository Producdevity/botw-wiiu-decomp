#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiHorseDamageTypeSelect.h"

namespace uking::ai {

void HorseDamageTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* dmg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    if (virtualCall<u32>(dmg, 0x1cu, 7u) != 0u) {
        aiChangeChildRaw(this, rodataStr<0x1010f520u>("その他"));
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x1010f52cu>("継続ダメージ"));
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        aiChangeChildRaw(this, rodataStr<0x1010f520u>("その他"));
}

bool HorseDamageTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5b8u, 0x1048c5bcu, 0x1010f510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010f500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010f4f0u>>(type);
}

BOTW_EXPORT(0x026b31cc, (&constructAiZero<HorseDamageTypeSelect, kAiCtor, 0x1010f548u>));
BOTW_EXPORT(0x026b3230, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b328c, &HorseDamageTypeSelect::enter_);
BOTW_EXPORT(0x026b3474, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b34b0, &aiPostLeave);
BOTW_EXPORT(0x026b34bc, &HorseDamageTypeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
