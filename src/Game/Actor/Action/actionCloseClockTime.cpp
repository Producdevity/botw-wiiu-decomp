// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCloseClockTime.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CloseClockTime::oneShot_() {
    void* ui_mgr = detail::readGlobalPtr(0x1047e650u);
    const u32 count = detail::readField<u32>(ui_mgr, 0x14);
    void* arr = detail::readPtr(ui_mgr, 0x18);
    if (count > 0x1cu)
        arr = detail::addOffset(arr, 0x70);
    void* window = detail::readPtr(arr, 0);
    if (window != nullptr)
        detail::vcallAt<void>(window, 0x0c, 0x34, -1);
    return true;
}

bool CloseClockTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cc8u, 0x10487cccu, 0x1002c8a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c888u>>(type);
}

BOTW_EXPORT(0x02145ff0, &constructAction<CloseClockTime, 0x1002c8ccu>);
BOTW_EXPORT(0x02146054, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021460a8, &CloseClockTime::oneShot_);
BOTW_EXPORT(0x021463dc, &CloseClockTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
