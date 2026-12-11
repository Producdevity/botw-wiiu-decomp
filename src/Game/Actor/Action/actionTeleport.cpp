// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleport.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool Teleport::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abccu, 0x1048abd0u, 0x100b0778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x100b0768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b0748u>>(type);
}

bool Teleport::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024211f4u, this, heap);
}

void Teleport::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024211fcu, this, params);
    const auto* zeroVec = reinterpret_cast<const sead::Vector3f*>(detail::globalPtr(0x10549dd0u));
    mOffset5c.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(zeroVec->x)));
    mOffset5c.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(zeroVec->y)));
    mOffset5c.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(zeroVec->z)));
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 deg = static_cast<u32>((static_cast<u64>(r) * 360ull) >> 32);
    const f32 rad = (static_cast<f32>(static_cast<s32>(deg)) / 360.0f) * 6.2831854820251465f;
    mOffset5c.x =
        botw::abi::call<f32>(0x04210d48u, rad) * static_cast<f32>(*detail::ptrOf(mDistXZ_s));
    mOffset5c.z =
        botw::abi::call<f32>(0x04210514u, rad) * static_cast<f32>(*detail::ptrOf(mDistXZ_s));
    mOffset5c.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mDistY_s))));
}

void Teleport::calc_() { botw::abi::tail_call<void>(0x0242169cu, this); }
void Teleport::leave_() { botw::abi::tail_call<void>(0x02421a50u, this); }

void Teleport::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this);
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
}

BOTW_EXPORT(0x02420d60, &Teleport::loadParams_);
BOTW_EXPORT(0x02420c68, &Teleport::init_);
BOTW_EXPORT(0x02420c6c, &Teleport::enter_);
BOTW_EXPORT(0x02420d58, &Teleport::calc_);
BOTW_EXPORT(0x02420d5c, &Teleport::leave_);
BOTW_EXPORT(0x02420c14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024211a0u>);
BOTW_EXPORT(0x02420f70, &Teleport::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
