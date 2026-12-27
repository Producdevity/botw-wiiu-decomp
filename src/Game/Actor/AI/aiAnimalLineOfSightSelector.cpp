// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalLineOfSightSelector.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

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
BOTW_EXPORT(0x024d5790, &AnimalLineOfSightSelector::leave_);
BOTW_EXPORT(0x024d5794, &AnimalLineOfSightSelector::loadParams_);

} // namespace uking::ai
