// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSellApp.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCSellApp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489df8u, 0x10489dfcu, 0x10085ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085b80u>>(type);
}

BOTW_EXPORT(0x02320f6c, &constructAction<NPCSellApp, 0x10085bc4u>);
BOTW_EXPORT(0x02320fd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023212e8, &NPCSellApp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
