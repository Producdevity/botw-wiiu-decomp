// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiRemainsWaterChaseBulletRoot.h"

namespace uking::ai {

namespace {

struct BulletParamSlotView {
    BOTW_PAD(0x0, 0x2c);
    be<u32> mVal2c;
    BOTW_PAD(0x30, 0x1c);
    be<u32> mVal4c;
    BOTW_PAD(0x50, 0x1c);
    be<u32> mVal6c;
};
BOTW_CHECK_OFFSET(BulletParamSlotView, mVal2c, 0x2c);
BOTW_CHECK_OFFSET(BulletParamSlotView, mVal4c, 0x4c);
BOTW_CHECK_OFFSET(BulletParamSlotView, mVal6c, 0x6c);

struct BulletParamArrayView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<BulletParamSlotView>> mEntries;
};
BOTW_CHECK_OFFSET(BulletParamArrayView, mCount, 0x240);
BOTW_CHECK_OFFSET(BulletParamArrayView, mEntries, 0x244);

struct BulletParamHolderView {
    BOTW_PAD(0x0, 0x78);
    gptr<BulletParamArrayView> mParams;
};
BOTW_CHECK_OFFSET(BulletParamHolderView, mParams, 0x78);

struct BulletActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<BulletParamHolderView> mParamHolder;
    gptr<void> mSub3a0;
};
BOTW_CHECK_OFFSET(BulletActorView, mParamHolder, 0x39c);
BOTW_CHECK_OFFSET(BulletActorView, mSub3a0, 0x3a0);

} // namespace

bool RemainsWaterChaseBulletRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d77cu, 0x1048d778u, 0x101495ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101495dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101495ccu>>(type);
}

bool RemainsWaterChaseBulletRoot::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x037ad824u, static_cast<void*>(mActor), 64u);
    mFlag24 = 0u;
    return true;
}

void RemainsWaterChaseBulletRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x028686e4u, this, 0u);
    void* actor = rawPtr(mActor);
    mFlag22 = 0u;
    mFlag23 = 0u;
    mFlag21 = 0u;
    botw::abi::call<void>(0x02c1b560u, actor, 1u);
    botw::abi::call<void>(0x037afdc0u, actor, 128u);

    auto* cur_actor = reinterpret_cast<BulletActorView*>(rawPtr(mActor));
    void* group_name = botw::abi::call<void*>(0x02c1960cu);
    if (void* rb_mgr =
            botw::abi::call<void*>(0x034bcbbcu, rawPtr(cur_actor->mSub3a0), group_name)) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10149684u>("BulletAtk"));
        if (void* rb = botw::abi::call<void*>(0x034a9a10u, rb_mgr, key.ptr())) {
            botw::GuestLocal<be<u32>> layer(34u);
            botw::abi::call<void>(0x034878b0u, rb, layer.ptr());
        }
    }

    if (void* atk = botw::abi::call<void*>(0x02c199c0u, actor)) {
        auto* holder = rawPtr(reinterpret_cast<BulletActorView*>(actor)->mParamHolder);
        auto* arr = rawPtr(holder->mParams);
        gptr<BulletParamSlotView>* e0 = rawPtr(arr->mEntries);
        if (static_cast<u32>(arr->mCount) > 8u)
            e0 += 8;
        const u32 p0 = static_cast<u32>(rawPtr(*e0)->mVal2c);

        gptr<BulletParamSlotView>* e1 = rawPtr(arr->mEntries);
        if (static_cast<u32>(arr->mCount) > 8u)
            e1 += 8;
        const u32 p1 = static_cast<u32>(rawPtr(*e1)->mVal4c);

        auto* arr2 = rawPtr(holder->mParams);
        gptr<BulletParamSlotView>* e2 = rawPtr(arr2->mEntries);
        if (static_cast<u32>(arr2->mCount) > 8u)
            e2 += 8;
        const u32 p2 = static_cast<u32>(rawPtr(*e2)->mVal6c);

        botw::abi::call<void>(0x02c14f90u, atk, 8192u, 8u, p0, p1, 0u, p2, -1, 0.0f, 0u,
                              static_cast<s32>(*rawPtr(mAtkMinDamage_s)), -1);
    }

    if (static_cast<u8>(mFlag24) != 0u)
        botw::abi::call<void>(0x02868748u, this);
    else
        botw::abi::call<void>(0x02868914u, this);
}

void RemainsWaterChaseBulletRoot::calc_() {
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> key_9700(botw::global_ptr_at<const char, 0x10149700u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9700.ptr()) != 0u) {
            botw::abi::call<void>(0x02868914u, this);
            return;
        }

        bool any_9708_9710 = true;
        botw::GuestLocal<sead::SafeString> key_9708_a(
            botw::global_ptr_at<const char, 0x10149708u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9708_a.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> key_9710_a(
                botw::global_ptr_at<const char, 0x10149710u>());
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9710_a.ptr()) == 0u)
                any_9708_9710 = false;
        }
        if (any_9708_9710) {
            botw::abi::call<void>(0x02868b9cu, this);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_9718(botw::global_ptr_at<const char, 0x10149718u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9718.ptr()) != 0u) {
            botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_9720_a(
            botw::global_ptr_at<const char, 0x10149720u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9720_a.ptr()) != 0u) {
            botw::abi::call<void>(0x02868ca8u, this);
            return;
        }
    }

    bool any_active = true;
    botw::GuestLocal<sead::SafeString> key_9708_b(botw::global_ptr_at<const char, 0x10149708u>());
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9708_b.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> key_9710_b(
            botw::global_ptr_at<const char, 0x10149710u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9710_b.ptr()) == 0u) {
            botw::GuestLocal<sead::SafeString> key_9720_b(
                botw::global_ptr_at<const char, 0x10149720u>());
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9720_b.ptr()) == 0u)
                any_active = false;
        }
    }

    if (any_active) {
        if (botw::abi::call<u32>(0x02868cf8u, this) != 0u) {
            botw::abi::call<void>(0x02868b9cu, this);
            return;
        }
        botw::abi::call<void>(0x02868e78u, this);
        botw::abi::call<void>(0x02869148u, this);
        if (static_cast<u8>(mFlag21) != 0u)
            botw::abi::call<void>(0x02868ca8u, this);
        if (static_cast<u8>(mFlag23) != 0u) {
            botw::GuestLocal<sead::SafeString> key_9720_c(
                botw::global_ptr_at<const char, 0x10149720u>());
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9720_c.ptr()) == 0u)
                botw::abi::call<void>(0x0286955cu, this);
        }
    }

    botw::GuestLocal<sead::SafeString> key_9708_c(botw::global_ptr_at<const char, 0x10149708u>());
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9708_c.ptr()) != 0u &&
        botw::abi::call<u32>(0x02869570u, this) != 0u) {
        botw::abi::call<void>(0x02868b9cu, this);
        return;
    }

    if (static_cast<u8>(mFlag22) != 0u) {
        botw::GuestLocal<sead::SafeString> key_9710_c(
            botw::global_ptr_at<const char, 0x10149710u>());
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_9710_c.ptr()) != 0u)
            botw::abi::call<void>(0x0286987cu, this);
    }
}

void RemainsWaterChaseBulletRoot::leave_() { botw::abi::tail_call<void>(0x02868b0cu, this); }

void RemainsWaterChaseBulletRoot::loadParams_() {
    getStaticParam(&mAtkMinDamage_s, "AtkMinDamage");
    getStaticParam(&mCheckPower_s, "CheckPower");
    getStaticParam(&mHighDamageAddSpd_s, "HighDamageAddSpd");
    getStaticParam(&mLowDamageAddSpd_s, "LowDamageAddSpd");
    getStaticParam(&mShootAddSpd_s, "ShootAddSpd");
    getStaticParam(&mResetASName_s, "ResetASName");
}

bool RemainsWaterChaseBulletRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x080000b6u) {
        botw::abi::call<void>(0x037ad824u, rawPtr(mActor), 0x80u);
        return true;
    }
    if (msgType(message) == 0x080000b7u) {
        botw::abi::call<void>(0x037afdc0u, rawPtr(mActor), 0x80u);
        return true;
    }
    if (msgType(message) == 0x08000004u) {
        mFlag21 = 1u;
        return true;
    }
    if (msgType(message) == 0x0800006bu) {
        mFlag22 = 1u;
        return true;
    }
    if (msgType(message) == 0x03000003u) {
        botw::abi::call<void>(0x028686e4u, this, 1u);
    } else if (msgType(message) == 0x03000004u) {
        botw::abi::call<void>(0x028686e4u, this, 0u);
    }
    return false;
}

BOTW_EXPORT(0x0286a5c8, &RemainsWaterChaseBulletRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02868650, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028686a4, &RemainsWaterChaseBulletRoot::init_);
BOTW_EXPORT(0x02868964, &RemainsWaterChaseBulletRoot::enter_);
BOTW_EXPORT(0x02869be0, &RemainsWaterChaseBulletRoot::calc_);
BOTW_EXPORT(0x02869f08, &RemainsWaterChaseBulletRoot::leave_);
BOTW_EXPORT(0x02869f0c, &RemainsWaterChaseBulletRoot::loadParams_);
BOTW_EXPORT(0x0286a000, &RemainsWaterChaseBulletRoot::handleMessage_);
} // namespace uking::ai
