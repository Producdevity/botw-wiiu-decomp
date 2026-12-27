#include "Game/Actor/AI/aiCapturedActorRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

f32 biasS32ToF32(u32 raw_val, f64 bias) {
    const u64 bits = 0x4330000000000000ull | static_cast<u64>(raw_val ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

} // namespace

CapturedActorRoot* CapturedActorRoot::construct(CapturedActorRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CapturedActorRoot*>(detail::allocObject(0xa0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100d8370u);

    void* sub20 = detail::addOffset(self, 0x20);
    botw::abi::call<void>(0x04211384u, sub20, 0x18u);
    detail::writeField<u32>(sub20, 0x00, 0u);
    detail::writeField<u32>(sub20, 0x04, 0u);
    detail::writePtr(sub20, 0x08, sub20);
    detail::writeField<u32>(sub20, 0x0c, 0u);
    detail::writeGuestPtr(sub20, 0x10, 0x100d8124u);

    for (s32 off = 0x38; off <= 0x5c; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x100d81bcu);
    fillVec3(self, 0x6c, f_val);
    fillVec3(self, 0x78, f_val);
    detail::writeField<u32>(self, 0x84, f_val);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u32>(self, 0x8c, 0u);
    fillVec3(self, 0x90, f_val);

    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u8>(self, 0x9d, 0u);
    detail::writeField<u8>(self, 0x9e, 0u);
    return self;
}

bool CapturedActorRoot::init_(sead::Heap* heap) {
    virtualCall<void>(this, 0x0Cu, 8, heap);
    return true;
}

void CapturedActorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (void* sub38c = detail::readPtr(actor, 0x38c)) {
        botw::abi::call<void>(0x0317f638u, sub38c);
    }
    if (void* motion_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344f68cu, motion_ctrl, 0u);
    }

    botw::GuestLocal<sead::SafeString> ss1(sead::SafeString::fromGuestAddr(0x100d81f8u));
    botw::abi::call<void>(0x0339bd18u, actor, ss1.ptr());
    botw::GuestLocal<sead::SafeString> ss2(sead::SafeString::fromGuestAddr(0x100d8204u));
    botw::abi::call<void>(0x0339bd38u, actor, ss2.ptr());

    void* param_ptr = detail::readPtr(this, 0x38);
    const f64 bias = detail::readGlobal<f64>(0x100d81c8u);
    const f32 val_a = biasS32ToF32(detail::readField<u32>(param_ptr, 0x0), bias);
    const u32 zero_bits = detail::readGlobal<u32>(0x100d81d0u);
    detail::writeField<f32>(this, 0x6c, val_a);
    detail::writeField<f32>(this, 0x70, val_a);
    detail::writeField<u32>(this, 0x74, zero_bits);

    const f32 val_b = biasS32ToF32(detail::readField<u32>(param_ptr, 0x0), bias);
    detail::writeField<f32>(this, 0x78, val_b);
    detail::writeField<f32>(this, 0x7c, val_b);
    detail::writeField<u32>(this, 0x80, zero_bits);

    botw::abi::call<void>(0x02534254u, this);

    void* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3ec);
    if (detail::readGlobal<u32>(0x104862d0u) == 0u) {
        detail::writeGlobal<u32>(0x104862d0u, 1u);
        detail::writeGlobal<u32>(0x10486514u, 0x100d8154u);
    }
    if (sub != nullptr &&
        detail::vcallAt<u32>(sub, 0x04, 0x0c, detail::globalPtr(0x10486514u)) != 0u) {
        botw::abi::call<void>(0x02c13360u, sub, detail::fieldPtr(this, 0x20));
    }

    detail::writeField<u32>(this, 0x88, 0x2du);
    detail::writeField<u32>(this, 0x8c, 0x2du);
    detail::writeField<u32>(this, 0x84, detail::readGlobal<u32>(0x100d81d4u));

    const s32 cond = botw::abi::call<s32>(0x02534274u, this);
    const f32 one_f = detail::readGlobal<f32>(0x100d81d8u);
    const u32 rng_val = globalRandom()->getU32();
    const f32 rand01 = detail::bitsToFloat((rng_val >> 9) | 0x3f800000u) - one_f;
    const f32 rand_scaled = (cond == 0) ? std::fmaf(rand01, detail::readGlobal<f32>(0x100d81e4u),
                                                    detail::readGlobal<f32>(0x100d81e8u))
                                        : std::fmaf(rand01, detail::readGlobal<f32>(0x100d81dcu),
                                                    detail::readGlobal<f32>(0x100d81e0u));
    detail::writeField<f32>(this, 0x90, rand_scaled);
    detail::writeField<f32>(this, 0x94, rand_scaled);
    detail::writeField<u32>(this, 0x98, zero_bits);

    void* cur_actor = detail::ptrOf(mActor);
    const f32 pos_x = detail::readField<f32>(cur_actor, 0x204);
    const f32 pos_y = detail::readField<f32>(cur_actor, 0x214);
    const f32 pos_z = detail::readField<f32>(cur_actor, 0x224);
    const f32 front_x = detail::readField<f32>(cur_actor, 0x200);
    const f32 front_y = detail::readField<f32>(cur_actor, 0x210);
    const f32 front_z = detail::readField<f32>(cur_actor, 0x220);
    const f32 dist = detail::readGlobal<f32>(0x100d81ecu);

    detail::writeField<f32>(this, 0x60, pos_x - front_x * dist);
    detail::writeField<f32>(this, 0x64, pos_y - front_y * dist);
    detail::writeField<f32>(this, 0x68, pos_z - front_z * dist);

    botw::abi::call<void>(0x037986e4u, actor, detail::fieldPtr(actor, 0x1f8));

    if (detail::readPtr(actor, 0x330) != nullptr) {
        botw::GuestLocal<sead::SafeString> as_ss(sead::SafeString::fromGuestAddr(0x100d81f0u));
        botw::abi::call<void>(0x0370e85cu, detail::readPtr(actor, 0x394), as_ss.ptr());
    }

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100d8174u);
    }

    void* state_actor = detail::ptrOf(mActor);
    if (state_actor != nullptr &&
        detail::vcallAt<u32>(state_actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
        (detail::readField<u32>(state_actor, 0xa0c) & 8u) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x144);
        return;
    }

    if (detail::readField<u8>(this, 0x9e) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x14c);
    } else if (detail::readField<u8>(detail::readPtr(this, 0x50), 0x0) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x154);
    } else if (detail::readField<u8>(detail::readPtr(this, 0x5c), 0x0) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x15c);
    } else if (detail::readField<u8>(detail::readPtr(this, 0x58), 0x0) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x144);
    } else if (detail::readField<u8>(this, 0x9c) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x12c);
    } else if (detail::readField<u8>(this, 0x9d) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x164);
    } else {
        detail::vcallAt<void>(this, 0x0c, 0x134);
    }
}

void CapturedActorRoot::leave_() {}

bool CapturedActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x100d8104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d808cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d807cu>>(type);
}

BOTW_EXPORT(0x02534038, &CapturedActorRoot::construct);
BOTW_EXPORT(0x02534224, &CapturedActorRoot::init_);
BOTW_EXPORT(0x025342e8, &CapturedActorRoot::enter_);
BOTW_EXPORT(0x02534b38, &CapturedActorRoot::leave_);
BOTW_EXPORT(0x02536110, &CapturedActorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025361d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
