// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKeepBackSelect.h"

namespace uking::ai {

bool KeepBackSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c764u, 0x1048c760u, 0x10115ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10115cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10115cc0u>>(type);
}

void KeepBackSelect::leave_() {}

void KeepBackSelect::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mBaseAxis_s, "BaseAxis");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mXZOnly_s, "XZOnly");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mLocalOffset_s, "LocalOffset");
}

BOTW_EXPORT(0x026deee8, &KeepBackSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ded08, &KeepBackSelect::leave_);
BOTW_EXPORT(0x026ded0c, &KeepBackSelect::loadParams_);

} // namespace uking::ai
