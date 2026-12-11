// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwitchTorch.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct SwitchTorchChemSubView {
    BOTW_PAD(0x00, 0x19c);
    be<u32> mFlags19C{};
};
BOTW_CHECK_OFFSET(SwitchTorchChemSubView, mFlags19C, 0x19c);

struct SwitchTorchChemView {
    BOTW_PAD(0x00, 0x14);
    gptr<const SwitchTorchChemSubView> mSub14{};
};
BOTW_CHECK_OFFSET(SwitchTorchChemView, mSub14, 0x14);

} // namespace

bool SwitchTorch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddccu, 0x1048ddd0u, 0x10163d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163d68u>>(type);
}

bool SwitchTorch::init_(sead::Heap* heap) { return true; }

void SwitchTorch::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* chem = virtualCall<SwitchTorchChemView*>(rawPtr(mActor), 0xe8u, 96u);
    if (static_cast<s32>(*mSwitchTorchSpType_m) == 1) {
        if (chem) {
            botw::abi::call<void>(0x031968e4u, chem);
            botw::abi::call<void>(0x02916424u, this);
        }
        return;
    }
    if (!botw::abi::call<bool>(0x0339a0d8u, rawPtr(mActor)) &&
        !botw::abi::call<bool>(0x0379a9acu, rawPtr(mActor))) {
        botw::abi::call<void>(0x02916424u, this);
        return;
    }
    if (chem) {
        const u32 bit = (static_cast<u32>(chem->mSub14->mFlags19C) >> 21u) & 1u;
        botw::abi::call<void>(0x031979fcu, chem, bit, 2u, 0u, 1u, 0u);
    }
    botw::abi::call<void>(0x02916434u, this);
}

void SwitchTorch::leave_() {}

void SwitchTorch::loadParams_() { getMapUnitParam(&mSwitchTorchSpType_m, "SwitchTorchSpType"); }

BOTW_EXPORT(0x02916990, &SwitchTorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029163c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291641c, &SwitchTorch::init_);
BOTW_EXPORT(0x02916444, &SwitchTorch::enter_);
BOTW_EXPORT(0x02916878, &SwitchTorch::leave_);
BOTW_EXPORT(0x0291687c, &SwitchTorch::loadParams_);

BOTW_EXPORT(0x0291635c, (&constructAiZero<SwitchTorch, kAiCtor, 0x10163e14u>));

} // namespace uking::ai
