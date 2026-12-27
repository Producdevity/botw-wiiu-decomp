// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPreNormalWarp.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct LastBossWarpActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0xb24);
    be<u32> mEffectHandleHi{};
    be<u32> mEffectHandleLo{};
};
BOTW_CHECK_OFFSET(LastBossWarpActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(LastBossWarpActorView, mEffectHandleHi, 0xe8c);
BOTW_CHECK_OFFSET(LastBossWarpActorView, mEffectHandleLo, 0xe90);

} // namespace

void LastBossPreNormalWarp::loadParams_() {
    getStaticParam(&mPreWarpWaitTime_s, "PreWarpWaitTime");
    getStaticParam(&mPosReduce_s, "PosReduce");
    getStaticParam(&mIsDeleteEffect_s, "IsDeleteEffect");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
}

bool LastBossPreNormalWarp::init_(sead::Heap* heap) { return true; }

void LastBossPreNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 wait_time = static_cast<f32>(*detail::ptrOf(mPreWarpWaitTime_s));
    const f32 f31 = detail::readGlobal<f32>(0x100780c8u);
    mWaitTimer = wait_time;
    mField30 = f31;
    mWaitTimerInit = wait_time;

    auto* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (model == nullptr) {
        detail::setFailed(this);
        return;
    }

    const s32 mode = botw::abi::call<s32>(0x0344a464u, model);
    if (mode != 3) {
        botw::GuestLocal<be<s32>> new_mode(3);
        botw::abi::call<void>(0x0344a898u, model, new_mode.ptr());
    }

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr<const char>(0x100780ccu), 1, 0, 0,
                          f31);

    auto* actor = reinterpret_cast<LastBossWarpActorView*>(detail::ptrOf(mActor));
    const f32 f0 = detail::readGlobal<f32>(0x100780c4u);
    mFlag44 = 0;
    mField40 = f0;
    mFlag46 = 0;
    mField38 = f0;
    mFlag45 = static_cast<u8>((static_cast<u32>(actor->mFlags364) >> 5) & 1u);
    mField34 = f0;
    mField3c = f31;

    auto* rtti_guard = detail::globalPtr<be<u32>>(0x10488f34u);
    auto* rtti_slot = detail::globalPtr<be<u32>>(0x10488f38u);
    if (static_cast<u32>(*rtti_guard) == 0u) {
        *rtti_guard = 1u;
        *rtti_slot = 0x10078098u;
    }
    if (actor != nullptr && detail::vcallAt<u32>(actor, 0xe8, 0x0c, rtti_slot) != 0u) {
        const u64 handle =
            botw::abi::call<u64>(0x031abb78u, actor, detail::globalPtr<const char>(0x100780d4u));
        actor->mEffectHandleHi = static_cast<u32>(handle >> 32);
        actor->mEffectHandleLo = static_cast<u32>(handle & 0xffffffffu);
    }
}

void LastBossPreNormalWarp::calc_() {
    botw::abi::call<void>(0x037924b4u, &mWaitTimer);

    const f32 init_timer_val = detail::readGlobal<f32>(0x100780c8u);
    const f32 wait_thresh = detail::readGlobal<f32>(0x100780e0u);

    if (static_cast<u8>(mFlag44) == 0u && !(static_cast<f32>(mWaitTimer) > wait_thresh)) {
        mFlag44 = 1u;
        if (static_cast<u8>(mFlag45) != 0u)
            return;

        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        if (static_cast<u8>(*detail::ptrOf(mASName_s.mStringTop)) == nul)
            return;

        mASName_s.callAssureTermination();
        botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0u, 0u, 0u, init_timer_val);
        mField3c = init_timer_val;

        void* actor = detail::ptrOf(mActor);
        const f32 zero_val = detail::readGlobal<f32>(0x100780c4u);
        mFlag46 = 1u;
        mField38 = zero_val;
        mField34 = zero_val;
        mField40 = zero_val;

        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
        if (botw::abi::call<u32>(0x02953354u, actor, 8u, empty_str.ptr(), 0u, 0u) != 0u) {
            detail::vcallAt<void>(this, 0x0c, 0x104);
            detail::vcallAt<void>(this, 0x0c, 0x10c);
            void* cur_actor = detail::ptrOf(mActor);
            detail::writeField<u32>(cur_actor, 0x364,
                                    detail::readField<u32>(cur_actor, 0x364) | 0x10000u);
            mField38 = 0.0f;
            mField40 = 0.0f;
            mField34 = 0.0f;
            mField3c = init_timer_val;
        }
        return;
    }

    const f32 min_alpha = detail::readGlobal<f32>(0x100780c0u);
    if (static_cast<u8>(mFlag46) != 0u) {
        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
        if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 8u, empty_str.ptr(), 0u, 0u) !=
            0u) {
            detail::vcallAt<void>(this, 0x0c, 0x104);
            detail::vcallAt<void>(this, 0x0c, 0x10c);
            void* cur_actor = detail::ptrOf(mActor);
            detail::writeField<u32>(cur_actor, 0x364,
                                    detail::readField<u32>(cur_actor, 0x364) | 0x10000u);
            mField3c = init_timer_val;
            mField38 = 0.0f;
            mField34 = 0.0f;
            mField40 = 0.0f;
        }

        if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 8u, 0u, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x037924b4u, &mField34);
            const f32 ratio = static_cast<f32>(mField34) / static_cast<f32>(mField40);
            const f32 one_val = detail::readGlobal<f32>(0x100780e4u);
            const f32 alpha = one_val - ratio;
            void* actor = detail::ptrOf(mActor);
            u8 sync_flag = 0u;
            std::memcpy(&sync_flag, detail::ptrOf(mIsPartsWarpEffectSync_d), sizeof(sync_flag));
            f32 clamped = alpha;
            if (alpha < min_alpha) {
                clamped = min_alpha;
            } else {
                const f32 max_alpha = detail::readGlobal<f32>(0x10463094u);
                if (alpha > max_alpha) {
                    clamped = max_alpha;
                }
            }
            detail::vcallAt<void>(this, 0x0c, 0x114, actor, sync_flag, clamped);
        }
    }

    if (static_cast<u8>(mFlag44) != 0u &&
        (static_cast<u8>(mFlag46) == 0u || botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)) {
        setFinished();
        if (static_cast<u8>(mFlag45) == 0u) {
            u8 sync_flag = 0u;
            std::memcpy(&sync_flag, detail::ptrOf(mIsPartsWarpEffectSync_d), sizeof(sync_flag));
            botw::abi::call<void>(0x02476efcu, detail::ptrOf(mActor), 1u, sync_flag);

            u8 delete_fx = 0u;
            std::memcpy(&delete_fx, detail::ptrOf(mIsDeleteEffect_s), sizeof(delete_fx));
            if (delete_fx != 0u) {
                auto* rtti_guard = detail::globalPtr<be<u32>>(0x10488f34u);
                auto* rtti_slot = detail::globalPtr<be<u32>>(0x10488f38u);
                void* actor = detail::ptrOf(mActor);
                if (static_cast<u32>(*rtti_guard) == 0u) {
                    *rtti_guard = 1u;
                    *rtti_slot = 0x10078098u;
                }
                if (actor != nullptr && detail::vcallAt<u32>(actor, 0xe8, 0x0c, rtti_slot) != 0u &&
                    actor != nullptr) {
                    void* emitter = detail::readPtr(actor, 0xe8c);
                    if (emitter != nullptr && detail::readField<u32>(emitter, 0x0c) ==
                                                  detail::readField<u32>(actor, 0xe90)) {
                        void* mgr = detail::readPtr(emitter, 0x10);
                        void* tag = detail::globalPtr(0x100780a8u);
                        const u32 slot_a =
                            detail::readField<u32>(detail::readPtr(emitter, 0x14), 0);
                        botw::abi::call<void>(0x03b9f470u, mgr, tag, slot_a);
                        void* emitter_b = detail::readPtr(actor, 0xe8c);
                        const u32 slot_b =
                            detail::readField<u32>(detail::readPtr(emitter_b, 0x14), 0);
                        botw::abi::call<void>(0x03ba12a8u, mgr, emitter_b, tag, slot_b);
                        botw::abi::call<void>(0x03b95ad8u, detail::readPtr(actor, 0xe8c), -1);
                    }
                }
                botw::abi::call<void>(0x031abb78u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x100780e8u));
            }

            detail::vcallAt<void>(this, 0x0c, 0x104);
            detail::vcallAt<void>(this, 0x0c, 0x10c);
            void* cur_actor = detail::ptrOf(mActor);
            detail::writeField<u32>(cur_actor, 0x364,
                                    detail::readField<u32>(cur_actor, 0x364) | 0x10000u);
        }
    }

    if (void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x02b73a54u, model, static_cast<f32>(*detail::ptrOf(mPosReduce_s)));
        botw::GuestLocal<std::array<be<u32>, 3>> scale_vec;
        const u32 min_alpha_bits = detail::readGlobal<u32>(0x100780c0u);
        (*scale_vec)[0] = min_alpha_bits;
        (*scale_vec)[1] = min_alpha_bits;
        (*scale_vec)[2] = min_alpha_bits;
        botw::abi::call<void>(0x0344afc8u, model, scale_vec.ptr());
    }
}

void LastBossPreNormalWarp::leave_() {}

bool LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898fcu, 0x10489900u, 0x10078048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078028u>>(type);
}

BOTW_EXPORT(0x022da958, &LastBossPreNormalWarp::loadParams_);

BOTW_EXPORT(0x022da2c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022da314, &LastBossPreNormalWarp::init_);
BOTW_EXPORT(0x022da31c, &LastBossPreNormalWarp::enter_);
BOTW_EXPORT(0x022da4c0, &LastBossPreNormalWarp::calc_);
BOTW_EXPORT(0x022da954, &LastBossPreNormalWarp::leave_);
BOTW_EXPORT(0x022db270, &LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
