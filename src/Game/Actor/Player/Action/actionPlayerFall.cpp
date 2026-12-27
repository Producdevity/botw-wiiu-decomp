// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFall.h"

#include "Game/Actor/Action/actorCastView.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

namespace {

struct PlayerFallActorView {
    BOTW_PAD(0x00, 0x840);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x234c - 0x844);
    u8 mLandHandle[4];
};
BOTW_CHECK_OFFSET(PlayerFallActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerFallActorView, mLandHandle, 0x234c);

void initSafeStringPair(sead::SafeString* out, u32 str_addr, u32 vtbl_addr) {
    detail::writeField<u32>(out, 0x0, detail::readGlobal<u32>(str_addr));
    detail::writeField<u32>(out, 0x4, detail::readGlobal<u32>(vtbl_addr));
}

} // namespace

void PlayerFall::enter_(ksys::act::ai::InlineParamPack* params) {
    void* player = detail::ptrOf(mActor);
    const u32 flag_5d4 = detail::vcallAt<u32>(player, 0xe8, 0x5d4);
    const u32 flag_5dc = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5dc);

    PlayerAction::enter_(params);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 2u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x08000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x10000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e0, detail::readField<u32>(player, 0x8e0) | 4u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x00020000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x00100000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x00200000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x80u);

    botw::GuestLocal<sead::SafeString> key_1(sead::SafeString::fromGuestAddr(0x101ceadcu));
    const auto* as_str1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
    if (as_str1->isEqual(*key_1)) {
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x8000u);
    }

    const u32 bits_ac0 = detail::readGlobal<u32>(0x101ceac0u);
    const f32 blend = detail::readGlobal<f32>(0x101ceac0u);
    if ((flag_5d4 | flag_5dc) != 0u) {
        const u32 res = botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor));
        const u32 time_bits = (res == 0u)
                                  ? detail::readField<u32>(detail::ptrOf(mNoClimbTime_s), 0x0)
                                  : detail::readField<u32>(detail::ptrOf(mNoClimbTimeTired_s), 0x0);
        player = detail::ptrOf(mActor);
        detail::writeField<u32>(player, 0x1800, time_bits);
        detail::writeField<u32>(player, 0x17fc, time_bits);
        detail::writeField<u32>(player, 0x1804, bits_ac0);
    }

    const u32 bits_ac4 = detail::readGlobal<u32>(0x101ceac4u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1304, bits_ac0);
    detail::writeField<u32>(player, 0x1300, bits_ac4);
    detail::writeField<u32>(player, 0x12fc, bits_ac4);

    const u32 no_disp_bits = detail::readField<u32>(detail::ptrOf(mNoDispDisableAppTime_s), 0x0);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1310, bits_ac0);
    detail::writeField<u32>(player, 0x130c, no_disp_bits);
    detail::writeField<u32>(player, 0x1308, no_disp_bits);

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1314, bits_ac4);
    detail::writeField<u32>(player, 0x1318, bits_ac4);
    detail::writeField<u32>(player, 0x131c, bits_ac0);

    botw::GuestLocal<sead::SafeString> key_0(sead::SafeString::fromGuestAddr(0x101cead4u));
    const auto* as_str0 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    if (!as_str0->isEqual(*key_0)) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cead4u),
                              1u, blend);
    }

    player = detail::ptrOf(mActor);
    const f32 off_x = detail::readGlobal<f32>(0x101ceac8u);
    const f32 off_y1 = detail::readGlobal<f32>(0x101ceaccu);
    const f32 off_y2 = detail::readGlobal<f32>(0x101cead0u);
    const f32 pos_x = detail::readField<f32>(player, 0x1238);
    const f32 pos_y = detail::readField<f32>(player, 0x123c);
    const u32 pos_z_bits = detail::readField<u32>(player, 0x1240);

    botw::GuestLocal<sead::Vector3f> vec_a{};
    vec_a->x = pos_x + off_x;
    vec_a->y = pos_y + off_y1;
    detail::writeField<u32>(vec_a.ptr(), 0x8, pos_z_bits);

    botw::GuestLocal<sead::Vector3f> vec_b{};
    vec_b->x = pos_x + off_x;
    vec_b->y = pos_y + off_y2;
    detail::writeField<u32>(vec_b.ptr(), 0x8, pos_z_bits);

    u8 flag_12a8 = 0u;
    if (botw::abi::call<u32>(0x02d72c20u, player) != 0u) {
        player = detail::ptrOf(mActor);
        if (((detail::readField<u32>(player, 0x840) >> 3) & 1u) == 0u) {
            if (botw::abi::call<u32>(0x02d85374u, player, vec_a.ptr(), vec_b.ptr(), 0u, 0u) == 0u)
                flag_12a8 = 1u;
        }
    }
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, flag_12a8);

    if (void* obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); obj != nullptr) {
        if (((detail::readField<u16>(obj, 0xe6) >> 2) & 1u) != 0u) {
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x854,
                                    detail::readField<u32>(player, 0x854) | 0x00080000u);
        }
    }

    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x83c, detail::readField<u32>(player, 0x83c) & ~0x01000000u);

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        auto* found = botw::abi::call<ksys::act::Actor*>(
            0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
        if (auto* target =
                dynamicCastActor<ksys::act::BaseProc, 0x10485cd8u, 0x10485cdcu, 0x101cea90u>(
                    found)) {
            target->wakeUp(0u);
        }
    }
}

void PlayerFall::calc_() {
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x614) != 0u) {
        botw::GuestLocal<sead::SafeString> key_54{};
        initSafeStringPair(key_54.ptr(), 0x101cea58u, 0x101cea5cu);
        bool should_clear = true;
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x54u,
                                 0u, 1u, 1u, key_54.ptr(), 1u) == 0u) {
            botw::GuestLocal<sead::SafeString> key_f4(sead::SafeString::fromGuestAddr(0x101ceaf4u));
            const auto* as_str = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u);
            if (as_str->isEqual(*key_f4))
                should_clear = false;
        }
        if (should_clear) {
            void* player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x8dc,
                                    detail::readField<u32>(player, 0x8dc) & ~0x8000u);
            auto* found = botw::abi::call<ksys::act::Actor*>(
                0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
            if (auto* target =
                    dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101cea90u>(found)) {
                botw::abi::call<void>(0x0378a24cu, target, 0u);
            }
        }
    }

    const f32 c_zero = detail::readGlobal<f32>(0x101ceaecu);
    void* player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x840) >> 0x15) & 1u) != 0u) {
        if (detail::readField<f32>(player, 0x1314) > c_zero) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x1314));
        } else {
            detail::vcallAt<void>(player, 0xe8, 0x724, 0u);
        }
        player = detail::ptrOf(mActor);
    }

    botw::abi::call<void>(0x02da383cu, player);

    player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x840) >> 8) & 1u) != 0u &&
        detail::readField<u8>(player, 0x901) == 0u) {
        botw::abi::call<void>(0x02d9cfecu, player);
        player = detail::ptrOf(mActor);
    }

    if (detail::readField<u8>(player, 0x12a8) != 0u &&
        ((detail::readField<u32>(player, 0x840) >> 0x15) & 1u) == 0u &&
        !(detail::readField<f32>(player, 0x179c) > c_zero) &&
        (detail::readField<u32>(player, 0x854) & 0x00080000u) == 0u) {
        if (void* obj = botw::abi::call<void*>(0x037966a8u, player); obj != nullptr) {
            if (((detail::readField<u16>(obj, 0xe6) >> 4) & 1u) == 0u)
                detail::writeField<s32>(detail::ptrOf(mActor), 0x16dc, 9);
        }
        player = detail::ptrOf(mActor);
    }

    botw::GuestLocal<be<u32>> target_dir{};
    *target_dir = detail::readGlobal<u32>(0x101ceac8u);
    botw::abi::call<void>(0x037945e8u, detail::fieldPtr(player, 0x1ae4), target_dir.ptr(),
                          detail::readGlobal<f32>(0x101ceaf0u));

    player = detail::ptrOf(mActor);
    if (detail::readField<f32>(player, 0x1308) > c_zero) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x1308));
    } else {
        detail::writeField<u32>(player, 0x8e4,
                                detail::readField<u32>(player, 0x8e4) & ~0x00200000u);
    }

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x901) != 0u &&
        botw::abi::call<u32>(0x0378af4cu, player) != 0u) {
        player = detail::ptrOf(mActor);
        if (detail::readField<f32>(player, 0x123c) > detail::readField<f32>(player, 0x1254)) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(player, 0x12fc));
            player = detail::ptrOf(mActor);
            if (!(detail::readField<f32>(player, 0x12fc) > c_zero))
                detail::vcallAt<void>(player, 0xe8, 0x724, 0u);
        } else {
            const u32 bits_ac4 = detail::readGlobal<u32>(0x101ceac4u);
            const u32 bits_ac0 = detail::readGlobal<u32>(0x101ceac0u);
            detail::writeField<u32>(player, 0x12fc, bits_ac4);
            detail::writeField<u32>(player, 0x1304, bits_ac0);
            detail::writeField<u32>(player, 0x1300, bits_ac4);
        }
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerFall::leave_() {
    auto* player = reinterpret_cast<PlayerFallActorView*>(detail::ptrOf(mActor));
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x02000000u;
    if (detail::vcallAt<u32>(player, 0xe8, 0x614) == 0)
        return;
    auto* found = botw::abi::call<ksys::act::Actor*>(0x0378de50u, player->mLandHandle, 0, 0);
    if (auto* target = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x101cea90u>(found)) {
        botw::abi::call<void>(0x0378a24cu, target, 0);
    }
}

void PlayerFall::loadParams_() {
    getStaticParam(&mNoClimbTime_s, "NoClimbTime");
    getStaticParam(&mNoClimbTimeTired_s, "NoClimbTimeTired");
    getStaticParam(&mNoDispDisableAppTime_s, "NoDispDisableAppTime");
}

bool PlayerFall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101ceab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ceaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cea80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cea70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cea60u>>(type);
}

bool PlayerFall::isChangeable() const { return true; }

BOTW_EXPORT(0x02c8cd4c, &PlayerFall::enter_);
BOTW_EXPORT(0x02c8d250, &PlayerFall::calc_);
BOTW_EXPORT(0x02c8d5f4, &PlayerFall::leave_);
BOTW_EXPORT(0x02c8d6c4, &PlayerFall::loadParams_);

BOTW_EXPORT(0x02c8da10, &PlayerFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8db50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c8dba4, &PlayerFall::isChangeable);

} // namespace uking::action
