// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKeeseNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KeeseNormal* KeeseNormal::construct(KeeseNormal* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KeeseNormal*>(detail::allocObject(0x330u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10116448u);

    detail::writeField<u32>(self, 0x2a4, 0u);
    detail::writeField<u32>(self, 0x2a8, 0u);

    detail::writeGuestPtr(self, 0x2cc, 0x101162e4u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2ac));
    detail::writeField<u32>(self, 0x2b8, 0xffffffffu);
    detail::writeField<u32>(self, 0x2bc, 0xffffffffu);
    detail::writeField<u32>(self, 0x2c0, 0u);
    detail::writeField<u32>(self, 0x2c4, 0u);
    detail::writeField<u8>(self, 0x2c8, 0u);
    detail::writeGuestPtr(self, 0x2cc, 0x101acf38u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2d0));
    detail::writeField<u32>(self, 0x2dc, 0u);

    detail::writeField<u8>(self, 0x2f8, 0u);
    const u32 f_val = detail::readGlobal<u32>(0x1011633cu);
    detail::writeField<u32>(self, 0x2fc, f_val);
    detail::writeField<u32>(self, 0x300, f_val);
    detail::writeField<u32>(self, 0x304, f_val);
    detail::writeField<u32>(self, 0x308, 0u);

    for (s32 off = 0x30c; off < 0x31c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x31c, 0x10116304u);
    detail::writeField<u32>(self, 0x320, 1u);
    detail::writeGuestPtr(self, 0x31c, 0x101b1c6cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x324));
    return self;
}

void KeeseNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0379864cu, rawPtr(mActor), &mHomePos);
    auto copyF32 = [](f32 v) { return static_cast<f32>(static_cast<f64>(v)); };
    mRoamPos.x = copyF32(mHomePos.x);
    mRoamPos.y = copyF32(mHomePos.y);
    mRoamPos.z = copyF32(mHomePos.z);
    botw::abi::call<void>(0x025c2408u, this, params);
    mSpeedScale = 1.0f;
    mIsAlerted = false;
    mTimerA = 0.0f;
    mTimerB = 0.0f;
    botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 1, mGlowSensor);
}

void KeeseNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mRoamHeightFromGlowObj_s, "RoamHeightFromGlowObj");
    getMapUnitParam(&mIsCreateOnFace_m, "IsCreateOnFace");
}

bool KeeseNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c778u, 0x1048c77cu, 0x1011632cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x101162c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101162b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101162a4u>>(type);
}

BOTW_EXPORT(0x026e0e1c, &KeeseNormal::construct);
BOTW_EXPORT(0x026e11ac, &KeeseNormal::enter_);
BOTW_EXPORT(0x026e1c44, &KeeseNormal::loadParams_);

BOTW_EXPORT(0x026e2824, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e2894, &KeeseNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
