// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDomesticNormal.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DomesticNormal::loadParams_() {
    botw::abi::call<void>(0x027f606cu, this); // uking::ai::PreyNormal::loadParams_
    getStaticParam(&mWaitFramesAfterRunMax_s, "WaitFramesAfterRunMax");
    getStaticParam(&mNumFailPathHomeFadeout_s, "NumFailPathHomeFadeout");
    getStaticParam(&mDistUntilReturnToHomePos_s, "DistUntilReturnToHomePos");
    getStaticParam(&mWaitFramesAfterRunMin_s, "WaitFramesAfterRunMin");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mDistHomePosFadeout_s, "DistHomePosFadeout");
    getAITreeVariable(&mDomesticAnimalRailName_a, "DomesticAnimalRailName");
}

bool DomesticNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027f0ce8u, this, heap);
}

void DomesticNormal::calc_() {
    if (mIsRailChecked == 0u)
        mIsRailChecked = static_cast<u8>(botw::abi::call<u32>(0x02569220u, this));

    auto* child = vcallGetCurrentChild();
    if (!child)
        return;

    if (virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
        if (vcallSelf<u32, 0x164u>(this) != 0u) {
            botw::abi::call<void>(0x02569344u, this);
            botw::abi::call<void>(0x027f517cu, this);
            if (vcallSelf<u32, 0x164u>(this) != 0u)
                return;
        } else {
            botw::GuestLocal<sead::SafeString> key_home(
                sead::SafeString::fromGuestAddr(0x100e1b84u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_home.ptr()) != 0u) {
                if (virtualCall<u32>(child, 0x0cu, 3u) == 0u) {
                    botw::abi::call<void>(0x027f1624u, this);
                    return;
                }
                const s32 fail_count = static_cast<s32>(mFailPathCount) + 1;
                mFailPathCount = static_cast<s8>(fail_count);
                if (static_cast<s32>(mFailPathCount) >=
                    static_cast<s32>(*rawPtr(mNumFailPathHomeFadeout_s))) {
                    botw::abi::call<void>(0x025693ecu, this);
                    return;
                }
                botw::abi::call<void>(0x02569438u, this);
                return;
            }
            botw::GuestLocal<sead::SafeString> key_stagger(
                sead::SafeString::fromGuestAddr(0x100e1b94u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_stagger.ptr()) != 0u) {
                botw::abi::call<void>(0x027f1624u, this);
                return;
            }
            botw::abi::call<void>(0x027f517cu, this);
            if (vcallSelf<u32, 0x164u>(this) != 0u)
                return;
        }
    } else {
        botw::abi::call<void>(0x027f517cu, this);
        if (vcallSelf<u32, 0x164u>(this) != 0u)
            return;
    }

    botw::GuestLocal<sead::SafeString> key_stagger(sead::SafeString::fromGuestAddr(0x100e1b94u));
    botw::GuestLocal<be<u32>> stagger_speed_bits(botw::global_at<be<u32>, 0x100e1b28u>());
    bool do_stagger = false;
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_stagger.ptr()) == 0u) {
        void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
        botw::GuestLocal<sead::SafeString> expected_as(
            sead::SafeString::fromGuestAddr(0x100e1b8cu));
        if (cur_as->isEqual(*expected_as) &&
            botw::abi::call<u32>(0x025695b8u, this, stagger_speed_bits.ptr()) != 0u) {
            do_stagger = true;
        }
    }
    if (do_stagger) {
        void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        f32 speed{};
        const u32 bits = static_cast<u32>(*stagger_speed_bits);
        std::memcpy(&speed, &bits, sizeof(speed));
        botw::abi::call<void>(0x03713060u, as_ctrl, 11u, 0u, speed);
        botw::abi::call<void>(0x02569aacu, this);
    }

    if (static_cast<f32>(mWaitTimer) > static_cast<f32>(botw::global_at<be<f32>, 0x100e1b80u>())) {
        botw::abi::call<void>(0x037924b4u, &mWaitTimer);
        return;
    }

    const void* actor = rawPtr(mActor);
    const f32 pos_z = static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u));
    const f32 pos_x = static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u));
    botw::GuestLocal<sead::SafeString> key_home(sead::SafeString::fromGuestAddr(0x100e1b84u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_home.ptr()) == 1u)
        return;

    const f32 dz = pos_z - static_cast<f32>(mHomePos.z);
    const f32 dx = pos_x - static_cast<f32>(mHomePos.x);
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    const f32 fadeout = static_cast<f32>(*rawPtr(mDistHomePosFadeout_s));
    if (!(dist_sq < fadeout * fadeout)) {
        botw::abi::call<void>(0x025693ecu, this);
        return;
    }

    const f32 ret_dist = static_cast<f32>(*rawPtr(mDistUntilReturnToHomePos_s));
    if (!(dist_sq < ret_dist * ret_dist)) {
        botw::abi::call<void>(0x02569438u, this);
    }
}

void DomesticNormal::leave_() { botw::abi::call<void>(0x027f5fa0u, this); }

bool DomesticNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba74u, 0x1048ba70u, 0x100e1b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x100e1af8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e1ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e1ad8u>>(type);
}

BOTW_EXPORT(0x02569f00, &DomesticNormal::loadParams_);

BOTW_EXPORT(0x025691c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027f0bf0u>);
BOTW_EXPORT(0x02569218, &DomesticNormal::init_);
BOTW_EXPORT(0x02569af8, &DomesticNormal::calc_);
BOTW_EXPORT(0x02569efc, &DomesticNormal::leave_);
BOTW_EXPORT(0x0256a320, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256a370, &DomesticNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
