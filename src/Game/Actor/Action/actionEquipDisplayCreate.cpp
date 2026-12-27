// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplayCreate.h"

#include <array>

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

void EquipDisplayCreate::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;

    const u32 state = detail::readField<u32>(this, 0x54);
    if (state == 2u)
        return;

    if (state == 0u) {
        if (botw::abi::call<u32>(0x0378c7b0u, detail::fieldPtr(this, 0x58)) != 0u) {
            botw::abi::call<void>(0x0378c840u, detail::fieldPtr(this, 0x58));
            const u32 slot = detail::readField<u32>(detail::ptrOf(mEquipStandSlot_m), 0x0);
            botw::abi::call<u32>(0x02b26754u, detail::fieldPtr(this, 0x58),
                                 detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), slot);
            return;
        }
        if (botw::abi::call<u32>(0x0378c788u, detail::fieldPtr(this, 0x58)) == 0u)
            return;

        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        if (detail::readField<u8>(detail::readPtr<u8>(this, 0x3c), 0x0) != nul) {
            detail::vcallAt<void>(detail::fieldPtr(this, 0x3c), 0x04, 0x1c);
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                  detail::readPtr<u8>(this, 0x3c), 2u, 0u);
        }

        const f32 delay = detail::readField<f32>(detail::ptrOf(mDelayTimer_s), 0x0);
        const f32 min_delay = detail::readGlobal<f32>(0x1003a408u);
        detail::writeField<u32>(this, 0x54, 1u);
        if (delay > min_delay) {
            const u32 delay_bits = detail::readField<u32>(detail::ptrOf(mDelayTimer_s), 0x0);
            const u32 init_6c_bits = detail::readGlobal<u32>(0x1003a40cu);
            detail::writeField<u32>(this, 0x64, delay_bits);
            detail::writeField<u32>(this, 0x68, delay_bits);
            detail::writeField<u32>(this, 0x6c, init_6c_bits);
            return;
        }
    } else {
        if (state != 1u)
            return;
        botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x60));
        if (detail::readField<f32>(this, 0x64) > detail::readGlobal<f32>(0x1003a410u))
            return;
    }

    auto* const actor = detail::ptrOf(mActor);
    u8* const stand_actor = botw::abi::call<u8*>(0x0378c980u, detail::fieldPtr(this, 0x58));
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x1003a3c8u);
    }
    if (stand_actor == nullptr ||
        detail::vcallAt<u32>(stand_actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) ==
            0u) {
        const u32 slot = detail::readField<u32>(detail::ptrOf(mEquipStandSlot_m), 0x0);
        botw::abi::call<u32>(0x02b26754u, detail::fieldPtr(this, 0x58),
                             detail::fieldPtr(actor, 0x1f8), slot);
        detail::writeField<u32>(this, 0x54, 0u);
        return;
    }

    u8* display_child = detail::readPtr<u8>(detail::ptrOf(mEquipDisplayChild_a), 0x0);
    if (detail::readGlobal<u32>(0x10487c50u) == 0u) {
        detail::writeGlobal<u32>(0x10487c50u, 1u);
        detail::writeGlobal<u32>(0x10487c54u, 0x1003a3f8u);
    }
    if (display_child != nullptr &&
        detail::vcallAt<u32>(display_child, 0x0, 0x0c, botw::global_ptr_at<u8, 0x10487c54u>()) ==
            0u) {
        display_child = nullptr;
    }

    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x1003a3e8u);
    }
    if (detail::vcallAt<u32>(stand_actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104864a4u>()) ==
        0u) {
        setFailed();
        return;
    }
    if (display_child == nullptr) {
        botw::abi::call<void>(0x0378a374u, stand_actor, 0u);
        setFailed();
        return;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    auto tryAttachNode = [this, actor, stand_actor, display_child, nul](s32 str_offset) -> bool {
        if (detail::readField<u8>(detail::readPtr<u8>(this, str_offset), 0x0) == nul)
            return false;
        if (botw::abi::call<u32>(0x02b26c60u, actor, detail::fieldPtr(this, str_offset)) == 0u)
            return false;
        detail::vcallAt<void>(detail::fieldPtr(this, str_offset), 0x04, 0x1c);
        detail::vcallAt<void>(stand_actor, 0xe8, 0x56c, -1, actor,
                              detail::readPtr<u8>(this, str_offset),
                              botw::global_ptr_at<u8, 0x1003a414u>(), 0u, 0u);
        botw::abi::call<void>(0x0378dce8u, detail::addOffset(display_child, 4), stand_actor, 0u);
        detail::writeField<u32>(this, 0x54, 2u);
        setFinished();
        return true;
    };

    if (tryAttachNode(0x48))
        return;

    static constexpr std::array<s32, 5> kEquipNodeOffsets{0x14, 0x1c, 0x24, 0x2c, 0x34};
    const s32 equip_slot = detail::readField<s32>(stand_actor, 0x938);
    if (equip_slot >= 0 && equip_slot < 5 &&
        tryAttachNode(kEquipNodeOffsets[static_cast<size_t>(equip_slot)]))
        return;

    detail::vcallAt<void>(stand_actor, 0xe8, 0x56c, -1, actor,
                          botw::global_ptr_at<u8, 0x1003a418u>(),
                          botw::global_ptr_at<u8, 0x1003a414u>(), 0u, 0u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(display_child, 4), stand_actor, 0u);
    detail::writeField<u32>(this, 0x54, 2u);
    setFinished();
}

BOTW_EXPORT(0x0218c928, &EquipDisplayCreate::construct);
BOTW_EXPORT(0x0218cb48, &EquipDisplayCreate::enter_);
BOTW_EXPORT(0x0218cbe4, &EquipDisplayCreate::calc_);
BOTW_EXPORT(0x0218d2ec, &EquipDisplayCreate::loadParams_);
BOTW_EXPORT(0x0218d728, &EquipDisplayCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
