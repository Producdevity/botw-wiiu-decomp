// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerUnequip.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct UnequipPlayerView {
    BOTW_PAD(0x00, 0xfc);
    gptr<void> mSubFc{};
    BOTW_PAD(0x100, 0x4fc - 0x100);
    gptr<be<u32>> mSub4fc{};
    BOTW_PAD(0x500, 0x83c - 0x500);
    be<u32> mFlags83c{};
};
BOTW_CHECK_OFFSET(UnequipPlayerView, mSubFc, 0xfc);
BOTW_CHECK_OFFSET(UnequipPlayerView, mSub4fc, 0x4fc);
BOTW_CHECK_OFFSET(UnequipPlayerView, mFlags83c, 0x83c);

struct UnequipSlotView {
    BOTW_PAD(0x00, 0x0c);
    be<u8> mEnabled{};
    BOTW_PAD(0x0d, 0x03);
};
BOTW_CHECK_SIZE(UnequipSlotView, 0x10);
BOTW_CHECK_OFFSET(UnequipSlotView, mEnabled, 0x0c);

} // namespace

void PlayerUnequip::leave_() {
    auto* player = reinterpret_cast<UnequipPlayerView*>(detail::ptrOf(mActor));
    player->mFlags83c = static_cast<u32>(player->mFlags83c) & ~0x80u;
    botw::abi::call<void>(0x02d4a7e4u, player);
    const bool has_sub = detail::ptrOf(player->mSubFc) != nullptr ||
                         (detail::ptrOf(player->mSub4fc) != nullptr &&
                          (static_cast<u32>(*detail::ptrOf(player->mSub4fc)) & 0x20000u) != 0);
    if (has_sub) {
        for (s32 i = 0; i < 4; ++i) {
            auto* slots = detail::vcallAt<UnequipSlotView*>(player, 0xe8, 0x314);
            if (static_cast<u8>(slots[i].mEnabled) == 0) {
                if (i != 1 && i != 3) {
                    botw::abi::call<void>(0x031cb9ecu, detail::readGlobalPtr(0x1046d3acu));
                }
                auto* slots2 = detail::vcallAt<UnequipSlotView*>(player, 0xe8, 0x314);
                slots2[i].mEnabled = 1;
            }
        }
    }
    if (detail::vcallAt<u32>(player, 0xe8, 0x58c) != 0) {
        botw::abi::call<void>(0x02d7a66cu, player);
    }
}

bool PlayerUnequip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049009cu, 0x10491140u, 0x101dbe44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dbe34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dbe24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dbe14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dbe04u>>(type);
}

void PlayerUnequip::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    u32 res_1 = botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
        return;
    } else {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
        if ((val_3 & 0x80u) == 0u) {
            detail::setFinished(this);
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
            if (res_4 == 0) {
                return;
            }
            botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
            return;
        } else {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                    static_cast<u32>((val_5 & 0xffffff7fu)));
            botw::abi::call<void>(0x02d4a7e4u, detail::ptrOf(mActor));
            detail::setFinished(this);
            u32 res_6 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
            return;
        }
    }
}

BOTW_EXPORT(0x02cee864, &PlayerUnequip::calc_);
BOTW_EXPORT(0x02cee908, &PlayerUnequip::leave_);
BOTW_EXPORT(0x02cef450, &PlayerUnequip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
