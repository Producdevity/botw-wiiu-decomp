#include "Game/Actor/AI/aiDamageTypeSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void DamageTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    void* dmg_mgr = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    if (dmg_mgr && virtualCall<u32>(dmg_mgr, 0x1cu, 6u) == static_cast<u32>(*mDamageType_s)) {
        aiChangeChildRaw(this, rodataStr<0x100deb00u>("\350\251\262\345\275\223"), params);
    } else {
        aiChangeChildRaw(this, rodataStr<0x100deb08u>("\351\235\236\350\251\262\345\275\223"),
                         params);
    }
}

bool DamageTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b920u, 0x1048b924u, 0x100deaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100deae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dead0u>>(type);
}

bool DamageTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DamageTypeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0255ae30, (&constructAiZero<DamageTypeSelect, kAiCtor, 0x100deb28u>));
BOTW_EXPORT(0x0255ae9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255aef8, &DamageTypeSelect::enter_);
BOTW_EXPORT(0x0255b050, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255b08c, &aiPostLeave);
BOTW_EXPORT(0x0255b098, &DamageTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255b154, &DamageTypeSelect::isFinished);
BOTW_EXPORT(0x0255b190, &DamageTypeSelect::isFailed);

} // namespace uking::ai
