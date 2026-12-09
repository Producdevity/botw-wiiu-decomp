// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiASWeaponRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ASWeaponRoot::loadParams_() {
    botw::abi::call<void>(0x0327d848u, this); // uking::ai::WeaponRootAI::loadParams_
    getStaticParam(&mEquiped_s, "Equiped");
    getStaticParam(&mUnEquiped_s, "UnEquiped");
    getStaticParam(&mThrown_s, "Thrown");
    getStaticParam(&mStick_s, "Stick");
    getStaticParam(&mCancelStick_s, "CancelStick");
}

bool ASWeaponRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0327a894u, this, heap);
}

bool ASWeaponRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b528u, 0x1048b52cu, 0x100d1b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x100d1b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1b30u>>(type);
}

BOTW_EXPORT(0x02504464, &ASWeaponRoot::loadParams_);

BOTW_EXPORT(0x02504170, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0327a840u>);
BOTW_EXPORT(0x025041c4, &ASWeaponRoot::init_);
BOTW_EXPORT(0x02504ae0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02504b30, &ASWeaponRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
