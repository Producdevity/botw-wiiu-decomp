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

void KeeseNormal::calc_() {
    if (!mIsAlerted && detail::readBool(*detail::ptrOf(mIsCreateOnFace_m))) {
        const f32 threshold = detail::readGlobal<f32>(0x10116374u);
        bool check_result = false;
        if (static_cast<f32>(mTimerA) > threshold) {
            void* search_query = detail::readPtr(this, 0x308);
            if (search_query != nullptr && botw::abi::call<bool>(0x034cc344u, search_query)) {
                check_result = true;
            } else {
                search_query = detail::readPtr(this, 0x308);
                if (search_query == nullptr) {
                    botw::GuestLocal<be<u32>> layer(15u);
                    search_query = botw::abi::call<void*>(0x034cc2f8u, nullptr, layer.ptr());
                    detail::writePtr(this, 0x308, search_query);
                }
                if (search_query != nullptr) {
                    botw::abi::call<void>(0x026e1244u, this);
                }
                botw::abi::call<void>(0x026e12d4u, this);
            }
        } else {
            check_result = true;
        }

        if (check_result) {
            void* search_query = detail::readPtr(this, 0x308);
            if (search_query != nullptr && detail::readField<u32>(search_query, 0x50) == 1u) {
                if (detail::readField<u8>(search_query, 0x20) != 0u) {
                    botw::abi::call<void>(0x034c9f68u, search_query, &mHomePos);
                    search_query = detail::readPtr(this, 0x308);
                    mIsAlerted = true;
                }
                botw::abi::call<void>(0x034cc350u, search_query);
                const u32 timer_bits = detail::readGlobal<u32>(0x1011633cu);
                const u32 scale_bits = detail::readGlobal<u32>(0x10116340u);
                detail::writeField<u32>(this, 0x300, timer_bits);
                detail::writeField<u32>(this, 0x2fc, timer_bits);
                detail::writePtr(this, 0x308, nullptr);
                detail::writeField<u32>(this, 0x304, scale_bits);
                botw::abi::call<void>(0x026e12d4u, this);
            } else {
                botw::abi::call<void>(0x037924b4u, &mTimerA);
                botw::abi::call<void>(0x026e12d4u, this);
            }
        }
    } else {
        botw::abi::call<void>(0x026e12d4u, this);
    }

    bool child_done = false;
    if (aiIsCurrentChildRaw(this, rodataStr<0x10116388u>(""))) {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child))
            child_done = true;
    }

    if (child_done) {
        botw::abi::call<void>(0x026e164cu, this);
    } else {
        bool child_failed = false;
        if (aiIsCurrentChildRaw(this, rodataStr<0x10116398u>(""))) {
            ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
            if (aiIsChildFailed(child))
                child_failed = true;
        }

        if (child_failed) {
            mIsAlerted = false;
            detail::vcallAt<void>(this, 0x0c, 0x12c);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10116378u>(""))) {
            botw::abi::call<void>(0x025c6a20u, this);
        } else {
            bool alerted_changeable = false;
            if (mIsAlerted) {
                ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
                if (aiIsChildChangeable(child) &&
                    aiIsCurrentChildRaw(this, rodataStr<0x10116380u>(""))) {
                    alerted_changeable = true;
                }
            }

            if (alerted_changeable) {
                detail::vcallAt<void>(this, 0x0c, 0x12c);
            } else {
                ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
                if (aiIsChildChangeable(child) && detail::readField<u8>(this, 0x2c8) != 0u) {
                    botw::abi::call<void>(0x026e1678u, this, detail::fieldPtr(this, 0x2d0));
                    detail::writeField<u8>(this, 0x2c8, 0u);
                    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x2ac));
                    detail::vcallAt<void>(detail::fieldPtr(this, 0x2ac), 0x20, 0x1c);
                    return;
                }
                botw::abi::call<void>(0x025c6a20u, this);
            }
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10116380u>(""))) {
        botw::GuestLocal<sead::Vector3f> target_pos;
        detail::vcallAt<void>(this, 0x0c, 0x184, target_pos.ptr());
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101163a8u>(""));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x026e2520u});
        child->setDynamicParamImpl<0x026e26d8u>(target_pos.ptr(), key.ptr(), pmf.ptr());
    }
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
BOTW_EXPORT(0x026e1730, &KeeseNormal::calc_);
BOTW_EXPORT(0x026e1c44, &KeeseNormal::loadParams_);

BOTW_EXPORT(0x026e2824, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e2894, &KeeseNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
