#include "Game/Actor/AI/aiRailMoveObject.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RailMoveObjectTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d5f8u, 0x1048d5fcu, 0x101442b0u>;

} // namespace

bool RailMoveObject::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (auto* prev =
            reinterpret_cast<RailMoveObject*>(dynamicCast<RailMoveObjectTypeNode>(other, 0xcu))) {
        mField34 = prev->mField34;
        mField38 = prev->mField38;
        mField3c = prev->mField3c;
        mField40 = prev->mField40;
        mField44 = prev->mField44;
        return true;
    }
    return false;
}

bool RailMoveObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5f8u, 0x1048d5fcu, 0x101442b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101442a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144290u>>(type);
}

BOTW_EXPORT(0x028462d4, &RailMoveObject::reenter_);
BOTW_EXPORT(0x0284739c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028473d8, &aiPostLeave);
BOTW_EXPORT(0x028473e4, &RailMoveObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028474a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
