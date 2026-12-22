// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplayCreate.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

EquipDisplayCreate* EquipDisplayCreate::construct(EquipDisplayCreate* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EquipDisplayCreate*>(detail::allocObject(0x70u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1003a4ccu);

    detail::writeField<u32>(self, 0x10, 0u);
    for (s32 off = 0x14; off < 0x44; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x44, 0u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x54, 2u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x58));

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    const u32 f_val = detail::readGlobal<u32>(0x1003a408u);
    detail::writeField<u32>(self, 0x60, actor_raw);
    detail::writeField<u32>(self, 0x64, f_val);
    detail::writeField<u32>(self, 0x6c, f_val);
    detail::writeField<u32>(self, 0x68, f_val);
    return self;
}

void EquipDisplayCreate::loadParams_() {
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

bool EquipDisplayCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881fcu, 0x10488200u, 0x1003a3b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a3a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a398u>>(type);
}

void EquipDisplayCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(this, 0x58);
    detail::writeField<u32>(this, 0x54, static_cast<u32>(2u));
    if (val_1 != 0) {
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x58));
        botw::abi::call<void>(0x0378c840u, detail::fieldPtr(this, 0x58));
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mEquipStandSlot_m), 0x0);
        u32 res_3 = botw::abi::call<u32>(0x02b26754u, detail::fieldPtr(this, 0x58),
                                         detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), val_2);
        if (res_3 == 0) {
            detail::setFailed(this);
            return;
        }
        detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
        return;
    } else {
        u8 val_4 = detail::readField<u8>(this, 0x5c);
        if (val_4 == 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mEquipStandSlot_m), 0x0);
            u32 res_6 = botw::abi::call<u32>(0x02b26754u, detail::fieldPtr(this, 0x58),
                                             detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), val_5);
            if (res_6 == 0) {
                detail::setFailed(this);
                return;
            }
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        } else {
            botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x58));
            botw::abi::call<void>(0x0378c840u, detail::fieldPtr(this, 0x58));
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mEquipStandSlot_m), 0x0);
            u32 res_8 = botw::abi::call<u32>(0x02b26754u, detail::fieldPtr(this, 0x58),
                                             detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), val_7);
            if (res_8 == 0) {
                detail::setFailed(this);
                return;
            }
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        }
    }
}

BOTW_EXPORT(0x0218c928, &EquipDisplayCreate::construct);
BOTW_EXPORT(0x0218cb48, &EquipDisplayCreate::enter_);
BOTW_EXPORT(0x0218d2ec, &EquipDisplayCreate::loadParams_);
BOTW_EXPORT(0x0218d728, &EquipDisplayCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
