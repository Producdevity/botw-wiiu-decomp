// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetBloodyMoonEnv.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

bool SetBloodyMoonEnv::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a474u, 0x1048a478u, 0x10099a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10099a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10099a30u>>(type);
}

void SetBloodyMoonEnv::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    WorldSkySubMgrView* sky = nullptr;
    if (auto* world = getWorldMgr()) {
        sky = world->getSubMgr<WorldSkySubMgrView>(0);
    }
    if (sky) {
        sky->mBloodyMoonEnv = 99;
        detail::setFinished(this);
    } else {
        detail::setFailed(this);
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0239e138, &constructAction<SetBloodyMoonEnv, 0x10099c54u>);
BOTW_EXPORT(0x0239e19c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239e1f8, &SetBloodyMoonEnv::enter_);
BOTW_EXPORT(0x0239ea98, &SetBloodyMoonEnv::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
