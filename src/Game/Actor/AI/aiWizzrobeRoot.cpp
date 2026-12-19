// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initWeatherString(void* base, u32 offset) {
    u8* s = static_cast<u8*>(base) + offset;
    fieldAt<gptr<void>>(s, 0x0u) = s + 0xcu;
    fieldAt<be<u32>>(s, 0x4u) = 0x10263950u;
    fieldAt<be<s32>>(s, 0x8u) = 0x40;
    botw::abi::call<void>(0x030b0fbcu, s);
    fieldAt<be<u32>>(s, 0x4u) = 0x1017477cu;

    const auto* src = botw::guest_to_host<const sead::SafeString>(0x10549fecu);
    u8* dst_buf = rawPtr(fieldAt<gptr<u8>>(s, 0x0u));
    virtualCall<void>(src, 0x4u, 2u);
    const auto* src_buf = reinterpret_cast<const u8*>(rawPtr(src->mStringTop));
    if (dst_buf != src_buf) {
        virtualCall<void>(src, 0x4u, 2u);
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        s32 len = 0;
        if (src_buf[0] != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                if (src_buf[len] == nul)
                    break;
            }
        }
        const s32 buf_sz = static_cast<s32>(fieldAt<be<s32>>(s, 0x8u));
        if (len >= buf_sz)
            len = buf_sz - 1;
        botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, static_cast<u32>(len), 0u);
        dst_buf[len] = nul;
    }

    fieldAt<be<u32>>(s, 0x4u) = 0x101747acu;
}
#endif

} // namespace

WizzrobeRoot* WizzrobeRoot::construct(WizzrobeRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WizzrobeRoot*>(kOperatorNew, 0x1fcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101748b0u);

    fieldAt<be<u32>>(self, 0x130u) = 0u;
    fieldAt<be<u32>>(self, 0x134u) = 0x10263a00u;
    fieldAt<be<u32>>(self, 0x138u) = 0x10263910u;
    fieldAt<be<u32>>(self, 0x13cu) = 0x10263a00u;
    fieldAt<be<u32>>(self, 0x140u) = 0x10263910u;
    fieldAt<be<u32>>(self, 0x144u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x148u) = 0x10174804u;
    fieldAt<be<u32>>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0u;
    fieldAt<u8>(self, 0x154u) = 0u;
    fieldAt<be<u32>>(self, 0x158u) = 0u;
    fieldAt<be<u32>>(self, 0x15cu) = 0u;
    initWeatherString(self, 0x160u);
    initWeatherString(self, 0x1acu);
    fieldAt<be<u32>>(self, 0x1f8u) = actor_raw;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void WizzrobeRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mMagicTargetIdx_s, "MagicTargetIdx");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mStopASName_s, "StopASName");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

bool WizzrobeRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e31cu, 0x1048e318u, 0x10174834u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x101747f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101747e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017476cu>>(type);
}

BOTW_EXPORT(0x02988114, &WizzrobeRoot::construct);
BOTW_EXPORT(0x02988614, &WizzrobeRoot::loadParams_);

BOTW_EXPORT(0x02988a58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02988c80, &WizzrobeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
