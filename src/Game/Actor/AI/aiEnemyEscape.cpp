#include "Game/Actor/AI/aiEnemyEscape.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void loadStaticParamAddr(EnemyEscape* self, u32 fn_addr, u32 offset, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<bool>(fn_addr, self, &fieldAt<gptr<void>>(self, offset), key.ptr());
}

void initEscapeTimer(EnemyEscape* self, u32 limit_off, u32 range_off, u32 timer_off, f32 scale,
                     f32 one, u32 reset_bits) {
    const s32 limit = static_cast<s32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, limit_off)));
    const s32 range = static_cast<s32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, range_off)));
    const f32 limit_f = static_cast<f32>(limit);
    const f32 range_f = static_cast<f32>(range);
    const f32 base = -std::fmaf(range_f, scale, -limit_f);
    const u32 rng = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const f32 rand_01 = std::bit_cast<f32>((rng >> 9) | 0x3f800000u) - one;
    const f32 total = base + static_cast<f32>(toS32(rand_01 * range_f));
    fieldAt<be<f32>>(self, timer_off) = total;
    fieldAt<be<f32>>(self, timer_off + 4u) = total;
    fieldAt<be<u32>>(self, timer_off + 8u) = reset_bits;
}

} // namespace

bool EnemyEscape::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyEscape::loadParams_() {
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x39cu)) == nullptr)
        return;

    botw::GuestLocal<sead::SafeString> vec_key(sead::SafeString::fromGuestAddr(0x100ea030u));
    auto* default_vec = botw::abi::call<sead::Vector3f*>(kGetDefaultVec3);
    botw::GuestLocal<ksys::act::ai::GhsPmf> getter{};
    getter->delta = 0;
    getter->index = -1;
    getter->fn_or_vptr_off = 0x025a47a8u;
    botw::GuestLocal<gptr<sead::Vector3f>> default_ptr(default_vec);

    const ksys::act::ai::ActionBase* action = this;
    bool found = false;
    while (action != nullptr) {
        if (action->mFlags.isOn(Flag_80)) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                auto* child = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*getter);
                if (botw::abi::call<bool>(0x025a49b8u, child,
                                          &fieldAt<gptr<sead::Vector3f>>(this, 0x20u),
                                          vec_key.ptr(), pmf_copy.ptr(), default_ptr.ptr())) {
                    found = true;
                    break;
                }
            }
            break;
        }
        if (botw::abi::call<bool>(0x025a47a8u, &action->mParams,
                                  &fieldAt<gptr<sead::Vector3f>>(this, 0x20u), vec_key.ptr())) {
            found = true;
            break;
        }
        if (action->mFlags.isOff(Flag_DynamicParamChild))
            break;
        action = action->vcallGetCurrentChild();
    }
    if (!found) {
        logMissingParam(*vec_key);
        fieldAt<gptr<sead::Vector3f>>(this, 0x20u) = *default_ptr;
    }

    loadStaticParamAddr(this, kGetStaticParamInt, 0x24u, 0x100ea03cu);
    loadStaticParamAddr(this, kGetStaticParamInt, 0x28u, 0x100ea048u);
    loadStaticParamAddr(this, kGetStaticParamInt, 0x2cu, 0x100ea054u);
    loadStaticParamAddr(this, kGetStaticParamInt, 0x30u, 0x100ea060u);
    loadStaticParamAddr(this, kGetStaticParamFloat, 0x34u, 0x100ea06cu);

    const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x100ea028u>());
    const f32 one = static_cast<f32>(botw::global_at<be<f32>, 0x100ea02cu>());
    const u32 reset_bits = static_cast<u32>(botw::global_at<be<u32>, 0x100ea01cu>());

    initEscapeTimer(this, 0x24u, 0x28u, 0x38u, scale, one, reset_bits);
    initEscapeTimer(this, 0x2cu, 0x30u, 0x48u, scale, one, reset_bits);
}

bool EnemyEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc98u, 0x1048bc9cu, 0x100ea008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9fe8u>>(type);
}

BOTW_EXPORT(0x025a3b28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a3b7c, &EnemyEscape::isChangeable);
BOTW_EXPORT(0x025a3bb8, &EnemyEscape::loadParams_);
BOTW_EXPORT(0x025a4c94, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a4cd0, &aiPostLeave);
BOTW_EXPORT(0x025a4cdc, &EnemyEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
