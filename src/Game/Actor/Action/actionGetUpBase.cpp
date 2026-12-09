// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpBase.h"

namespace uking::action {

void GetUpBase::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRootOffset_s, "RootOffset");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

bool GetUpBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x10062ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062cb0u>>(type);
}

bool GetUpBase::isChangeable() const { return false; }

BOTW_EXPORT(0x02255ebc, &GetUpBase::loadParams_);

BOTW_EXPORT(0x022563f4, &GetUpBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022564b0, &GetUpBase::isChangeable);

} // namespace uking::action
