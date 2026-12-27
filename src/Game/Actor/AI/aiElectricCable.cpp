// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiElectricCable.h"

#include <array>
#include <bit>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ElectricCableUiInfo {
    std::array<be<u32>, 3> mPointA{};
    std::array<be<f32>, 3> mMid{};
    std::array<be<u32>, 3> mPointB{};
    u8 mHasCharge{};
    BOTW_PAD(0x25, 0x03);
    gptr<ksys::act::Actor> mActor{};
};
BOTW_CHECK_SIZE(ElectricCableUiInfo, 0x2c);

void* cableOffsetPtr(void* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<void>(botw::host_to_guest(base) + offset);
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

void setMatrixTranslation(void* mtx, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(mtx, 0x0cu) = x;
    fieldAt<be<f32>>(mtx, 0x1cu) = y;
    fieldAt<be<f32>>(mtx, 0x2cu) = z;
}

void readMatrixTranslation(const void* mtx, std::array<be<u32>, 3>& out) {
    out[0] = fieldAt<be<u32>>(mtx, 0x0cu);
    out[1] = fieldAt<be<u32>>(mtx, 0x1cu);
    out[2] = fieldAt<be<u32>>(mtx, 0x2cu);
}

} // namespace

void ElectricCable::calc_() {
    void* actor = rawPtr(mActor);
    void* path = rawPtr(fieldAt<gptr<void>>(this, 0x2cu));

    if (actor != nullptr && path != nullptr) {
        if (!aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x100e756cu>())) {
            (void)aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x100e7598u>());
        }

        const s32 count = botw::abi::call<s32>(0x0314dae8u, path);
        const void* pt0 = botw::abi::call<const void*>(0x0314dba0u, path, 0);
        const f32 p0_x = static_cast<f32>(fieldAt<be<f32>>(pt0, 0x0u));
        const f32 p0_y = static_cast<f32>(fieldAt<be<f32>>(pt0, 0x4u));
        const f32 p0_z = static_cast<f32>(fieldAt<be<f32>>(pt0, 0x8u));

        void* global_obj =
            rawPtr(fieldAt<gptr<void>>(rawPtr(botw::global_at<gptr<void>, 0x1047c3d8u>()), 0xf0u));

        botw::GuestLocal<LocalStorage<0x30u>> mtx_a;
        botw::abi::call<void>(0x037985e0u, actor, mtx_a.ptr());
        botw::GuestLocal<LocalStorage<0x30u>> mtx_b;
        botw::abi::call<void>(0x03c7006cu, mtx_b.ptr(), p0_x, p0_y, p0_z);

        botw::GuestLocal<LocalStorage<0x30u>> mtx_world;
        if (global_obj != nullptr) {
            botw::abi::call<void>(0x034d3b80u, mtx_world.ptr(), global_obj,
                                  cableOffsetPtr(actor, 0x3b8u), mtx_b.ptr());
            botw::abi::call<void>(0x03c6fe5cu, mtx_world.ptr(), mtx_b.ptr());
        }

        botw::GuestLocal<std::array<be<u32>, 3>> prev_pos;
        readMatrixTranslation(mtx_b.ptr(), *prev_pos);
        setMatrixTranslation(mtx_a.ptr(), std::bit_cast<f32>(static_cast<u32>((*prev_pos)[0])),
                             std::bit_cast<f32>(static_cast<u32>((*prev_pos)[1])),
                             std::bit_cast<f32>(static_cast<u32>((*prev_pos)[2])));

        f32 min_dist = static_cast<f32>(botw::global_at<be<f32>, 0x100e7550u>());
        botw::GuestLocal<std::array<be<u32>, 3>> best_a;
        (*best_a)[0] = botw::global_at<be<u32>, 0x10549dd0u>();
        (*best_a)[1] = botw::global_at<be<u32>, 0x10549dd4u>();
        (*best_a)[2] = botw::global_at<be<u32>, 0x10549dd8u>();
        botw::GuestLocal<std::array<be<u32>, 3>> best_b;
        (*best_b)[0] = (*best_a)[0];
        (*best_b)[1] = (*best_a)[1];
        (*best_b)[2] = (*best_a)[2];

        if (count > 1) {
            const f32 radius = static_cast<f32>(botw::global_at<be<f32>, 0x100e7560u>());
            botw::GuestLocal<std::array<be<u32>, 3>> cur_pos;
            botw::GuestLocal<LocalStorage<0x30u>> mtx_cur_actor;
            botw::GuestLocal<LocalStorage<0x30u>> mtx_cur;

            for (s32 i = 1; i < count; ++i) {
                const void* pt = botw::abi::call<const void*>(0x0314dba0u, path, i);
                const f32 px = static_cast<f32>(fieldAt<be<f32>>(pt, 0x0u));
                const f32 py = static_cast<f32>(fieldAt<be<f32>>(pt, 0x4u));
                const f32 pz = static_cast<f32>(fieldAt<be<f32>>(pt, 0x8u));

                botw::abi::call<void>(0x037985e0u, actor, mtx_cur_actor.ptr());
                botw::abi::call<void>(0x03c7006cu, mtx_cur.ptr(), px, py, pz);

                if (global_obj != nullptr) {
                    botw::abi::call<void>(0x034d3b80u, mtx_world.ptr(), global_obj,
                                          cableOffsetPtr(actor, 0x3b8u), mtx_cur.ptr());
                    botw::abi::call<void>(0x03c6fe5cu, mtx_world.ptr(), mtx_cur.ptr());
                }

                readMatrixTranslation(mtx_cur.ptr(), *cur_pos);
                setMatrixTranslation(mtx_cur_actor.ptr(),
                                     std::bit_cast<f32>(static_cast<u32>((*cur_pos)[0])),
                                     std::bit_cast<f32>(static_cast<u32>((*cur_pos)[1])),
                                     std::bit_cast<f32>(static_cast<u32>((*cur_pos)[2])));

                if (i == 1) {
                    void* effect_a = botw::abi::call<void*>(
                        0x037a7f44u, actor, botw::global_ptr_at<const char, 0x100e75a4u>(),
                        botw::global_ptr_at<const char, 0x100e7578u>());
                    if (effect_a != nullptr) {
                        botw::abi::call<void>(0x03489a80u, effect_a, mtx_a.ptr(), radius);
                    }
                    fieldAt<be<u32>>(this, 0x30u) = (*prev_pos)[0];
                    fieldAt<be<u32>>(this, 0x34u) = (*prev_pos)[1];
                    fieldAt<be<u32>>(this, 0x38u) = (*prev_pos)[2];
                }

                if (i == count - 1) {
                    void* effect_b = botw::abi::call<void*>(
                        0x037a7f44u, actor, botw::global_ptr_at<const char, 0x100e75a4u>(),
                        botw::global_ptr_at<const char, 0x100e7588u>());
                    if (effect_b != nullptr) {
                        botw::abi::call<void>(0x03489a80u, effect_b, mtx_cur_actor.ptr(), radius);
                    }
                    fieldAt<be<u32>>(this, 0x3cu) = (*cur_pos)[0];
                    fieldAt<be<u32>>(this, 0x40u) = (*cur_pos)[1];
                    fieldAt<be<u32>>(this, 0x44u) = (*cur_pos)[2];
                }

                const f32 dist =
                    botw::abi::call<f32>(0x0258de50u, this, prev_pos.ptr(), cur_pos.ptr());
                if (dist < min_dist) {
                    *best_a = *prev_pos;
                    *best_b = *cur_pos;
                    min_dist = dist;
                }

                *prev_pos = *cur_pos;
            }
        }

        if (void* marker = rawPtr(fieldAt<gptr<void>>(this, 0x48u)); marker != nullptr) {
            botw::abi::call<void>(0x03be18b8u, marker, best_a.ptr());
            marker = rawPtr(fieldAt<gptr<void>>(this, 0x48u));
            fieldAt<be<f32>>(marker, 0xb8u) = std::bit_cast<f32>(static_cast<u32>((*best_b)[0])) -
                                              std::bit_cast<f32>(static_cast<u32>((*best_a)[0]));
            fieldAt<be<f32>>(marker, 0xbcu) = std::bit_cast<f32>(static_cast<u32>((*best_b)[1])) -
                                              std::bit_cast<f32>(static_cast<u32>((*best_a)[1]));
            fieldAt<be<f32>>(marker, 0xc0u) = std::bit_cast<f32>(static_cast<u32>((*best_b)[2])) -
                                              std::bit_cast<f32>(static_cast<u32>((*best_a)[2]));
        }
    }

    bool has_charge = false;
    const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x100e7564u>());
    for (u32 i = 0; i < 2u; ++i) {
        void* sub = rawPtr(fieldAt<gptr<void>>(this, 0x24u + i * 4u));
        if (sub != nullptr && static_cast<f32>(fieldAt<be<f32>>(sub, 0x180u)) > threshold) {
            has_charge = true;
            break;
        }
    }

    if (fieldAt<u8>(rawPtr(mIsDisplayOnUI_m), 0x0u) != 0u) {
        const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x100e7568u>());
        botw::GuestLocal<ElectricCableUiInfo> info;
        info->mPointA[0] = fieldAt<be<u32>>(this, 0x30u);
        info->mPointA[1] = fieldAt<be<u32>>(this, 0x34u);
        info->mPointA[2] = fieldAt<be<u32>>(this, 0x38u);
        info->mPointB[0] = fieldAt<be<u32>>(this, 0x3cu);
        info->mPointB[1] = fieldAt<be<u32>>(this, 0x40u);
        info->mPointB[2] = fieldAt<be<u32>>(this, 0x44u);
        info->mMid[0] = (static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu)) +
                         static_cast<f32>(fieldAt<be<f32>>(this, 0x30u))) *
                        half;
        info->mMid[1] = (static_cast<f32>(fieldAt<be<f32>>(this, 0x40u)) +
                         static_cast<f32>(fieldAt<be<f32>>(this, 0x34u))) *
                        half;
        info->mMid[2] = (static_cast<f32>(fieldAt<be<f32>>(this, 0x44u)) +
                         static_cast<f32>(fieldAt<be<f32>>(this, 0x38u))) *
                        half;
        info->mHasCharge = has_charge ? 1u : 0u;
        info->mActor = mActor;
        botw::abi::call<void>(0x0307b810u, info.ptr());
    }

    auto* child = vcallGetCurrentChild();
    const bool child_active = virtualCall<u32>(child, 0x0Cu, 5u) != 0u ||
                              virtualCall<u32>(child, 0x0Cu, 4u) != 0u ||
                              virtualCall<u32>(child, 0x0Cu, 3u) != 0u;
    if (has_charge) {
        if (child_active &&
            aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x100e756cu>())) {
            botw::abi::call<void>(0x0258df18u, this);
            botw::abi::call<void>(0x0258df28u, this,
                                  botw::global_ptr_at<const char, 0x100e7574u>());
        }
    } else if (child_active) {
        botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x100e756cu>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x0258dd34u, this);
        }
    }
}

bool ElectricCable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc00u, 0x1048bc04u, 0x100e7528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7508u>>(type);
}

void ElectricCable::leave_() {}

void ElectricCable::loadParams_() { getMapUnitParam(&mIsDisplayOnUI_m, "IsDisplayOnUI"); }

BOTW_EXPORT(0x0258dfd8, &ElectricCable::calc_);
BOTW_EXPORT(0x0258e90c, &ElectricCable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258e5e8, &ElectricCable::leave_);
BOTW_EXPORT(0x0258e5ec, &ElectricCable::loadParams_);

} // namespace uking::ai
