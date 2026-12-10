// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatElectricParalysis.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaterFloatElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af50u, 0x1048af54u, 0x100bb090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f9cu, 0x10489fa0u, 0x100bb080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb070u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb040u>>(type);
}

void WaterFloatElectricParalysis::loadParams_() { botw::abi::tail_call<void>(0x02345a8cu, this); }

void WaterFloatElectricParalysis::calc_() {
    botw::abi::call<void>(0x02345a3cu, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486330u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u);
        if (res_3 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486330u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486334u, static_cast<u32>(0x100bb0c0u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486334u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 4u);
        if (res_5 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x0245d164, &WaterFloatElectricParalysis::calc_);
BOTW_EXPORT(0x0245d218, &WaterFloatElectricParalysis::loadParams_);
BOTW_EXPORT(0x0245d4e4, &WaterFloatElectricParalysis::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0245d090,
            &constructActionWithPad<WaterFloatElectricParalysis, 0x100bb0e4u, 0x02345928u, 0x38u>);

} // namespace uking::action
