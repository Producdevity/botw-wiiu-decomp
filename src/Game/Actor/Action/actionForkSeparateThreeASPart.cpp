// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSeparateThreeASPart.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkSeparateThreeASPart::init_(sead::Heap* heap) {
    (void)heap;
    for (s32 i = 0; i < 2; ++i) {
        mExtraSlots[i].mIdxB = -1;
        mExtraSlots[i].mIdxA = -1;
    }
    mRootSlot.mIdxB = -1;
    mRootSlot.mIdxA = -1;
    if (auto* model = detail::readPtr(detail::ptrOf(mActor), 0x330)) {
        botw::abi::call<void>(0x0398863cu, mRootSlot.mRes, model, &mRootNode_s);
        botw::abi::call<void>(0x0398863cu, mExtraSlots[0].mRes, model, &mSlot1StartNode_s);
        botw::abi::call<void>(0x0398863cu, mExtraSlots[1].mRes, model, &mSlot2StartNode_s);
    }
    return true;
}

bool ForkSeparateThreeASPart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d74u, 0x10488d78u, 0x100587a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058780u>>(type);
}

void ForkSeparateThreeASPart::loadParams_() {
    getStaticParam(&mRootNode_s, "RootNode");
    getStaticParam(&mSlot1StartNode_s, "Slot1StartNode");
    getStaticParam(&mSlot2StartNode_s, "Slot2StartNode");
}

void ForkSeparateThreeASPart::calc_() {}

BOTW_EXPORT(0x0221bfa8, &ForkSeparateThreeASPart::init_);
BOTW_EXPORT(0x0221c438, &ForkSeparateThreeASPart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221c2c4, &ForkSeparateThreeASPart::loadParams_);

BOTW_EXPORT(0x0221c250, &ForkSeparateThreeASPart::calc_);

} // namespace uking::action
