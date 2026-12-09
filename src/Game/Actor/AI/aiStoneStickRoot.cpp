// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneStickRoot.h"

namespace uking::ai {

bool StoneStickRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcccu, 0x1048dcd0u, 0x1015fe78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fe68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015fe58u>>(type);
}

void StoneStickRoot::loadParams_() { getStaticParam(&mFixPoint_s, "FixPoint"); }

bool StoneStickRoot::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x029036dc, &StoneStickRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029034a4, &StoneStickRoot::loadParams_);

BOTW_EXPORT(0x02903798, &StoneStickRoot::hasUpdateForPreDeleteCb);

} // namespace uking::ai
