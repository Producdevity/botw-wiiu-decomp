#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiMagneGrabSelect.h"

namespace uking::ai {

void MagneGrabSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* grab = virtualCall<void*>(rawPtr(mActor), 0xe8u, 127u);
    if (grab && virtualCall<bool>(grab, 0x0u, 2u))
        aiChangeChildRaw(this, rodataStr<0x1012532cu>("掴まれ"), params);
    else
        aiChangeChildRaw(this, rodataStr<0x10125324u>("離れ"), params);
}

void MagneGrabSelect::calc_() {
    if (!aiIsChildChangeable(vcallGetCurrentChild()))
        return;
    auto* grab = virtualCall<void*>(rawPtr(mActor), 0xe8u, 127u);
    if (grab && virtualCall<bool>(grab, 0x0u, 2u))
        aiChangeChildRaw(this, rodataStr<0x10125340u>("掴まれ"));
    else
        aiChangeChildRaw(this, rodataStr<0x10125338u>("離れ"));
}

bool MagneGrabSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbb8u, 0x1048cbbcu, 0x10125314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10125304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101252f4u>>(type);
}

bool MagneGrabSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool MagneGrabSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02758940, (&constructAiZero<MagneGrabSelect, kAiCtor, 0x10125354u>));
BOTW_EXPORT(0x027589a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02758a00, &MagneGrabSelect::enter_);
BOTW_EXPORT(0x02758a94, &MagneGrabSelect::calc_);
BOTW_EXPORT(0x02758bc0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02758bfc, &aiPostLeave);
BOTW_EXPORT(0x02758c08, &MagneGrabSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02758cc4, &MagneGrabSelect::isFinished);
BOTW_EXPORT(0x02758d00, &MagneGrabSelect::isFailed);

} // namespace uking::ai
