#include "Game/Actor/Action/actionMusicianSpotBgmTriggerAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MusicianSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe1cu, 0x10494060u, 0x102d23e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe18u, 0x1049405cu, 0x102d23d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d23c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d23b4u>>(type);
}

BOTW_EXPORT(0x03504884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0350dfd4u>);
BOTW_EXPORT(0x03504a0c, &MusicianSpotBgmTriggerAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x03504820,
            &constructActionWithPad<MusicianSpotBgmTriggerAction, 0x102d23fcu, 0x0350defcu, 0x18u>);

} // namespace uking::action
