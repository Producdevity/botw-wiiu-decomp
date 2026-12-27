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

void ForkSeparateThreeASPart::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto getPart = [](void* comp, u32 idx) -> void* {
        const u32 count = detail::readField<u32>(comp, 0x94);
        u32 addr = detail::readField<u32>(comp, 0x98);
        if (idx < count)
            addr += idx * 0x34u;
        return detail::globalPtr(addr);
    };

    if (static_cast<s16>(mRootSlot.mIdxA) != -1 && static_cast<s16>(mRootSlot.mIdxB) != -1) {
        void* as_comp = detail::readPtr(detail::ptrOf(mActor), 0x394);
        botw::abi::call<void>(0x037114d0u, as_comp, 0u);
        void* part0 = detail::readPtr(as_comp, 0x98);
        botw::abi::call<void>(0x03718858u, part0, &mRootSlot, 0u, 1u);
        for (s32 i = 0; i < 2; ++i) {
            botw::abi::call<void>(0x03718858u, detail::readPtr(as_comp, 0x98), &mExtraSlots[i], 3u,
                                  1u);
        }
        botw::abi::call<void>(0x03717e4cu, detail::readPtr(as_comp, 0x98), 0u);
    }

    for (u32 slot_idx = 0; slot_idx < 2u; ++slot_idx) {
        const u32 part_idx = slot_idx + 1u;
        void* as_comp = detail::readPtr(detail::ptrOf(mActor), 0x394);
        botw::abi::call<void>(0x037114d0u, as_comp, part_idx);
        botw::abi::call<void>(0x03718858u, getPart(as_comp, part_idx), &mRootSlot, 3u, 1u);
        for (u32 j = 0; j < 2u; ++j) {
            if (static_cast<s16>(mExtraSlots[j].mIdxA) != -1 &&
                static_cast<s16>(mExtraSlots[j].mIdxB) != -1) {
                const u32 mode = (slot_idx == j) ? 0u : 3u;
                botw::abi::call<void>(0x03718858u, getPart(as_comp, part_idx), &mExtraSlots[j],
                                      mode, 1u);
            }
        }
        botw::abi::call<void>(0x03717e4cu, getPart(as_comp, part_idx), 0u);
    }

    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
}

void ForkSeparateThreeASPart::calc_() {}

BOTW_EXPORT(0x0221bfa8, &ForkSeparateThreeASPart::init_);
BOTW_EXPORT(0x0221c054, &ForkSeparateThreeASPart::enter_);
BOTW_EXPORT(0x0221c438, &ForkSeparateThreeASPart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221c2c4, &ForkSeparateThreeASPart::loadParams_);

BOTW_EXPORT(0x0221c250, &ForkSeparateThreeASPart::calc_);

} // namespace uking::action
