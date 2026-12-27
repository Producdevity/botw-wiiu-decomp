// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutAfterJust.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct CutAfterJustTriggerKey {
    be<u32> word0{};
    be<u32> word1{};
};
BOTW_CHECK_SIZE(CutAfterJustTriggerKey, 0x08);

struct CutAfterJustActionReq {
    be<u32> field00{};
    be<u32> field04{};
    be<f32> field08{};
    be<f32> field0c{};
    be<u32> field10{};
    u8 flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1c{};
    be<u32> field20{};
    be<u32> field24{};
    u8 flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(CutAfterJustActionReq, 0x2c);

} // namespace

void PlayerCutAfterJust::calc_() {
    botw::abi::call<void>(0x02da4a04u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(detail::ptrOf(mActor), 0xdcc)) != 0u) {
        botw::abi::call<void>(0x0317295cu, detail::readGlobalPtr(0x1046ce48u),
                              detail::fieldPtr(detail::ptrOf(mActor), 0xdcc));
    }

    void* vel_ptr =
        botw::abi::call<void*>(0x0370eda4u, detail::readPtr(detail::ptrOf(mActor), 0x394));
    const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel_ptr);
    const u32 speed_bits = std::bit_cast<u32>(speed);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1ae8, speed_bits);
    detail::writeField<u32>(actor, 0x1ae4, speed_bits);

    const f32 one_f = detail::readGlobal<f32>(0x101c9e7cu);
    actor = detail::ptrOf(mActor);
    const f32 speed_scale = detail::readField<f32>(actor, 0x1b18);
    if (speed_scale < one_f) {
        const f32 scaled = detail::readField<f32>(actor, 0x1ae4) * speed_scale;
        detail::writeField<f32>(actor, 0x1ae8, scaled);
        detail::writeField<f32>(actor, 0x1ae4, scaled);
    }

    const f32 zero_f = detail::readGlobal<f32>(0x101c9e68u);
    const u32 zero_bits = detail::readGlobal<u32>(0x101c9e68u);
    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
        0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1ae4, zero_bits);
        detail::writeField<u32>(actor, 0x1ae8, zero_bits);
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys != nullptr) {
        botw::GuestLocal<sead::Vector3f> pos_buf{};
        if (botw::abi::call<u32>(0x0344a538u, phys, pos_buf.ptr()) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x12c8, detail::readField<u32>(pos_buf.ptr(), 0x00));
            detail::writeField<u32>(actor, 0x12cc, detail::readField<u32>(pos_buf.ptr(), 0x04));
            detail::writeField<u32>(actor, 0x12d0, detail::readField<u32>(pos_buf.ptr(), 0x08));
        }
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d89598u, actor, 1u, detail::readField<f32>(actor, 0x12cc));
    }

    auto check_trigger = [&](u32 event_id, const sead::SafeString* name_arg, u32 key_addr) {
        botw::GuestLocal<CutAfterJustTriggerKey> key{};
        key->word0 = detail::readGlobal<u32>(key_addr);
        key->word1 = detail::readGlobal<u32>(key_addr + 4u);
        return botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                    event_id, name_arg, 0u, 0u, key.ptr(), 1u) != 0u;
    };

    auto cur_as_equals = [&](u32 cstr_addr) {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(cstr_addr));
        return cur_as->isEqual(*target);
    };

    const f32 neg_one_f = detail::readGlobal<f32>(0x101c9e78u);
    const u32 neg_one_bits = detail::readGlobal<u32>(0x101c9e78u);

    if (check_trigger(0x2du, nullptr, 0x101c9dd0u)) {
        actor = detail::ptrOf(mActor);
        const auto* ride_str = botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 1u);
        const auto* state_str = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
        if (state_str->isEqual(*ride_str)) {
            if (botw::abi::call<u32>(0x02d353e0u, detail::ptrOf(mActor)) != 0u ||
                (detail::readField<u32>(detail::ptrOf(mActor), 0x83c) & 0x00200000u) != 0u) {
                void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
                const f32 blend_val = botw::abi::call<f32>(0x02c6aed8u, this);
                botw::abi::call<void>(0x03713060u, as_ctrl, 16u, 0u, blend_val);

                void* cur_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
                if (detail::readField<f32>(detail::ptrOf(mActor), 0x1ac4) >
                    detail::readGlobal<f32>(0x101c9e90u)) {
                    botw::abi::call<void>(0x037130a8u, cur_ctrl, 0u, 1u, 0u, one_f);
                    void* speed_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
                    const u32 ang_raw = botw::abi::call<u32>(
                        0x037cd5acu, detail::fieldPtr(detail::ptrOf(mActor), 0x169c));
                    const u64 ang_bits =
                        (0x43300000ull << 32) | static_cast<u64>(ang_raw ^ 0x80000000u);
                    const f32 ang_f = static_cast<f32>(std::bit_cast<f64>(ang_bits) -
                                                       detail::readGlobal<f64>(0x101c9e98u));
                    const f32 scaled_ang = ang_f * detail::readGlobal<f32>(0x1058039cu);
                    botw::abi::call<void>(0x03713060u, speed_ctrl, 6u, 0u, scaled_ang);
                } else {
                    botw::abi::call<void>(0x037130a8u, cur_ctrl, 0u, 1u, 0u, zero_f);
                    botw::abi::call<void>(
                        0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 6u, 0u, zero_f);
                }

                actor = detail::ptrOf(mActor);
                const s32 weapon_kind = detail::readField<s32>(actor, 0x914);
                f32 accept_time = detail::readField<f32>(detail::ptrOf(mLastCutAcceptTime_s), 0);
                const f32 slow_timer = detail::readField<f32>(actor, 0x179c);
                if (weapon_kind == 1) {
                    accept_time =
                        detail::readField<f32>(detail::ptrOf(mLastCutAcceptTimeLSword_s), 0);
                } else if (weapon_kind == 2) {
                    accept_time =
                        detail::readField<f32>(detail::ptrOf(mLastCutAcceptTimeSpear_s), 0);
                }

                if (slow_timer > accept_time) {
                    detail::writeField<s32>(actor, 0x19b8,
                                            detail::readField<s32>(actor, 0x19b8) + 1);
                    actor = detail::ptrOf(mActor);
                    botw::abi::call<void>(0x037130ccu, detail::readPtr(actor, 0x394), 0x2bu,
                                          detail::readField<u32>(actor, 0x19b8), 0u);
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101c9ea4u), 1u, neg_one_f);
                } else if (!cur_as_equals(0x101c9eb0u)) {
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101c9eb0u), 1u, neg_one_f);
                    detail::writeField<u32>(detail::ptrOf(mActor), 0x17a4, zero_bits);
                }

                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x83c,
                                        detail::readField<u32>(actor, 0x83c) & 0xffdfffffu);
            }
        }
    } else if (check_trigger(0u, nullptr, 0x101c9dd0u) &&
               botw::abi::call<u32>(0x02d353e0u, detail::ptrOf(mActor)) != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) | 0x00200000u);
    }

    botw::GuestLocal<sead::SafeString> action_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (check_trigger(3u, action_str.ptr(), 0x101c9dd8u)) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), action_str.ptr());
        if (cur_as_equals(0x101c9eb0u)) {
            void* cur_actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, cur_actor);
            botw::abi::call<void>(0x0294d2d4u, cur_actor, slot, 0x00040002u, action_str.ptr(), 0u,
                                  1u, one_f, one_f);
        } else {
            void* cur_actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, cur_actor);
            botw::abi::call<void>(0x0294d2d4u, cur_actor, slot, 0u, nullptr, 0u, 1u, one_f, one_f);
        }
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    } else {
        if (check_trigger(3u, nullptr, 0x101c9de0u)) {
            void* cur_actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, cur_actor);
            botw::GuestLocal<CutAfterJustActionReq> req{};
            req->field00 = 1u;
            req->field04 = 0u;
            req->field08 = one_f;
            req->field0c = one_f;
            req->field10 = 0xffffffffu;
            req->flag14 = 0u;
            req->field18 = 1u;
            req->field1c = 1u;
            req->field20 = 0u;
            req->field24 = 1u;
            req->flag28 = 0u;
            botw::abi::call<void>(0x0294cbccu, cur_actor, slot, req.ptr());
        }
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    }

    const f32 slow_thresh = detail::readGlobal<f32>(0x101c9ea0u);
    if (cur_as_equals(0x101c9eb0u)) {
        if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u ||
            botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x179c) > slow_thresh) {
                const u32 force_slow = detail::readField<u32>(detail::ptrOf(mForceSlowTime_s), 0);
                detail::writeField<u32>(actor, 0x17a0, force_slow);
                detail::writeField<u32>(actor, 0x17a4, neg_one_bits);
                detail::writeField<u32>(actor, 0x179c, force_slow);
            }
            detail::vcallAt<void>(this, 0x0c, 0x104);
        }

        if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) == 0u &&
            check_trigger(0x31u, nullptr, 0x101c9dd0u)) {
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x179c) > slow_thresh) {
                const u32 force_slow = detail::readField<u32>(detail::ptrOf(mForceSlowTime_s), 0);
                detail::writeField<u32>(actor, 0x17a0, force_slow);
                detail::writeField<u32>(actor, 0x179c, force_slow);
                detail::writeField<u32>(actor, 0x17a4, neg_one_bits);
            }
            setFailed();
        }
        return;
    }

    if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) == 0u &&
        (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
             0u ||
         check_trigger(0x31u, nullptr, 0x101c9dd0u))) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x17a0, zero_bits);
        detail::writeField<u32>(actor, 0x17a4, neg_one_bits);
        detail::writeField<u32>(actor, 0x179c, zero_bits);
    }

    actor = detail::ptrOf(mActor);
    if (detail::readField<f32>(actor, 0x179c) > slow_thresh) {
        detail::writeField<u32>(actor, 0x16dc, 0x4eu);
        return;
    }

    if (botw::abi::call<u32>(0x02da2328u, actor) == 0u &&
        botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) ==
            0u &&
        !check_trigger(0x31u, nullptr, 0x101c9dd0u)) {
        detail::writeField<u32>(detail::ptrOf(mActor), 0x16dc, 0x4eu);
        return;
    }

    setFailed();
}

void PlayerCutAfterJust::loadParams_() {
    getStaticParam(&mSlowContTime_s, "SlowContTime");
    getStaticParam(&mLastCutAcceptTime_s, "LastCutAcceptTime");
    getStaticParam(&mLastCutAcceptTimeLSword_s, "LastCutAcceptTimeLSword");
    getStaticParam(&mLastCutAcceptTimeSpear_s, "LastCutAcceptTimeSpear");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
}

bool PlayerCutAfterJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe88u, 0x10490efcu, 0x101c9e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9de8u>>(type);
}

bool PlayerCutAfterJust::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c6c910, &PlayerCutAfterJust::isChangeable);
BOTW_EXPORT(0x02c6b864, &PlayerCutAfterJust::calc_);
BOTW_EXPORT(0x02c6c3e4, &PlayerCutAfterJust::loadParams_);

BOTW_EXPORT(0x02c6c77c, &PlayerCutAfterJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6c8bc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
