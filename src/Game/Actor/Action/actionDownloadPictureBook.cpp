// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadPictureBook.h"

namespace uking::action {

bool DownloadPictureBook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f5cu, 0x10487f60u, 0x1003322cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003321cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003320cu>>(type);
}

BOTW_EXPORT(0x02164f1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021652b8, &DownloadPictureBook::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
