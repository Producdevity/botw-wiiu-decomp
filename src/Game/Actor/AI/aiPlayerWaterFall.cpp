#include "Game/Actor/AI/aiPlayerWaterFall.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

PlayerWaterFall* PlayerWaterFall::construct(PlayerWaterFall* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PlayerWaterFall*>(kOperatorNew, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101e2528u);

    u8* s = reinterpret_cast<u8*>(self) + 0x20u;
    fieldAt<gptr<void>>(s, 0x0u) = s + 0xcu;
    fieldAt<be<u32>>(s, 0x4u) = 0x10263950u;
    fieldAt<be<s32>>(s, 0x8u) = 0x20;
    botw::abi::call<void>(0x030b0fbcu, s);
    fieldAt<be<u32>>(s, 0x4u) = 0x101e23c8u;

    botw::GuestLocal<LocalStorage<8>> src{};
    fieldAt<be<u32>>(src.ptr(), 0x0u) = 0x101e2454u;
    fieldAt<be<u32>>(src.ptr(), 0x4u) = 0x10263910u;

    u8* dst_buf = rawPtr(fieldAt<gptr<u8>>(s, 0x0u));
    virtualCall<void>(src.ptr(), 0x4u, 2u);
    const auto* src_buf = rawPtr(fieldAt<gptr<const u8>>(src.ptr(), 0x0u));
    if (dst_buf != src_buf) {
        virtualCall<void>(src.ptr(), 0x4u, 2u);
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
    fieldAt<be<u32>>(s, 0x4u) = 0x101e23f8u;

    const u32 val_2450 = static_cast<u32>(botw::global_at<be<u32>, 0x101e2450u>());
    for (u32 off = 0x4cu; off <= 0x60u; off += 4u)
        fieldAt<be<u32>>(self, off) = val_2450;
    fieldAt<be<u32>>(self, 0x64u) = 0u;
    fieldAt<be<u32>>(self, 0x68u) = val_2450;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PlayerWaterFall::leave_() {
    if (void* nav = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        const u32 flags = fieldAt<be<u32>>(nav, 0xE8);
        fieldAt<be<f32>>(nav, 0x120) = fieldAt<be<f32>>(this, 0x68);
        fieldAt<be<u32>>(nav, 0xE8) = flags | 8u;
    }
}

bool PlayerWaterFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490238u, 0x10491280u, 0x101e2440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101e2430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101e23b8u>>(type);
}

BOTW_EXPORT(0x02d2f8f0, &PlayerWaterFall::construct);
BOTW_EXPORT(0x02d3035c, &PlayerWaterFall::leave_);
BOTW_EXPORT(0x02d308e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d3091c, &aiPostLeave);
BOTW_EXPORT(0x02d30928, &PlayerWaterFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d309e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
