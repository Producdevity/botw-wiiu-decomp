// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemHide.h"

namespace uking::action {

void SystemHide::loadParams_() {
    getStaticParam(&mIsOnAttention_s, "IsOnAttention");
    getStaticParam(&mASName_s, "ASName");
}

bool SystemHide::init_(sead::Heap* heap) { return true; }

bool SystemHide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048900cu, 0x10489010u, 0x100aee5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aee4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aee3cu>>(type);
}

BOTW_EXPORT(0x0241a21c, &SystemHide::loadParams_);

BOTW_EXPORT(0x02419b50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02419ba4, &SystemHide::init_);
BOTW_EXPORT(0x0241a564, &SystemHide::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
