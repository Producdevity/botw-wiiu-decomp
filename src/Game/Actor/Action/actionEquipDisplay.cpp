// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplay.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

EquipDisplay* EquipDisplay::construct(EquipDisplay* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EquipDisplay*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1003a298u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x10));
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x1c));
    detail::writeField<u8>(self, 0x24, 0u);
    for (s32 off = 0x28; off < 0x50; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeField<u32>(self, 0x5c, 0u);
    return self;
}

void EquipDisplay::loadParams_() {
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

bool EquipDisplay::init_(sead::Heap* heap) { return true; }

void EquipDisplay::leave_() {}

bool EquipDisplay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881f4u, 0x104881f8u, 0x1003a1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a184u>>(type);
}

void EquipDisplay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
}

void EquipDisplay::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(this, 0x24) == 0u) {
        detail::writeField<u8>(this, 0x24, 1u);
    }
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u) {
        return;
    }

    u8* display_child = detail::readPtr<u8>(detail::ptrOf(mEquipDisplayChild_a), 0x0);
    if (detail::readGlobal<u32>(0x10487c50u) == 0u) {
        detail::writeGlobal<u32>(0x10487c50u, 1u);
        detail::writeGlobal<u32>(0x10487c54u, 0x1003a1e4u);
    }
    if (display_child != nullptr &&
        detail::vcallAt<u32>(display_child, 0x0, 0x0c, botw::global_ptr_at<u8, 0x10487c54u>()) ==
            0u) {
        display_child = nullptr;
    }

    botw::GuestLocal<detail::LocalStorage<0x0cu>> handle{};
    botw::abi::call<void>(0x02d41c94u, handle.ptr());
    u8* const stand_actor = botw::abi::call<u8*>(0x02d41688u, handle.ptr());
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);

    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x1003a1d4u);
    }
    if (stand_actor == nullptr ||
        detail::vcallAt<u32>(stand_actor, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104864a4u>()) ==
            0u ||
        display_child == nullptr ||
        botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(display_child, 4)) != 0u) {
        setFailed();
        return;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    auto tryAttachNode = [this, actor, stand_actor, display_child, nul](s32 str_offset) -> bool {
        if (detail::readField<u8>(detail::readPtr<u8>(this, str_offset), 0x0) == nul) {
            return false;
        }
        if (botw::abi::call<u32>(0x02b26c60u, actor, detail::fieldPtr(this, str_offset)) == 0u) {
            return false;
        }
        detail::vcallAt<void>(detail::fieldPtr(this, str_offset), 0x04, 0x1c);
        detail::vcallAt<void>(stand_actor, 0xe8, 0x56c, -1, actor,
                              detail::readPtr<u8>(this, str_offset),
                              botw::global_ptr_at<u8, 0x1003a1f4u>(), 0u, 0u);
        botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(display_child, 4), stand_actor, 0u);
        setFinished();
        return true;
    };

    if (tryAttachNode(0x54)) {
        return;
    }

    static constexpr std::array<s32, 5> kEquipNodeOffsets{0x28, 0x30, 0x38, 0x40, 0x48};
    const s32 equip_slot = detail::readField<s32>(stand_actor, 0x938);
    if (equip_slot >= 0 && equip_slot < 5 &&
        tryAttachNode(kEquipNodeOffsets[static_cast<size_t>(equip_slot)])) {
        return;
    }

    detail::vcallAt<void>(stand_actor, 0xe8, 0x56c, -1, actor,
                          botw::global_ptr_at<u8, 0x1003a1f8u>(),
                          botw::global_ptr_at<u8, 0x1003a1f4u>(), 0u, 0u);
    botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(display_child, 4), stand_actor, 0u);
    setFinished();
}

BOTW_EXPORT(0x0218bd00, &EquipDisplay::construct);
BOTW_EXPORT(0x0218bee8, &EquipDisplay::enter_);
BOTW_EXPORT(0x0218bef4, &EquipDisplay::calc_);
BOTW_EXPORT(0x0218c450, &EquipDisplay::loadParams_);

BOTW_EXPORT(0x0218bee0, &EquipDisplay::init_);
BOTW_EXPORT(0x0218c44c, &EquipDisplay::leave_);
BOTW_EXPORT(0x0218c86c, &EquipDisplay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
