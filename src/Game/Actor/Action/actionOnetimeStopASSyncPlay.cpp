// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeStopASSyncPlay.h"

namespace uking::action {

bool OnetimeStopASSyncPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f94u, 0x10489f98u, 0x1008ac58u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008ac48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008ac38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008ac28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008ac18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ac08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008abf8u>>(type);
}

void OnetimeStopASSyncPlay::loadParams_() {
    botw::abi::call<void>(0x02344994u, this); // base::loadParams_
    getStaticParam(&mSyncASSlot_s, "SyncASSlot");
    getStaticParam(&mSyncASSequenceBank_s, "SyncASSequenceBank");
    getStaticParam(&mSyncASName_s, "SyncASName");
}

BOTW_EXPORT(0x023453fc, &OnetimeStopASSyncPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02345234, &OnetimeStopASSyncPlay::loadParams_);

} // namespace uking::action
