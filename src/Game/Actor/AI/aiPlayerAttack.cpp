#include "Game/Actor/AI/aiPlayerAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void PlayerAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    auto* player = rawPtr(mActor);
    if ((static_cast<u32>(fieldAt<be<u32>>(player, 0x850u)) & 0x200u) != 0u) {
        aiChangeChildRaw(this, rodataStr<0x101de2b0u>(""));
        return;
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(player, 0x83cu)) & 0x200u) != 0u) {
        fieldAt<be<u32>>(player, 0x83cu) =
            static_cast<u32>(fieldAt<be<u32>>(player, 0x83cu)) & ~0x200u;
        aiChangeChildRaw(this, rodataStr<0x101de28cu>(""));
        return;
    }

    if (static_cast<f32>(fieldAt<be<f32>>(player, 0x19d0u)) >
        static_cast<f32>(botw::global_at<be<f32>, 0x101de278u>())) {
        aiChangeChildRaw(this, rodataStr<0x101de2c0u>(""));
        return;
    }

    if (botw::abi::call<u32>(0x02d353e0u, player) == 0u ||
        botw::abi::call<u32>(0x02da3414u, rawPtr(mActor)) == 0u) {
        const u32 res = botw::abi::call<u32>(
            0x02de42bcu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x1298u)), 5u);
        auto* cur_player = rawPtr(mActor);
        if (res != 0u &&
            ((static_cast<u32>(fieldAt<be<u32>>(cur_player, 0x83cu)) >> 3) & 1u) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x101de27cu>(""));
            return;
        }
        if (static_cast<s32>(fieldAt<be<s32>>(cur_player, 0x914u)) == 1) {
            if (virtualCall<u32>(cur_player, 0xe8u, 226u) == 0u &&
                botw::abi::call<u32>(0x02d72808u, rawPtr(mActor)) == 0u) {
                if (botw::abi::call<u32>(0x02da2af4u, rawPtr(mActor)) != 0u) {
                    aiChangeChildRaw(this, rodataStr<0x101de2d4u>(""));
                    return;
                }
                aiChangeChildRaw(this, rodataStr<0x101de2a4u>(""));
                return;
            }
            if (botw::abi::call<u32>(0x02da2af4u, rawPtr(mActor)) != 0u) {
                aiChangeChildRaw(this, rodataStr<0x101de2e8u>(""));
                return;
            }
            aiChangeChildRaw(this, rodataStr<0x101de2a4u>(""));
            return;
        }
        if (botw::abi::call<u32>(0x02da2af4u, cur_player) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x101de2e8u>(""));
            return;
        }
        aiChangeChildRaw(this, rodataStr<0x101de2a4u>(""));
        return;
    }

    if (static_cast<s32>(fieldAt<be<s32>>(rawPtr(mActor), 0x914u)) == 1) {
        aiChangeChildRaw(this, rodataStr<0x101de2d4u>(""));
    } else {
        aiChangeChildRaw(this, rodataStr<0x101de2e8u>(""));
    }
}

void PlayerAttack::calc_() {
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    const bool is_attack_child = aiIsCurrentChildRaw(this, rodataStr<0x101de314u>("")) ||
                                 aiIsCurrentChildRaw(this, rodataStr<0x101de320u>("")) ||
                                 aiIsCurrentChildRaw(this, rodataStr<0x101de344u>("")) ||
                                 aiIsCurrentChildRaw(this, rodataStr<0x101de358u>("")) ||
                                 aiIsCurrentChildRaw(this, rodataStr<0x101de368u>(""));
    if (is_attack_child) {
        auto* actor = rawPtr(mActor);
        if (botw::abi::call<u32>(0x02d35ac8u, actor) != 0u &&
            botw::abi::call<u32>(0x02d6e51cu, rawPtr(mActor)) != 0u) {
            auto* p = rawPtr(mActor);
            if (((static_cast<u32>(fieldAt<be<u32>>(p, 0x8e4u)) >> 15) & 1u) == 0u ||
                static_cast<s32>(fieldAt<be<s32>>(p, 0x914u)) != 0) {
                botw::abi::call<void>(0x02cff44cu, this, rodataStr<0x101de37cu>(""), nullptr);
            }
        }
        return;
    }

    const auto checkActionAndName = [this]() -> bool {
        botw::GuestLocal<sead::SafeString> key_ss(botw::global_at<sead::SafeString, 0x101de1e0u>());
        if (botw::abi::call<u32>(0x0370f324u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                 0x2du, 0u, 0u, 0u, key_ss.ptr(), 1u) == 0u) {
            return false;
        }
        auto* actor = rawPtr(mActor);
        const auto* target_str = botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 1u);
        const auto& cur_str = fieldAt<sead::SafeString>(actor, 0x91cu);
        return cur_str.isEqual(*target_str);
    };

    if (aiIsCurrentChildRaw(this, rodataStr<0x101de304u>(""))) {
        if (!checkActionAndName())
            return;
        auto* p = rawPtr(mActor);
        if (botw::abi::call<u32>(0x02d353e0u, p) == 0u &&
            botw::abi::call<u32>(0x02d43414u, p) == 0u) {
            return;
        }
    } else {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x101de32cu>("")))
            return;
        if (!checkActionAndName())
            return;
        if (botw::abi::call<u32>(0x02d353e0u, rawPtr(mActor)) == 0u)
            return;
        auto* p = rawPtr(mActor);
        if (static_cast<f32>(fieldAt<be<f32>>(p, 0x179cu)) >
            static_cast<f32>(botw::global_at<be<f32>, 0x101de300u>())) {
            return;
        }
    }

    auto* p = rawPtr(mActor);
    const auto val_2f8 = botw::global_at<be<u32>, 0x101de2f8u>();
    const auto val_278 = botw::global_at<be<u32>, 0x101de278u>();
    fieldAt<be<u32>>(p, 0x1790u) = val_2f8;
    fieldAt<be<u32>>(p, 0x1794u) = val_2f8;
    fieldAt<be<u32>>(p, 0x1798u) = val_278;

    fieldAt<be<s32>>(rawPtr(mActor), 0x19b8u) = 1;
    fieldAt<be<u32>>(rawPtr(mActor), 0x83cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x83cu)) | 0x01000000u;
    fieldAt<be<u32>>(rawPtr(mActor), 0x83cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x83cu)) & ~0x00200000u;

    auto* p2 = rawPtr(mActor);
    const s32 atk_cnt =
        botw::abi::call<s32>(0x02da25a8u, p2, static_cast<s32>(fieldAt<be<s32>>(p2, 0x914u)));
    const u32 mode = (static_cast<s32>(fieldAt<be<s32>>(p2, 0x19b8u)) < atk_cnt) ? 1u : 2u;
    fieldAt<be<u32>>(rawPtr(mActor), 0x19b0u) = mode;

    auto* p3 = rawPtr(mActor);
    if (static_cast<f32>(fieldAt<be<f32>>(p3, 0x1ac4u)) >
        static_cast<f32>(botw::global_at<be<f32>, 0x101de2fcu>())) {
        botw::GuestLocal<be<u32>> target_slot(fieldAt<be<u32>>(p3, 0x169cu));
        botw::GuestLocal<be<u32>> target_mask(
            static_cast<u32>(botw::global_at<be<u32>, 0x1031c9f4u>()) & 0x20000000u);
        const u32 res = botw::abi::call<u32>(0x02d69d4cu, p3, target_slot.ptr(), target_mask.ptr());
        fieldAt<be<u32>>(rawPtr(mActor), 0x16f0u) = res;
    } else {
        fieldAt<be<s32>>(p3, 0x16f0u) = -1;
    }

    botw::abi::call<void>(0x02cff44cu, this, rodataStr<0x101de314u>(""), nullptr);
}

bool PlayerAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901e0u, 0x10491188u, 0x101de208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de1e8u>>(type);
}

BOTW_EXPORT(0x02cfef18, (&constructAiZero<PlayerAttack, kAiCtor, 0x101de398u>));
BOTW_EXPORT(0x02cff26c, &PlayerAttack::enter_);
BOTW_EXPORT(0x02cff450, &PlayerAttack::calc_);
BOTW_EXPORT(0x02cffc90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02cffccc, &aiPostLeave);
BOTW_EXPORT(0x02cffcd8, &PlayerAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cffd94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
