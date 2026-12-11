#include "Game/Actor/AI/aiRemainsWindRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RemainsWindRootTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d7a8u, 0x1048d7acu, 0x1014a46cu>;

} // namespace

bool RemainsWindRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02862e28u, this, heap);
}

bool RemainsWindRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (!botw::abi::call<bool>(0x02863158u, this, other, 1))
        return false;
    if (auto* prev =
            reinterpret_cast<RemainsWindRoot*>(dynamicCast<RemainsWindRootTypeNode>(other, 0xcu))) {
        mFlag40 = prev->mFlag40;
        return true;
    }
    return false;
}

void RemainsWindRoot::leave_() { botw::abi::call<void>(0x02863280u, this); }

bool RemainsWindRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7a8u, 0x1048d7acu, 0x1014a46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x1014a45cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a43cu>>(type);
}

void RemainsWindRoot::loadParams_() { botw::abi::call<void>(0x02863284u, this); }

BOTW_EXPORT(0x028709dc, &RemainsWindRoot::init_);
BOTW_EXPORT(0x028709e4, &RemainsWindRoot::reenter_);
BOTW_EXPORT(0x02870aec, &RemainsWindRoot::leave_);
BOTW_EXPORT(0x02870cec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02870d28, &aiPostLeave);
BOTW_EXPORT(0x02870d34, &RemainsWindRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02870af0, &RemainsWindRoot::loadParams_);

} // namespace uking::ai
