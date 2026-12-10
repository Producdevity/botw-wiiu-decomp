// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkClothOnOffASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkClothOnOffASPlay::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mClothOffASName_s, "ClothOffASName");
}

bool ForkClothOnOffASPlay::init_(sead::Heap* heap) { return true; }

bool ForkClothOnOffASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889e0u, 0x104889e4u, 0x1004fe28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004fe18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004fe08u>>(type);
}

void ForkClothOnOffASPlay::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_2 == 0) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x10,
                                static_cast<u32>((val_3 & 0xfffffffdu)));
        return;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_1), 0x10,
                                static_cast<u32>((val_4 & 0xfffdffffu)));
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_5 == 0) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_5), 0x10,
                                static_cast<u32>((val_6 & 0xfffffffdu)));
        return;
    }
}

BOTW_EXPORT(0x021fa250, &ForkClothOnOffASPlay::leave_);
BOTW_EXPORT(0x021fa28c, &ForkClothOnOffASPlay::loadParams_);

BOTW_EXPORT(0x021f9f34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f9f88, &ForkClothOnOffASPlay::init_);
BOTW_EXPORT(0x021fa494, &ForkClothOnOffASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
