// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerClimbRest.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ClimbRestPlayerView {
    BOTW_PAD(0x00, 0x12a8);
    be<u8> mFlag12a8{};
};
BOTW_CHECK_OFFSET(ClimbRestPlayerView, mFlag12a8, 0x12a8);

inline u32 checkAnimEvent(void* actor, u32 event_code) {
    botw::GuestLocal<std::array<be<u32>, 2>> mask;
    (*mask)[0] = detail::readGlobal<u32>(0x101c988cu);
    (*mask)[1] = detail::readGlobal<u32>(0x101c9890u);
    return botw::abi::call<u32>(0x0370f324u, detail::readPtr(actor, 0x394), event_code, 0u, 0u, 0u,
                                mask.ptr(), 1u);
}

inline void setEquipFlag(void* actor, u8 value) {
    const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
    auto* eq = detail::vcallAt<u8*>(actor, 0xe8, 0x314);
    if (slot < 6u)
        eq += slot * 16u;
    eq[0x0c] = value;
}

inline void* castHeldObj(u8* actor_link) {
    void* obj = botw::abi::call<void*>(0x0378de50u, actor_link, 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x101c98c4u);
    }
    if (obj != nullptr &&
        detail::vcallAt<u32>(obj, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
        obj = nullptr;
    }

    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x101c98e4u);
    }
    if (obj != nullptr &&
        detail::vcallAt<u32>(obj, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x104864a4u>()) != 0u) {
        return obj;
    }
    return nullptr;
}

} // namespace

void PlayerClimbRest::calc_() {
    botw::abi::call<void>(0x02d7af44u, detail::ptrOf(mActor),
                          botw::global_ptr_at<u8, 0x10549dd0u>());

    const auto* cur_name = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    botw::GuestLocal<sead::SafeString> start_name(sead::SafeString::fromGuestAddr(0x101c9938u));
    if (cur_name->isEqual(*start_name)) {
        if (checkAnimEvent(detail::ptrOf(mActor), 0x53u) != 0u)
            setEquipFlag(detail::ptrOf(mActor), 0u);

        if (checkAnimEvent(detail::ptrOf(mActor), 0x46u) != 0u) {
            void* actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
            botw::abi::call<void>(0x0200848cu, actor, slot);
            setEquipFlag(detail::ptrOf(mActor), 1u);
        }

        botw::GuestLocal<std::array<be<u32>, 2>> anim_arg;
        (*anim_arg)[0] = detail::readGlobal<u32>(0x101c9884u);
        (*anim_arg)[1] = detail::readGlobal<u32>(0x101c9888u);
        botw::abi::call<void>(0x03712cfcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u,
                              anim_arg.ptr());

        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            void* actor = detail::ptrOf(mActor);
            if (detail::readField<u8>(actor, 0x12a9) != 0u ||
                botw::abi::call<u32>(0x02de42bcu, detail::readPtr(actor, 0x1298), 0xeu) != 0u) {
                if (void* obj = castHeldObj(mActorLink18); obj != nullptr) {
                    void* ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
                    const u32 val = botw::abi::call<u32>(0x03798bf0u, obj);
                    botw::abi::call<void>(0x0370ee34u, ctrl, 0x2cu, val, 0u);
                }
                void* actor_flags_a = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_a, 0x8dc,
                                        detail::readField<u32>(actor_flags_a, 0x8dc) & ~0x200u);
                void* actor_flags_b = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_b, 0x8e4,
                                        detail::readField<u32>(actor_flags_b, 0x8e4) & ~0x10u);
                void* actor_flags_c = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_c, 0x8e0,
                                        detail::readField<u32>(actor_flags_c, 0x8e0) & ~0x200u);
                const f32 param = detail::readGlobal<f32>(0x101c9914u);
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      botw::global_ptr_at<u8, 0x101c9944u>(), 1u, param);
            } else {
                void* actor_flags_a = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_a, 0x8dc,
                                        detail::readField<u32>(actor_flags_a, 0x8dc) | 0x200u);
                void* actor_flags_b = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_b, 0x8e4,
                                        detail::readField<u32>(actor_flags_b, 0x8e4) | 0x10u);
                void* actor_flags_c = detail::ptrOf(mActor);
                detail::writeField<u32>(actor_flags_c, 0x8e0,
                                        detail::readField<u32>(actor_flags_c, 0x8e0) | 0x200u);
            }
        }

        if (botw::abi::call<u32>(0x0378da88u, mActorLink18) == 0u) {
            botw::abi::call<void>(0x0378da14u, mActorLink18);
            setFailed();
        }
        return;
    }

    const auto* rest_cur_name = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
    botw::GuestLocal<sead::SafeString> rest_name(sead::SafeString::fromGuestAddr(0x101c9950u));
    if (rest_cur_name->isEqual(*rest_name)) {
        const f32 energy = static_cast<f32>(*detail::ptrOf(mEnergyClimb_s));
        botw::abi::call<void>(0x02d90a54u, detail::ptrOf(mActor), 0u, energy);

        if (checkAnimEvent(detail::ptrOf(mActor), 0x53u) != 0u)
            setEquipFlag(detail::ptrOf(mActor), 0u);

        if (checkAnimEvent(detail::ptrOf(mActor), 0x54u) != 0u) {
            setEquipFlag(detail::ptrOf(mActor), 1u);
            botw::abi::call<void>(0x0378da14u, mActorLink18);
        }

        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            setFailed();
        }
        return;
    }

    if (checkAnimEvent(detail::ptrOf(mActor), 0x45u) != 0u) {
        if (void* obj = castHeldObj(mActorLink18); obj != nullptr) {
            if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) != 0u) {
                detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x524, 3u, obj, 0u, 0u);
                auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
                eq[0x3c] = 0u;
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
            } else {
                void* actor = detail::ptrOf(mActor);
                const u32 slot = botw::abi::call<u32>(0x02da588cu, actor);
                detail::vcallAt<void>(actor, 0xe8, 0x524, slot, obj, 0u, 0u);
                setEquipFlag(detail::ptrOf(mActor), 0u);
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
            }
        }
    }

    if (checkAnimEvent(detail::ptrOf(mActor), 0x54u) != 0u)
        botw::abi::call<void>(0x02c68bb4u, this);

    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
        0u) {
        setFinished();
    }
}

void PlayerClimbRest::leave_() {
    if (botw::abi::call<u32>(0x0378da88u, mActorLink18) != 0u) {
        void* obj = botw::abi::call<void*>(0x0378de50u, mActorLink18, 0u, 0u);
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x101c98c4u);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            obj = nullptr;
        }

        if (detail::readGlobal<u32>(0x10486440u) == 0u) {
            detail::writeGlobal<u32>(0x10486440u, 1u);
            detail::writeGlobal<u32>(0x104864a4u, 0x101c98e4u);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u) {
            if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) != 0u) {
                detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x524, 3u, obj, 0u, 0u);
                auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
                eq[0x3c] = 0;
                auto* player = reinterpret_cast<ClimbRestPlayerView*>(detail::ptrOf(mActor));
                player->mFlag12a8 = 1;
            } else {
                const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
                detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x524, slot, obj, 0u, 0u);
                const u32 slot2 = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
                auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
                if (slot2 < 6u)
                    eq += slot2 * 16u;
                eq[0x0c] = 0;
                auto* player = reinterpret_cast<ClimbRestPlayerView*>(detail::ptrOf(mActor));
                player->mFlag12a8 = 0;
            }
        }
        botw::abi::call<void>(0x02c68bb4u, this);
    } else {
        const u32 slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(mActor));
        auto* eq = detail::vcallAt<u8*>(detail::ptrOf(mActor), 0xe8, 0x314);
        if (slot < 6u)
            eq += slot * 16u;
        eq[0x0c] = 1;
    }

    botw::abi::call<void>(0x02d8173cu, detail::ptrOf(mActor));
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        botw::GuestLocal<be<u32>> flag(1u);
        botw::abi::call<void>(0x0344a898u, body, flag.ptr());
    }
}

void PlayerClimbRest::loadParams_() { getStaticParam(&mEnergyClimb_s, "EnergyClimb"); }

bool PlayerClimbRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe7cu, 0x10490ef0u, 0x101c9904u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c98f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c98b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c98a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9894u>>(type);
}

bool PlayerClimbRest::isChangeable() const { return false; }

bool PlayerClimbRest::handleMessage_(const ksys::Message& message) {
    u32 res_1 = detail::vcallAt<u32>(&message, 0x0, 0x24, &message);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    return (((val_2 ^ 0x7800005u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x02c68de8, &PlayerClimbRest::calc_);
BOTW_EXPORT(0x02c69664, &PlayerClimbRest::leave_);
BOTW_EXPORT(0x02c69910, &PlayerClimbRest::handleMessage_);
BOTW_EXPORT(0x02c698d0, &PlayerClimbRest::loadParams_);

BOTW_EXPORT(0x02c69c14, &PlayerClimbRest::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c69db0, &PlayerClimbRest::isChangeable);

} // namespace uking::action
