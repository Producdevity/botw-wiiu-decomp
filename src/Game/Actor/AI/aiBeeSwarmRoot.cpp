#include "Game/Actor/AI/aiBeeSwarmRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct BeeSwarmFlagsView {
    BOTW_PAD(0x00, 0x18);
    be<u32> mFlags18{};
};
BOTW_CHECK_OFFSET(BeeSwarmFlagsView, mFlags18, 0x18);

struct BeeSwarmSubView {
    BOTW_PAD(0x00, 0x1c);
    be<u8> mFlags1C{};
};
BOTW_CHECK_OFFSET(BeeSwarmSubView, mFlags1C, 0x1c);

} // namespace

bool BeeSwarmRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0290e1b8u, this, heap);
}

void BeeSwarmRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0290e1bcu, this, params);
    auto* flags = botw::abi::call<BeeSwarmFlagsView*>(0x02c199c0u, rawPtr(mActor));
    flags->mFlags18 = static_cast<u32>(flags->mFlags18) | 8u;
    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x104879bcu, 0x104879c8u, 0x100d4238u>;
    if (void* a = dynamicCast<ActorType>(rawPtr(mActor), 0xe8u)) {
        void* sub = virtualCall<void*>(a, 0xe8u, 158u);
        using SubType = sead::RuntimeTypeInfo::TypeNode<0x1048aa30u, 0x1048aa34u, 0x100d4218u>;
        if (auto* b = reinterpret_cast<BeeSwarmSubView*>(dynamicCast<SubType>(sub, 0x0cu))) {
            b->mFlags1C = static_cast<u8>(static_cast<u8>(b->mFlags1C) | 1u);
        }
    }
}

void BeeSwarmRoot::leave_() { botw::abi::call<void>(0x0290e21cu, this); }

void BeeSwarmRoot::loadParams_() { botw::abi::call<void>(0x0290e220u, this); }

BOTW_EXPORT(0x02510214, &BeeSwarmRoot::init_);
BOTW_EXPORT(0x02510218, &BeeSwarmRoot::enter_);
BOTW_EXPORT(0x02510330, &BeeSwarmRoot::leave_);
BOTW_EXPORT(0x025105a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025105e4, &aiPostLeave);

BOTW_EXPORT(0x02510000, (&constructAiZero<BeeSwarmRoot, 0x0290e0d0u, 0x100d4270u, 0x0u>));
BOTW_EXPORT(0x02510334, &BeeSwarmRoot::loadParams_);

} // namespace uking::ai
