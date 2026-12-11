// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWetSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct WetActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(WetActorVtableView, mVtable, 0xe8);

struct WetChemBodyView {
    BOTW_PAD(0x0, 0x8);
    be<u32> mFlags8;
    BOTW_PAD(0xc, 0x14c);
    be<f32> mWetRate;
};
BOTW_CHECK_OFFSET(WetChemBodyView, mFlags8, 0x8);
BOTW_CHECK_OFFSET(WetChemBodyView, mWetRate, 0x158);

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void WetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<WetActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x30cu);
    if (auto* body = botw::abi::call<WetChemBodyView*>(fn, actor); body != nullptr) {
        const f32 threshold = static_cast<f32>(*mWetRateThreashold_s);
        const f32 wetRate = ((static_cast<u32>(body->mFlags8) & 0x01000000u) != 0u)
                                ? 0.0f
                                : static_cast<f32>(body->mWetRate);
        if (!(wetRate < threshold)) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x101720e8u, "Wet"), params);
            return;
        }
    }
#endif
    botw::abi::call<void>(0x037b8284u, this, guestCString(0x101720e0u, "Dry"), params);
}

bool WetSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e294u, 0x1048e298u, 0x101720ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101720bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101720acu>>(type);
}

bool WetSelect::init_(sead::Heap* heap) { return true; }

void WetSelect::leave_() {}

void WetSelect::loadParams_() { getStaticParam(&mWetRateThreashold_s, "WetRateThreashold"); }

bool WetSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WetSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02974df4, &WetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02974be8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02974c3c, &WetSelect::init_);
BOTW_EXPORT(0x02974c44, &WetSelect::enter_);
BOTW_EXPORT(0x02974cf4, &WetSelect::leave_);
BOTW_EXPORT(0x02974cf8, &WetSelect::loadParams_);

BOTW_EXPORT(0x02974eb0, &WetSelect::isFinished);

BOTW_EXPORT(0x02974b7c, (&constructAiZero<WetSelect, kAiCtor, 0x1017210cu>));
BOTW_EXPORT(0x02974eec, &WetSelect::isFailed);

} // namespace uking::ai
