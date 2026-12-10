// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoDelete.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoDelete::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e18u, 0x10487e1cu, 0x1002fe80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002fe70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002fe60u>>(type);
}

bool DemoDelete::oneShot_() {
    botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
    return true;
}

BOTW_EXPORT(0x02156c40, &DemoDelete::oneShot_);
BOTW_EXPORT(0x02156b88, &constructAction<DemoDelete, 0x1002fe98u>);
BOTW_EXPORT(0x02156bec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02156d5c, &DemoDelete::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
