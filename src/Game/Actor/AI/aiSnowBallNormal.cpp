// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSnowBallNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using SnowContactActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485e9cu, 0x10486518u, 0x1015c22cu>;
using SnowMassTargetTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x1015c29cu>;

struct SnowContactIter {
    gptr<gptr<props::ContactBodyView>> cur{};
    BOTW_PAD(0x04, 0x04);
    gptr<gptr<props::ContactBodyView>> end{};
    BOTW_PAD(0x0c, 0x08);
};
BOTW_CHECK_SIZE(SnowContactIter, 0x14);

} // namespace

void SnowBallNormal::loadParams_() {
    botw::abi::call<void>(0x02614fc8u, this); // uking::ai::FixableLiftable::loadParams_
    getStaticParam(&mScaleRate_s, "ScaleRate");
    getStaticParam(&mScaleMax_s, "ScaleMax");
    getStaticParam(&mCarryScaleLimit_s, "CarryScaleLimit");
    getStaticParam(&mSendSignalLinearVelTh_s, "SendSignalLinearVelTh");
    getStaticParam(&mSendSignalScaleTh_s, "SendSignalScaleTh");
    getStaticParam(&mScaleMin_s, "ScaleMin");
    getStaticParam(&mDeleteUnderWaterDepth_s, "DeleteUnderWaterDepth");
    getStaticParam(&mMaxImpulseMassRate_s, "MaxImpulseMassRate");
    getStaticParam(&mAttReturnOnOffset_s, "AttReturnOnOffset");
    getStaticParam(&mScaleIncreaseDistance_s, "ScaleIncreaseDistance");
    getStaticParam(&mItemDropSetScaleOffset_s, "ItemDropSetScaleOffset");
    getStaticParam(&mItemDropDeleteScaleOffset_s, "ItemDropDeleteScaleOffset");
    getStaticParam(&mMinImpulseRatio_s, "MinImpulseRatio");
}

bool SnowBallNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02614d6cu, this, heap);
}

void SnowBallNormal::calc_() {
    void* actor = rawPtr(mActor);
    void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));
    f32 scale = static_cast<f32>(fieldAt<be<f32>>(actor, 0x274u));
    if (phys == nullptr) {
        botw::abi::call<void>(0x02614e5cu, this); // uking::ai::FixableLiftable::calc_
        return;
    }

    bool on_snow_ground = false;
    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0x40000000u) == 0u) {
        if (u8* body = rawPtr(fieldAt<gptr<u8>>(phys, 0x64u))) {
            if (void* list = rawPtr(fieldAt<gptr<void>>(body, 0x08u))) {
                botw::GuestLocal<SnowContactIter> check;
                botw::abi::call<void>(0x034cefacu, check.ptr(), body + 0x34u, list);
                if (rawPtr(check->cur) != rawPtr(check->end)) {
                    botw::GuestLocal<props::ActorHandle> ref;
                    ref->flag0 = 0u;
                    ref->actor = nullptr;
                    ref->flag8 = 0u;

                    botw::GuestLocal<SnowContactIter> it;
                    botw::GuestLocal<SnowContactIter> end;
                    botw::abi::call<void>(0x034cefacu, it.ptr(), body + 0x34u, list);
                    botw::abi::call<void>(0x034cf0b4u, end.ptr(), body + 0x34u, list, 1u);
                    while (rawPtr(it->cur) != rawPtr(end->cur)) {
                        const auto* entry = rawPtr(*rawPtr(it->cur));
                        void* target = rawPtr(fieldAt<gptr<void>>(entry, 0x04u));
                        bool skip_material = false;
                        if (target != nullptr) {
                            void* other = dynamicCast<SnowContactActorTypeNode>(
                                rawPtr(fieldAt<gptr<void>>(target, 0x60u)), 0x0u);
                            if (other != nullptr) {
                                botw::abi::call<void>(0x0312a6e4u, other, ref.ptr());
                                if (rawPtr(ref->actor) != nullptr &&
                                    botw::abi::call<u32>(0x030e0790u, ref.ptr(), 0x0f3fc1b8u) !=
                                        0u) {
                                    skip_material = true;
                                }
                            }
                        }
                        if (!skip_material) {
                            const u32 mat =
                                static_cast<u32>(fieldAt<be<u32>>(entry, 0x30u)) & 0x3fu;
                            if (mat == 9u || mat == 22u)
                                on_snow_ground = true;
                        }
                        auto cur = rawPtr(it->cur);
                        auto finish = rawPtr(it->end);
                        do {
                            ++cur;
                        } while (cur != finish && (rawPtr(*cur)->active & 1u) != 0u);
#if BOTW_GUEST_LAYOUT
                        it->cur =
                            gptr<gptr<props::ContactBodyView>>::from_raw(botw::host_to_guest(cur));
#else
                        it->cur = cur;
#endif
                    }
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                }
            }
        }
    }

    botw::GuestLocal<sead::Vector3f> cur_pos;
    *cur_pos.ptr() = props::readActorPos(actor);
    if (on_snow_ground) {
        const f32 scale_max = static_cast<f32>(*rawPtr(mScaleMax_s));
        if (scale < scale_max) {
            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, cur_pos.ptr(), &mPrevPosX);
            if (!(dist < static_cast<f32>(*rawPtr(mScaleIncreaseDistance_s)))) {
                const f32 rate = static_cast<f32>(*rawPtr(mScaleRate_s));
                scale = std::fma(dist, rate, scale);
            }
        }
    }

    if (void* area = botw::abi::call<void*>(0x03799d7cu, actor, 0u)) {
        scale *= static_cast<f32>(fieldAt<be<f32>>(area, 0x164u));
        const f32 scale_min = static_cast<f32>(*rawPtr(mScaleMin_s));
        const f32 scale_max = static_cast<f32>(*rawPtr(mScaleMax_s));
        if (scale < scale_min)
            scale = scale_min;
        else if (scale > scale_max)
            scale = scale_max;
    }

    fieldAt<be<f32>>(actor, 0x274u) = scale;
    fieldAt<be<f32>>(actor, 0x278u) = scale;
    fieldAt<be<f32>>(actor, 0x27cu) = scale;

    const f32 mass_val = botw::abi::call<f32>(0x0348cd20u, phys);
    const f32 ref_scale = static_cast<f32>(mRefScale);
    if (ref_scale > 0.0f) {
        f32 mass_ratio = mass_val / ref_scale;
        if (scale < 1.0f)
            mass_ratio = (ref_scale * (scale * scale)) / ref_scale;
        void* raw_target = virtualCall<void*>(actor, 0xe8u, 126u);
        void* mass_target = dynamicCast<SnowMassTargetTypeNode>(raw_target, 0x1cu);
        if (mass_target != nullptr) {
            const f32 min_ratio = static_cast<f32>(*rawPtr(mMinImpulseRatio_s));
            if (mass_ratio < min_ratio)
                mass_ratio = min_ratio;
            botw::abi::call<void>(0x02ae91d4u, mass_target, mass_ratio);
        }
    }

    botw::GuestLocal<sead::Vector3f> vel;
    botw::abi::call<void>(0x03488aecu, phys, vel.ptr());
    constexpr f32 kFrameDt = 0.03333333507180214f;
    vel->x = static_cast<f32>(vel->x) * kFrameDt;
    vel->y = static_cast<f32>(vel->y) * kFrameDt;
    vel->z = static_cast<f32>(vel->z) * kFrameDt;
    if (scale >= static_cast<f32>(*rawPtr(mSendSignalScaleTh_s))) {
        const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());
        if (speed >= static_cast<f32>(*rawPtr(mSendSignalLinearVelTh_s)))
            botw::abi::call<void>(0x0339a080u, actor);
    }

    mPrevPosX = cur_pos->x;
    mPrevPosY = cur_pos->y;
    mPrevPosZ = cur_pos->z;

    const f32 carry_limit = static_cast<f32>(*rawPtr(mCarryScaleLimit_s));
    if (scale >= carry_limit) {
        botw::abi::call<void>(0x0339bd70u, actor);
    } else if (scale <= carry_limit - static_cast<f32>(*rawPtr(mAttReturnOnOffset_s))) {
        botw::GuestLocal<props::SafeStringView> key;
        props::storeRodataStringView<0x1015c2ccu>(*key.ptr(), "Grab");
        if (botw::abi::call<u32>(0x03397df8u, actor, key.ptr()) != 1u)
            botw::abi::call<void>(0x0339bd58u, actor);
    }

    botw::abi::call<u32>(0x028e98dcu, this);
    bool should_melt = false;
    if (mDropFlag != 0u) {
        const f32 drop_th = static_cast<f32>(mDropScaleThreshold);
        if (drop_th > 0.0f &&
            scale <= drop_th + static_cast<f32>(*rawPtr(mItemDropDeleteScaleOffset_s))) {
            should_melt = true;
        }
    }

    f32 water_depth = 0.0f;
    if (fieldAt<u8>(actor, 0x437u) != 0u) {
        water_depth = static_cast<f32>(fieldAt<be<f32>>(actor, 0x474u)) -
                      static_cast<f32>(fieldAt<be<f32>>(actor, 0x214u));
    }
    if (water_depth >= scale || should_melt) {
        botw::abi::call<void>(0x028e9bd0u, this);
        return;
    }
    botw::abi::call<void>(0x02614e5cu, this); // uking::ai::FixableLiftable::calc_
}

void SnowBallNormal::leave_() { botw::abi::call<void>(0x02614fc4u, this); }

bool SnowBallNormal::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x03000009u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1015c3d0u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x028e9bd0u, this);
            return true;
        }
    }
    return botw::abi::call<bool>(0x0261503cu, this, &message);
}

BOTW_EXPORT(0x028ea174, &SnowBallNormal::loadParams_);

BOTW_EXPORT(0x028e9880, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02614c9cu>);
BOTW_EXPORT(0x028e98d4, &SnowBallNormal::init_);
BOTW_EXPORT(0x028e9be0, &SnowBallNormal::calc_);
BOTW_EXPORT(0x028ea170, &SnowBallNormal::leave_);
BOTW_EXPORT(0x028ea350, &SnowBallNormal::handleMessage_);
BOTW_EXPORT(0x028ea510, &aiHandlePendingChildChange);

} // namespace uking::ai
