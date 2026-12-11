// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLifeChangeDemoCaller.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LifeChangeDemoCaller::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c99cu, 0x1048c9a0u, 0x1011eed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011eec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011eeb0u>>(type);
}

bool LifeChangeDemoCaller::init_(sead::Heap* heap) {
    (void)heap;
    struct DemoCallArg {
        u8 pad0[5]{};
        u8 mIgnorePlayerLand{};
        u8 pad6[0x112]{};
    };
    BOTW_CHECK_OFFSET(DemoCallArg, mIgnorePlayerLand, 0x5);

    mCalled = 0u;
    virtualCall<void>(&mDemoName_s, 0x4u, 2u);
    const char* demo_name = mDemoName_s.cstr();
    virtualCall<void>(&mDemoEntryPoint_s, 0x4u, 2u);
    botw::GuestLocal<DemoCallArg> arg;
    botw::abi::call<void>(0x031cf5fcu, arg.ptr(), demo_name, mDemoEntryPoint_s.cstr(),
                          rodataStr<0x1011f0ccu>(""));
    arg->mIgnorePlayerLand = *reinterpret_cast<const u8*>(rawPtr(mIsIgnorePlayerLand_s));
    botw::abi::call<void>(0x02b272a0u, mDemoCaller, rawPtr(mActor), arg.ptr());
    botw::abi::call<void>(0x031cf8d0u, arg.ptr(), 2u);
    return true;
}

void LifeChangeDemoCaller::calc_() {
    struct DamageMgrView {
        BOTW_PAD(0x00, 0x18);
        be<u8> mFlag18{};
    };
    BOTW_CHECK_OFFSET(DamageMgrView, mFlag18, 0x18);

    const auto* life_ptr = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
    const s32 cur_life = life_ptr ? static_cast<s32>(*life_ptr) : 1;
    if (mCalled != 0u)
        return;
    if (static_cast<u32>(cur_life) == static_cast<u32>(static_cast<s32>(mPrevLife)))
        return;

    const s32 max_life = virtualCall<s32>(rawPtr(mActor), 0xe8u, 29u);
    const f32 threshold = static_cast<f32>(max_life) * static_cast<f32>(*mLifeRatio_s);
    if (static_cast<f32>(cur_life) < threshold) {
        if (botw::abi::call<bool>(0x02b27328u, mDemoCaller, 0u)) {
            mCalled = 1u;
            botw::abi::call<void>(0x02b27174u, mDemoCaller);
        }
        if (auto* dmg = virtualCall<DamageMgrView*>(rawPtr(mActor), 0xe8u, 126u)) {
            dmg->mFlag18 = 1u;
        }
    }
}

void LifeChangeDemoCaller::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mOnlyOnce_s, "OnlyOnce");
    getStaticParam(&mIsIgnorePlayerLand_s, "IsIgnorePlayerLand");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

bool LifeChangeDemoCaller::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LifeChangeDemoCaller::isFailed() const { return forwardChildBool<0x24u>(this); }

bool LifeChangeDemoCaller::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0272d184, &LifeChangeDemoCaller::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272c618, &LifeChangeDemoCaller::init_);
BOTW_EXPORT(0x0272c744, &LifeChangeDemoCaller::calc_);
BOTW_EXPORT(0x0272c8dc, &LifeChangeDemoCaller::loadParams_);

BOTW_EXPORT(0x0272d240, &LifeChangeDemoCaller::isFinished);
BOTW_EXPORT(0x0272d27c, &LifeChangeDemoCaller::isFailed);
BOTW_EXPORT(0x0272d2b8, &LifeChangeDemoCaller::isChangeable);

} // namespace uking::ai
