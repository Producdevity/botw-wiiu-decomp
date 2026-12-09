#include "Game/Actor/AI/aiMimicEnemyFindPlayer.h"

namespace uking::ai {

bool MimicEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc64u, 0x1048cc60u, 0x10127cb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10127c98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10127c88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10127c78u>>(type);
}

bool MimicEnemyFindPlayer::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02764cec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027659f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02765a2c, &aiPostLeave);
BOTW_EXPORT(0x02765aa4, &MimicEnemyFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02765c48, &MimicEnemyFindPlayer::isChangeable);

} // namespace uking::ai
