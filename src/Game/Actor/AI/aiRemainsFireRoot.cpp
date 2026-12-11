#include "Game/Actor/AI/aiRemainsFireRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RemainsFireRootTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d758u, 0x1048d75cu, 0x10148958u>;

} // namespace

bool RemainsFireRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02862e28u, this, heap);
}

bool RemainsFireRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x02863158u, this, other, 1) == 0u)
        return false;
    if (auto* prev =
            reinterpret_cast<RemainsFireRoot*>(dynamicCast<RemainsFireRootTypeNode>(other, 0xcu))) {
        mField34 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField34)));
        mField38 = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField38)));
        mField3c = static_cast<f32>(static_cast<f64>(static_cast<f32>(prev->mField3c)));
        mField40 = 0u;
        const u32 val = botw::abi::call<u32>(0x02861904u, this);
        botw::abi::call<void>(0x02861890u, this, val);
        return true;
    }
    return false;
}

void RemainsFireRoot::leave_() { botw::abi::call<void>(0x02863280u, this); }

bool RemainsFireRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d758u, 0x1048d75cu, 0x10148958u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10148948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148928u>>(type);
}

BOTW_EXPORT(0x02861838, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02862dd4u>);
BOTW_EXPORT(0x0286188c, &RemainsFireRoot::init_);
BOTW_EXPORT(0x02861c30, &RemainsFireRoot::reenter_);
BOTW_EXPORT(0x02862128, &RemainsFireRoot::leave_);
BOTW_EXPORT(0x028626d4, &aiPostLeave);
BOTW_EXPORT(0x028626e0, &RemainsFireRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
