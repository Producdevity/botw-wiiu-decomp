// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadAlbum.h"

namespace uking::action {

bool DownloadAlbum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f54u, 0x10487f58u, 0x100330e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100330d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100330c8u>>(type);
}

BOTW_EXPORT(0x02164a64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02164df4, &DownloadAlbum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
