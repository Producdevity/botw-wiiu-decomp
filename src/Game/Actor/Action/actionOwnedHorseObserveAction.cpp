// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOwnedHorseObserveAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe3cu, 0x10492984u, 0x1029f5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029f5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029f5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029f5b8u>>(type);
}

void OwnedHorseObserveAction::loadParams_() { getMapUnitParam(&mSaveFlag_m, "SaveFlag"); }

bool OwnedHorseObserveAction::init_(sead::Heap* heap) {
    void* alloc_heap = heap;
    if (!alloc_heap) {
        alloc_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr<void>(0x1046c8b0u));
    }
    auto* entry = detail::vcallAt<StateEntry*>(alloc_heap, 0x0c, 0x34, 8u, 4u);
    if (!entry)
        return false;
    entry->mValue = 0x38;
    entry->mFlag = 0u;
    mStates = entry;
    mStateCount = 1;
    detail::ptrOf(mStates)->mValue = 0x25;
    return true;
}

void OwnedHorseObserveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0327eeccu, this);
    detail::writeField<u8>(this, 0x2d, static_cast<u8>(0xffffffffu));
}

BOTW_EXPORT(0x032813f8, &OwnedHorseObserveAction::init_);
BOTW_EXPORT(0x032814ac, &OwnedHorseObserveAction::enter_);
BOTW_EXPORT(0x032816fc, &OwnedHorseObserveAction::loadParams_);
BOTW_EXPORT(0x03281828, &OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
