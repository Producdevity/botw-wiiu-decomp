// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffSurfaceSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

bool readRawBool(const be<bool>* ptr) {
    u8 v = 0;
    std::memcpy(&v, ptr, sizeof(v));
    return v != 0;
}

} // namespace

bool OnCliffSurfaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf74u, 0x1048cf78u, 0x10135598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135578u>>(type);
}

bool OnCliffSurfaceSelect::init_(sead::Heap* heap) { return true; }

void OnCliffSurfaceSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (readRawBool(mOnCliff_m) && botw::abi::call<s32>(0x030e9a80u, this, 0u) == 0 &&
        botw::abi::call<s32>(0x030e9a80u, this, 4u) == 0 &&
        botw::abi::call<s32>(0x027e2414u, this) != 0 &&
        botw::abi::call<s32>(0x027e2420u, this) != 0) {
        botw::abi::call<void>(0x027e254cu, this, 1u);
        return;
    }
    if (readRawBool(mIsCliffFreeze_a)) {
        botw::abi::call<void>(0x027e2770u, this);
        return;
    }
    botw::abi::call<void>(0x027e2470u, this);
}

void OnCliffSurfaceSelect::leave_() {}

void OnCliffSurfaceSelect::loadParams_() {
    getMapUnitParam(&mOnCliff_m, "OnCliff");
    getAITreeVariable(&mIsCliffFreeze_a, "IsCliffFreeze");
}

bool OnCliffSurfaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool OnCliffSurfaceSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e2d54, &OnCliffSurfaceSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e239c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e23f0, &OnCliffSurfaceSelect::init_);
BOTW_EXPORT(0x027e28bc, &OnCliffSurfaceSelect::enter_);
BOTW_EXPORT(0x027e2b00, &OnCliffSurfaceSelect::leave_);
BOTW_EXPORT(0x027e2b04, &OnCliffSurfaceSelect::loadParams_);

BOTW_EXPORT(0x027e2e10, &OnCliffSurfaceSelect::isFinished);
BOTW_EXPORT(0x027e2e4c, &OnCliffSurfaceSelect::isFailed);

BOTW_EXPORT(0x027e232c, (&constructAiZero<OnCliffSurfaceSelect, kAiCtor, 0x10135630u>));

} // namespace uking::ai
