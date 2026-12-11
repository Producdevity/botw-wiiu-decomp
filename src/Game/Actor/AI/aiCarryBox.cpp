#include "Game/Actor/AI/aiCarryBox.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

void CarryBox::leave_() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x104636b0u>()))
        botw::abi::call<void>(0x02a0f7d0u, mgr, 5u, mSubObj54);
}

bool CarryBox::updateForPreDelete() { return callSubobject<0x54u, 0x02a0989cu, bool>(this); }

bool CarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b734u, 0x1048b738u, 0x100d8510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d8500u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d84f0u>>(type);
}

BOTW_EXPORT(0x025379bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025379f8, &aiPostLeave);
BOTW_EXPORT(0x02537a08, &CarryBox::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025375a4, &CarryBox::leave_);
BOTW_EXPORT(0x025375c8, &CarryBox::updateForPreDelete);

} // namespace uking::ai
