// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindCutter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WindCutter::loadParams_() {
    botw::abi::call<void>(0x02182104u, this); // uking::action::EmitAttackBase::loadParams_
    getStaticParam(&mLevelAtkMult_s, "LevelAtkMult");
    getStaticParam(&mLevelBaseScaleAdd_s, "LevelBaseScaleAdd");
    getStaticParam(&mLevelRangeMult_s, "LevelRangeMult");
    getStaticParam(&mLevelScaleMult_s, "LevelScaleMult");
    getStaticParam(&mIsLevelOneScaleOne_s, "IsLevelOneScaleOne");
    getMapUnitParam(&mAttackLevel_m, "AttackLevel");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getAITreeVariable(&mAttackAttrEventKill_a, "AttackAttrEventKill");
}

bool WindCutter::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0acu, 0x1048a0b0u, 0x100bd438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x100bd428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd408u>>(type);
}

bool WindCutter::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02181b3cu, this, heap);
}

void WindCutter::leave_() {
    botw::abi::call<void>(0x021820c8u, this);
    auto* gval_1 = detail::readGlobalPtr(0x104864c8u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c,
                                static_cast<u16>((val_3 & 0xfffffffeu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104864c8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864ccu, static_cast<u32>(0x100bd468u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864ccu));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u16 val_5 = detail::readField<u16>(detail::ptrOf(mActor), 0x90c);
        detail::writeField<u16>(detail::ptrOf(mActor), 0x90c,
                                static_cast<u16>((val_5 & 0xfffffffeu)));
        return;
    }
}

BOTW_EXPORT(0x024691c4, &WindCutter::leave_);
BOTW_EXPORT(0x02468d7c, &WindCutter::init_);
BOTW_EXPORT(0x02469258, &WindCutter::loadParams_);

BOTW_EXPORT(0x02468d28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02181ae8u>);
BOTW_EXPORT(0x024696e8, &WindCutter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
