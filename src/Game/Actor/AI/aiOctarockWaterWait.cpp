// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockWaterWait.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kKeyWait = 0x10134f54u;
constexpr u32 kKeyRise = 0x10134f5cu;
constexpr u32 kKeyFloat = 0x10134f64u;
constexpr u32 kKeyWigReact = 0x10134f6cu;
constexpr u32 kKeyNoticePlayer = 0x10134f7cu;
constexpr u32 kKeyNoticeSound = 0x10134f98u;
constexpr u32 kKeyFloatEnd = 0x10134fa8u;
constexpr u32 kKeyBaseHeight = 0x10134fb8u;

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

f32 pickRandomTimer(s32 min_val, s32 max_val) {
    const u32 lo = static_cast<u32>(min_val);
    const u32 hi = static_cast<u32>(max_val);
    const u32 picked = (lo == hi) ? lo : (randomU32(globalRandom(), hi - lo) + lo);
    return static_cast<f32>(static_cast<s32>(picked));
}

struct OctaSub390View {
    BOTW_PAD(0x00, 0xac);
    be<s32> mStateAC{};
};
BOTW_CHECK_OFFSET(OctaSub390View, mStateAC, 0xac);

struct OctaActorView {
    BOTW_PAD(0x00, 0x390);
    gptr<OctaSub390View> mSub390{};
};
BOTW_CHECK_OFFSET(OctaActorView, mSub390, 0x390);

} // namespace

void OctarockWaterWait::calc_() {
    constexpr u32 kCheckIsAboveWater = 0x027dedb8u;
    constexpr u32 kStartRise = 0x027dee20u;
    constexpr u32 kStartWait = 0x027deec8u;
    constexpr u32 kFindPlayerTarget = 0x027df134u;
    constexpr u32 kChangeNoticePlayer = 0x027df1f0u;
    constexpr u32 kFindSoundPos = 0x027df2c4u;
    constexpr u32 kChangeNoticeSound = 0x027df4a0u;
    constexpr u32 kChangeFloat = 0x027df5b8u;
    constexpr u32 kChangeFloatEnd = 0x027df698u;
    constexpr u32 kChangeWaitOrEnd = 0x027df6f4u;
    constexpr u32 kFindWigTarget = 0x027df7c0u;
    constexpr u32 kChangeWigReact = 0x027df8f4u;
    constexpr u32 kUpdateActorTarget = 0x0294e1d0u;
    constexpr u32 kTickTimer = 0x0379241cu;
    constexpr u32 kSetBaseHeightAITreeVar = 0x027e0540u;
    constexpr u32 kSetBaseHeightDynamicParam = 0x027e06ecu;

    const u32 is_above_water = botw::abi::call<u32>(kCheckIsAboveWater, this);
    const f32 no_rise_time = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mNoRiseTime_s)));

    if (static_cast<f32>(mFloat3C) > no_rise_time && isCurrentChildNamed(this, kKeyWait) &&
        is_above_water != 0u) {
        botw::abi::call<void>(kTickTimer, &mRiseTimer40, -1.0f);
    } else {
        mRiseTimer40 = pickRandomTimer(mRiseMin44, mRiseMax48);
    }

    if (is_above_water == 0u && !isCurrentChildNamed(this, kKeyWait)) {
        botw::abi::call<void>(kTickTimer, &mFloatTimer4C, -1.0f);
    } else {
        mFloatTimer4C = pickRandomTimer(mFloatMin50, mFloatMax54);
    }

    auto* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        if (isCurrentChildNamed(this, kKeyRise)) {
            if (void* target = botw::abi::call<void*>(kFindPlayerTarget, this)) {
                botw::abi::call<void>(kUpdateActorTarget, detail::ptrOf(mActor),
                                      detail::fieldPtr(target, 0x04),
                                      detail::fieldPtr(target, 0x4c), 0u);
                botw::abi::call<void>(kChangeNoticePlayer, this, detail::fieldPtr(target, 0x7c));
                return;
            }
            botw::GuestLocal<LocalStorage<0x0cu>> sound_pos;
            if (botw::abi::call<u32>(kFindSoundPos, this, sound_pos.ptr()) != 0u) {
                botw::abi::call<void>(kChangeNoticeSound, this, sound_pos.ptr());
                return;
            }
            botw::abi::call<void>(kChangeFloat, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyFloat)) {
            botw::abi::call<void>(kChangeFloatEnd, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyNoticePlayer)) {
            botw::abi::call<void>(kChangeWaitOrEnd, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyNoticeSound)) {
            botw::abi::call<void>(kChangeFloat, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyWigReact)) {
            botw::abi::call<void>(kChangeWaitOrEnd, this);
            return;
        }
        if (isCurrentChildNamed(this, kKeyFloatEnd)) {
            botw::abi::call<void>(kChangeWaitOrEnd, this);
        } else {
            botw::abi::call<void>(kStartWait, this);
            return;
        }
    } else if (child->callVirtual<u32>(0x34u) != 0u) {
        if (isCurrentChildNamed(this, kKeyWait)) {
            if (!(static_cast<f32>(mRiseTimer40) > 0.0f) && is_above_water != 0u) {
                botw::abi::call<void>(kStartRise, this);
                return;
            }
        } else {
            bool skip_float_end = false;
            if (isCurrentChildNamed(this, kKeyFloat) || isCurrentChildNamed(this, kKeyRise)) {
                if (void* target = botw::abi::call<void*>(kFindPlayerTarget, this)) {
                    botw::abi::call<void>(kUpdateActorTarget, detail::ptrOf(mActor),
                                          detail::fieldPtr(target, 0x04),
                                          detail::fieldPtr(target, 0x4c), 0u);
                    botw::abi::call<void>(kChangeNoticePlayer, this,
                                          detail::fieldPtr(target, 0x7c));
                    return;
                }
                botw::GuestLocal<LocalStorage<0x0cu>> pos_buf;
                if (botw::abi::call<u32>(kFindSoundPos, this, pos_buf.ptr()) != 0u) {
                    botw::abi::call<void>(kChangeNoticeSound, this, pos_buf.ptr());
                    return;
                }
                if (botw::abi::call<u32>(kFindWigTarget, this, pos_buf.ptr()) != 0u) {
                    botw::abi::call<void>(kChangeWigReact, this, pos_buf.ptr());
                    return;
                }
            } else if (isCurrentChildNamed(this, kKeyNoticeSound)) {
                if (void* target = botw::abi::call<void*>(kFindPlayerTarget, this)) {
                    botw::abi::call<void>(kUpdateActorTarget, detail::ptrOf(mActor),
                                          detail::fieldPtr(target, 0x04),
                                          detail::fieldPtr(target, 0x4c), 0u);
                    botw::abi::call<void>(kChangeNoticePlayer, this,
                                          detail::fieldPtr(target, 0x7c));
                    return;
                }
                botw::GuestLocal<LocalStorage<0x0cu>> wig_pos;
                if (botw::abi::call<u32>(kFindWigTarget, this, wig_pos.ptr()) != 0u) {
                    botw::abi::call<void>(kChangeWigReact, this, wig_pos.ptr());
                    return;
                }
            } else {
                skip_float_end = true;
            }
            if (!skip_float_end && is_above_water == 0u &&
                !(static_cast<f32>(mFloatTimer4C) > 0.0f)) {
                botw::abi::call<void>(kChangeFloatEnd, this);
                return;
            }
        }
    }

    if (isCurrentChildNamed(this, kKeyWait)) {
        const f32 wait_limit = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mNoRiseTime_s)));
        if (static_cast<f32>(mFloat3C) < wait_limit)
            botw::abi::call<void>(kTickTimer, &mFloat3C, 1.0f);
        return;
    }

    if (!isCurrentChildNamed(this, kKeyFloat) && !isCurrentChildNamed(this, kKeyNoticeSound))
        return;

    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x437) == 0u)
        return;

    const f32 water_y = detail::readField<f32>(actor, 0x474);
    const f32 actor_y = detail::readField<f32>(actor, 0x214);
    const f32 depth = water_y - actor_y;
    if (!(depth > 0.0f))
        return;

    const f32 base_y = detail::readField<f32>(actor, 0x214);
    const f32 min_height = static_cast<f32>(*detail::ptrOf(mMinHeightFromWater_s));
    const f32 next_height = (base_y + depth) + min_height;
    if (!(next_height > static_cast<f32>(mFloat58)))
        return;

    mFloat58 = next_height;
    auto* target_child = vcallGetCurrentChild();
    botw::GuestLocal<be<f32>> height_param;
    detail::writeField<u32>(height_param.ptr(), 0, detail::readField<u32>(this, 0x58));
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(kKeyBaseHeight));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(
        ksys::act::ai::GhsPmf{0, -1, kSetBaseHeightAITreeVar});
    target_child->setDynamicParamImpl<kSetBaseHeightDynamicParam>(height_param.ptr(), key.ptr(),
                                                                  setter.ptr());
}

void OctarockWaterWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFloat3C = 0.0f;

    const s32 rmin = *mRiseDelayTimeMin_s;
    const s32 rmax = *mRiseDelayTimeMax_s;
    const s32 rlo = (rmin < rmax) ? rmin : rmax;
    const s32 rhi = (rmax > rmin) ? rmax : rmin;
    mRiseMin44 = rlo;
    mRiseMax48 = rhi;
    const s32 rval = (rlo == rhi)
                         ? rlo
                         : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(rhi - rlo)) +
                                            static_cast<u32>(rlo));
    mRiseTimer40 = static_cast<f32>(rval);

    const s32 fmin = *mFinishFloatDelayTimeMin_s;
    const s32 fmax = *mFinishFloatDelayTimeMax_s;
    const s32 flo = (fmin < fmax) ? fmin : fmax;
    const s32 fhi = (fmax > fmin) ? fmax : fmin;
    mFloatMin50 = flo;
    mFloatMax54 = fhi;
    const s32 fval = (flo == fhi)
                         ? flo
                         : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(fhi - flo)) +
                                            static_cast<u32>(flo));
    mFloatTimer4C = static_cast<f32>(fval);
    mFloat58 = -1.0f;

    auto* av = reinterpret_cast<OctaActorView*>(rawPtr(mActor));
    if (static_cast<s32>(rawPtr(av->mSub390)->mStateAC) == 5 ||
        botw::abi::call<u32>(0x027dedb8u, this) == 0u) {
        botw::abi::call<void>(0x027deec8u, this);
    } else {
        botw::abi::call<void>(0x027dee20u, this);
    }
}

bool OctarockWaterWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf54u, 0x1048cf58u, 0x10134e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10134e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10134e48u>>(type);
}

bool OctarockWaterWait::init_(sead::Heap* heap) { return true; }

void OctarockWaterWait::leave_() {
    using UnitType = sead::RuntimeTypeInfo::TypeNode<0x10488cc8u, 0x10488cccu, 0x10134e68u>;
    auto* unit = rawPtr(*reinterpret_cast<gptr<void>*>(rawPtr(mOctarockFormChangeUnit_a)));
    if (auto* form_unit = dynamicCast<UnitType>(unit, 0x0u))
        botw::abi::call<void>(0x02b442fcu, form_unit);
    virtualCall<void>(rawPtr(mActor), 0xe8u, 92u, 0u, 0.0f);
}

void OctarockWaterWait::loadParams_() {
    getStaticParam(&mNoRiseTime_s, "NoRiseTime");
    getStaticParam(&mRiseDelayTimeMin_s, "RiseDelayTimeMin");
    getStaticParam(&mRiseDelayTimeMax_s, "RiseDelayTimeMax");
    getStaticParam(&mFinishFloatDelayTimeMin_s, "FinishFloatDelayTimeMin");
    getStaticParam(&mFinishFloatDelayTimeMax_s, "FinishFloatDelayTimeMax");
    getStaticParam(&mMinHeightFromWater_s, "MinHeightFromWater");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

BOTW_EXPORT(0x027e0880, &OctarockWaterWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ded5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027dedb0, &OctarockWaterWait::init_);
BOTW_EXPORT(0x027deee4, &OctarockWaterWait::enter_);
BOTW_EXPORT(0x027df9c8, &OctarockWaterWait::calc_);
BOTW_EXPORT(0x027e0320, &OctarockWaterWait::leave_);
BOTW_EXPORT(0x027e03d8, &OctarockWaterWait::loadParams_);

} // namespace uking::ai
