#include "Game/Actor/AI/aiPullOutTree.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cdcu, 0x10485cd8u, 0x10143f70u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

} // namespace

void PullOutTree::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    botw::abi::call<void>(0x02b38a6cu, self_bytes + 0x28u, rawPtr(fieldAt<gptr<void>>(this, 0x24u)),
                          1);
    if (botw::abi::call<bool>(0x02844c90u, this))
        botw::abi::call<void>(0x02844ce0u, this);
    else
        botw::abi::call<void>(0x02844d94u, this);
}

bool PullOutTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5e0u, 0x1048d5e4u, 0x10143f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143f40u>>(type);
}

BOTW_EXPORT(0x02844e48, &PullOutTree::enter_);
BOTW_EXPORT(0x02845ca4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02845ce0, &aiPostLeave);
BOTW_EXPORT(0x02845cf0, &PullOutTree::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
