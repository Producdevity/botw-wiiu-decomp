// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCarried.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Carried::loadParams_() {
    getStaticParam(&mBindType_s, "BindType");
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsCreateItem_s, "IsCreateItem");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mIsOnBaseLink_s, "IsOnBaseLink");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

bool Carried::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x100293e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100293c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100293b0u>>(type);
}

bool Carried::hasUpdateForPreDeleteCb() { return true; }

bool Carried::init_(sead::Heap* heap) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsUseConstraint_s), 0x0);
    if (val_1 == 0) {
        return true;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b1b0a0u, detail::fieldPtr(this, 0xa8), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02132984, &Carried::init_);
BOTW_EXPORT(0x02133554, &Carried::loadParams_);

BOTW_EXPORT(0x02133c50, &Carried::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02133d14, &Carried::hasUpdateForPreDeleteCb);

} // namespace uking::action
