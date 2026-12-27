// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTreeClimb.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerTreeClimb::calc_() {
    void* player = detail::ptrOf(mActor);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    void* g_world = detail::readGlobalPtr(0x1047c258u);
    void* slot_ptr = detail::readPtr(g_world, 0xc0 + (idx < 3u ? static_cast<s32>(idx * 4u) : 0));
    const f32 dt = botw::global_at<be<f32>, 0x101db370u>() * detail::readField<f32>(slot_ptr, 0x00);
    botw::abi::call<void>(0x020077e4u, detail::fieldPtr(player, 0x12d4),
                          detail::fieldPtr(player, 0x12c8), dt);

    auto is_blocked = [](void* mgr) {
        return ((detail::readField<u32>(mgr, 0x4c) >> 4) & 1u) != 0u &&
               botw::abi::call<u32>(0x02a2d920u, mgr, 5u) != 0u;
    };

    void* mgr = detail::readGlobalPtr(0x10463798u);
    if (!is_blocked(mgr)) {
        const u32 res = botw::abi::call<u32>(0x02d33190u, detail::ptrOf(mActor));
        detail::writeField<u8>(this, 0x10, static_cast<u8>(res ^ 1u));
        void* p = detail::ptrOf(mActor);
        if (botw::abi::call<u32>(0x02de42bcu, detail::readPtr(p, 0x1298), 0x21u) != 0u) {
            const u32 flags110 = detail::readField<u32>(detail::readPtr(p, 0x1298), 0x110);
            if ((flags110 & 0x10000u) == 0u && (flags110 & 0x40000u) == 0u &&
                (flags110 & 0x80000u) == 0u &&
                botw::abi::call<u32>(0x02d33bb4u, detail::ptrOf(mActor)) != 0u) {
                botw::abi::call<void>(0x02a2cbacu, mgr);
                detail::writeField<u8>(this, 0x10, 1u);
            }
        }
    } else {
        detail::writeField<u8>(this, 0x10, 0u);
    }

    const f32 blend_time = botw::global_at<be<f32>, 0x101db350u>();
    const f32 threshold = botw::global_at<be<f32>, 0x101db374u>();

    auto check_as_name = [this](u32 guest_str_addr) {
        auto* as_str = botw::abi::call<sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_str(
            sead::SafeString::fromGuestAddr(guest_str_addr));
        return as_str->isEqual(*target_str);
    };

    auto finish_as_update = [this]() -> void* {
        void* p = detail::ptrOf(mActor);
        void* as_info = botw::abi::call<void*>(0x0370edecu, detail::readPtr(p, 0x394));
        botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor),
                              detail::readField<f32>(as_info, 0x04));
        botw::GuestLocal<be<u32>> out_val;
        void* p2 = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d5a5d8u, p2, out_val.ptr());
        detail::writeField<u32>(p2, 0x1694, static_cast<u32>(*out_val));
        return botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    };

    void* body = nullptr;
    void* mgr2 = detail::readGlobalPtr(0x10463798u);
    if (is_blocked(mgr2)) {
        if (!check_as_name(0x101db378u)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101db378u), 1u, blend_time);
        }
        if (botw::abi::call<u32>(0x0307a2e4u) == 0u) {
            botw::GuestLocal<be<u32>> def_str;
            botw::abi::call<void>(0x02e65d74u, def_str.ptr());
            detail::writeField<u32>(detail::ptrOf(mActor), 0x12ec, static_cast<u32>(*def_str));
            botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor),
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x12ec));
        } else {
            const u32 raw = detail::readField<u32>(detail::ptrOf(mActor), 0x12ec);
            const u32 mask = botw::global_at<be<u32>, 0x1031c9f4u>();
            botw::GuestLocal<be<u32>> masked((raw + 0x80000000u) & mask);
            botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), masked.ptr());
        }
        body = finish_as_update();
    } else if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x654) != 0u) {
        if (!check_as_name(0x101db378u)) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101db378u), 1u, blend_time);
        }
        botw::GuestLocal<be<u32>> def_str;
        botw::abi::call<void>(0x02e65d74u, def_str.ptr());
        botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), def_str.ptr());
        body = finish_as_update();
    } else if (detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > threshold &&
               detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u) {
        bool do_change = !check_as_name(0x101db38cu);
        if (!do_change) {
            botw::GuestLocal<std::array<be<u32>, 2>> param_1b0;
            (*param_1b0)[0] = botw::global_at<be<u32>, 0x101db2f8u>();
            (*param_1b0)[1] = botw::global_at<be<u32>, 0x101db2fcu>();
            do_change =
                botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 2u,
                                     0u, 0u, 0u, param_1b0.ptr(), 1u) != 0u;
        }
        if (do_change) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101db38cu), 1u, blend_time);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
        }
        body = finish_as_update();
    } else {
        if (!check_as_name(0x101db378u)) {
            if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                     0u) != 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101db378u), 1u, blend_time);
            }
        }
        body = finish_as_update();
    }

    if (body != nullptr) {
        botw::abi::call<void>(0x0344b168u, body, detail::fieldPtr(detail::ptrOf(mActor), 0x12d4));
        botw::abi::call<void>(0x0344b1dcu, body, detail::fieldPtr(detail::ptrOf(mActor), 0x1568));
    }
    if (!(detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) > threshold))
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
}

bool PlayerTreeClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490088u, 0x1049112cu, 0x101db340u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db300u>>(type);
}

bool PlayerTreeClimb::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce9c28, &PlayerTreeClimb::calc_);
BOTW_EXPORT(0x02cea85c, &PlayerTreeClimb::isChangeable);
BOTW_EXPORT(0x02cea6c8, &PlayerTreeClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cea808, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce99ec, &constructActionWithPad<PlayerTreeClimb, 0x101db3acu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
