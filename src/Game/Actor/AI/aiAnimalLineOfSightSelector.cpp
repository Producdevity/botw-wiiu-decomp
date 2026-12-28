// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalLineOfSightSelector.h"

#include <array>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

bool queryLineOfSight(void* nav, void* los_cfg, const sead::Vector3f* target_pos, s32 gear,
                      f32 arg_f2) {
    u32 row = static_cast<u32>(fieldAt<be<u32>>(los_cfg, 0xb8u));
    const u32 table = static_cast<u32>(fieldAt<be<u32>>(los_cfg, 0xf4u));
    f32 scale{};
    if (gear == 0 || table == 0u) {
        scale = static_cast<f32>(botw::global_at<be<f32>, 0x1054d580u>());
    } else {
        const s32 count = static_cast<s32>(fieldAt<be<u32>>(los_cfg, 0xf8u));
        if (static_cast<s32>(row) >= count)
            row = 0u;
        const u32 addr = table + (row << 5) + (static_cast<u32>(gear) << 3) - 4u;
        scale = static_cast<f32>(*ptrFromGuest<const be<f32>>(addr));
    }
    const f32 dist = scale * static_cast<f32>(fieldAt<be<f32>>(los_cfg, 0xecu));
    return botw::abi::call<u32>(0x02b836ccu, dist, arg_f2, 0u, nav, target_pos) != 0u;
}

} // namespace

bool AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2ccu, 0x1048b2d0u, 0x100ca1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ca190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ca180u>>(type);
}

bool AnimalLineOfSightSelector::init_(sead::Heap* heap) { return true; }

void AnimalLineOfSightSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = rawPtr(mActor);
    void* sub_a = virtualCall<void*>(actor, 0xe8u, 44u);
    void* sub_b = virtualCall<void*>(actor, 0xe8u, 131u);
    void* sub_c = botw::abi::call<void*>(0x037966a8u, actor);
    if (sub_a == nullptr || sub_b == nullptr || sub_c == nullptr) {
        setFailed();
        return;
    }

    fieldAt<u8>(this, 0x40u) = 1u;
    fieldAt<be<u32>>(this, 0x3cu) = static_cast<u32>(botw::global_at<const be<u32>, 0x100ca204u>());
    const u32 rest_frames_bits =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(mGearUpRestrictionFrames_s), 0u));
    fieldAt<be<u32>>(this, 0x38u) = rest_frames_bits;
    fieldAt<be<u32>>(this, 0x34u) = rest_frames_bits;

    botw::GuestLocal<std::array<be<u32>, 3>> pos_buf{};
    (*pos_buf)[0] = fieldAt<be<u32>>(sub_c, 0x34u);
    (*pos_buf)[1] = fieldAt<be<u32>>(sub_c, 0x38u);
    (*pos_buf)[2] = fieldAt<be<u32>>(sub_c, 0x3cu);

    s32 gear = static_cast<s32>(*rawPtr(mStartGear_s));
    if (gear > static_cast<s32>(*rawPtr(mMinGear_s))) {
        const f32 width_b = static_cast<f32>(botw::global_at<const be<f32>, 0x100ca208u>());
        u32 hit = 0u;
        do {
            const u32 table_addr = static_cast<u32>(fieldAt<be<u32>>(sub_b, 0xf4u));
            const u32 slot = static_cast<u32>(gear > 0 ? gear : 1);
            f32 coeff{};
            if (table_addr == 0u) {
                coeff = static_cast<f32>(botw::global_at<const be<f32>, 0x1054d580u>());
            } else {
                const s32 raw_idx = static_cast<s32>(fieldAt<be<s32>>(sub_b, 0xb8u));
                const s32 max_idx = static_cast<s32>(fieldAt<be<s32>>(sub_b, 0xf8u));
                const u32 idx = static_cast<u32>(raw_idx < max_idx ? raw_idx : 0);
                const u32 entry_addr = table_addr + (idx << 5) + (slot << 3) - 4u;
                coeff = static_cast<f32>(*ptrFromGuest<const be<f32>>(entry_addr));
            }
            const f32 width_a = coeff * static_cast<f32>(fieldAt<be<f32>>(sub_b, 0xecu));
            hit =
                botw::abi::call<u32>(0x02b836ccu, width_a, width_b, nullptr, sub_a, pos_buf.ptr());
        } while (hit == 0u && --gear > static_cast<s32>(*rawPtr(mMinGear_s)));
    }

    static constexpr std::array<u32, 4> kChildAddrs = {
        0x100ca20cu,
        0x100ca214u,
        0x100ca21cu,
        0x100ca224u,
    };
    if (gear >= 1 && gear <= 4) {
        aiChangeChildRaw(this, ptrFromGuest<const char>(kChildAddrs[static_cast<u32>(gear - 1)]),
                         params);
        fieldAt<be<s32>>(this, 0x44u) = gear;
    } else {
        aiChangeChildRaw(this, ptrFromGuest<const char>(0x100ca20cu), params);
        setFailed();
        fieldAt<be<s32>>(this, 0x44u) = 1;
    }
}

void AnimalLineOfSightSelector::calc_() {
    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    void* los_cfg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 131u);
    void* target_info = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor));
    if (nav == nullptr || los_cfg == nullptr || target_info == nullptr) {
        aiSetFailed(this);
        return;
    }

    if (fieldAt<u8>(this, 0x40u) != 0u) {
        botw::abi::call<void>(0x037924b4u, &fieldAt<be<f32>>(this, 0x34u));
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x34u)) >
              std::numeric_limits<f32>::epsilon())) {
            fieldAt<u8>(this, 0x40u) = 0u;
        }
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    fieldAt<be<u32>>(target_pos.ptr(), 0x0u) = fieldAt<be<u32>>(target_info, 0x34u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x4u) = fieldAt<be<u32>>(target_info, 0x38u);
    fieldAt<be<u32>>(target_pos.ptr(), 0x8u) = fieldAt<be<u32>>(target_info, 0x3cu);

    const s32 cur_gear = static_cast<s32>(fieldAt<be<s32>>(this, 0x44u));
    const bool cur_ok = queryLineOfSight(nav, los_cfg, target_pos.ptr(), cur_gear, 10.0f);
    if (!cur_ok) {
        botw::abi::call<void>(0x024d51c0u, this);
    } else if (fieldAt<u8>(this, 0x40u) == 0u &&
               queryLineOfSight(nav, los_cfg, target_pos.ptr(), cur_gear + 1, 10.0f)) {
        botw::abi::call<void>(0x024d5310u, this);
    }

    auto* child = vcallGetCurrentChild();
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    if (!aiIsChildFinished(child))
        aiSetFailed(this);
    else
        aiSetFinished(this);
}

void AnimalLineOfSightSelector::leave_() {}

void AnimalLineOfSightSelector::loadParams_() {
    getStaticParam(&mStartGear_s, "StartGear");
    getStaticParam(&mMinGear_s, "MinGear");
    getStaticParam(&mMaxGear_s, "MaxGear");
    getStaticParam(&mGearUpRestrictionFrames_s, "GearUpRestrictionFrames");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024d5f14, &AnimalLineOfSightSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024d4dc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024d4e1c, &AnimalLineOfSightSelector::init_);
BOTW_EXPORT(0x024d4e24, &AnimalLineOfSightSelector::enter_);
BOTW_EXPORT(0x024d5468, &AnimalLineOfSightSelector::calc_);
BOTW_EXPORT(0x024d5790, &AnimalLineOfSightSelector::leave_);
BOTW_EXPORT(0x024d5794, &AnimalLineOfSightSelector::loadParams_);

} // namespace uking::ai
