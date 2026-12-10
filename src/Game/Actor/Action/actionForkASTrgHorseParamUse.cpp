// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgHorseParamUse.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgHorseParamUse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488924u, 0x10488928u, 0x1004e004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004dff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004dfe4u>>(type);
}

void ForkASTrgHorseParamUse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkASTrgHorseParamUse::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x49u, 0u, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x104867bcu);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c, static_cast<u32>((val_4 | 0x2000u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x1004e044u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c, static_cast<u32>((val_6 | 0x2000u)));
        return;
    }
}

BOTW_EXPORT(0x021ee9c4, &ForkASTrgHorseParamUse::enter_);
BOTW_EXPORT(0x021ee9d4, &ForkASTrgHorseParamUse::calc_);
BOTW_EXPORT(0x021ee904, &constructAction<ForkASTrgHorseParamUse, 0x1004e068u>);
BOTW_EXPORT(0x021ee968, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021eed54, &ForkASTrgHorseParamUse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
