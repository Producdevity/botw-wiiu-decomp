// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalStayObject.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ChemicalStayObject* ChemicalStayObject::construct(ChemicalStayObject* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ChemicalStayObject*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);

    for (s32 off = 0x40; off < 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_b98 = detail::readGlobal<u32>(0x1002bb98u);
    const u32 f_b44 = detail::readGlobal<u32>(0x1002bb44u);
    detail::writeField<u32>(self, 0x50, f_b98);
    detail::writeField<u32>(self, 0x54, f_b44);
    detail::writeField<u8>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, f_b98);
    detail::writeField<u32>(self, 0x60, f_b98);
    detail::writeField<u32>(self, 0x64, f_b98);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u8>(self, 0x70, 0u);

    for (s32 off = 0x80; off <= 0x98; off += 12) {
        detail::writeField<u32>(self, off, f_b98);
        detail::writeField<u32>(self, off + 4, f_b98);
        detail::writeField<u32>(self, off + 8, f_b98);
    }

    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x114));
    detail::writeField<u32>(self, 0x120, 0u);
    detail::writeField<u32>(self, 0x124, 0u);
    return self;
}

bool ChemicalStayObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c74u, 0x10487c70u, 0x1002bb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002bb48u>>(type);
}

void ChemicalStayObject::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mCurveAng_s, "CurveAng");
    getStaticParam(&mReduceVelRate_s, "ReduceVelRate");
    getStaticParam(&mCurveAngRandomRange_s, "CurveAngRandomRange");
    getStaticParam(&mReduceVelRandomRange_s, "ReduceVelRandomRange");
    getStaticParam(&mSideAmplitude_s, "SideAmplitude");
    getStaticParam(&mIsBindToGeneratedActor_s, "IsBindToGeneratedActor");
    getStaticParam(&mIsChemicalAttack_s, "IsChemicalAttack");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mBindOffset_s, "BindOffset");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

void ChemicalStayObject::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsBindToGeneratedActor_s), 0x0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_3 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_3 != nullptr) {
            if (res_2 == 0) {
                return;
            }
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_4 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor));
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_2 == 0) {
                return;
            }
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_5 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor));
            return;
        }
    } else {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_6 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_7 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_7 != nullptr) {
            if (res_6 == 0) {
                return;
            }
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_8 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor));
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_6 == 0) {
                return;
            }
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_9 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor));
            return;
        }
    }
}

BOTW_EXPORT(0x02140d7c, &ChemicalStayObject::construct);
BOTW_EXPORT(0x0214237c, &ChemicalStayObject::leave_);
BOTW_EXPORT(0x02142760, &ChemicalStayObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02142438, &ChemicalStayObject::loadParams_);

} // namespace uking::action
