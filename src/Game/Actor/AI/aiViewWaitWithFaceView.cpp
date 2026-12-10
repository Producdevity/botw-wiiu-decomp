#include "Game/Actor/AI/aiViewWaitWithFaceView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ViewWaitWithFaceView::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool ViewWaitWithFaceView::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool ViewWaitWithFaceView::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e170u, 0x1048e174u, 0x1016ea28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016ea18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ea08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e9f8u>>(type);
}

BOTW_EXPORT(0x02962c68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02962d40, &ViewWaitWithFaceView::leave_);
BOTW_EXPORT(0x02962e30, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02962e6c, &aiPostLeave);
BOTW_EXPORT(0x02962e78, &ViewWaitWithFaceView::isChangeable);
BOTW_EXPORT(0x02962f68, &ViewWaitWithFaceView::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02962bfc, (&constructAiZero<ViewWaitWithFaceView, 0x0295f56cu, 0x1016ea50u, 0x4u>));

} // namespace uking::ai
