#include "Game/Actor/AI/aiPriestBossCloneBulletRoot.h"

namespace uking::ai {

bool PriestBossCloneBulletRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossCloneBulletRoot::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d31cu, 0x1048d318u, 0x1013cdb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013cd44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013cd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013cd24u>>(type);
}

BOTW_EXPORT(0x028135bc, &PriestBossCloneBulletRoot::init_);
BOTW_EXPORT(0x028145a4, &PriestBossCloneBulletRoot::leave_);
BOTW_EXPORT(0x0281499c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028149d8, &aiPostLeave);
BOTW_EXPORT(0x02814a40, &PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
