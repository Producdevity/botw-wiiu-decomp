// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddCarriedBase.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool AddCarriedBase::updateForPreDelete() { return callSubobject<0x38u, 0x02b1b9f0u, bool>(this); }

void AddCarriedBase::loadParams_() {
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

bool AddCarriedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b154u, 0x1048b158u, 0x100c6c10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6bf0u>>(type);
}

bool AddCarriedBase::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x024beb4c, &AddCarriedBase::loadParams_);

BOTW_EXPORT(0x024bef88, &AddCarriedBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024c057c, &AddCarriedBase::hasUpdateForPreDeleteCb);

BOTW_EXPORT(0x024bf044, &AddCarriedBase::updateForPreDelete);

BOTW_EXPORT(0x024c0574, &AddCarriedBase::updateForPreDelete);

} // namespace uking::ai
