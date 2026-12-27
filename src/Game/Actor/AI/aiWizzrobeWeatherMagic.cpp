#include "Game/Actor/AI/aiWizzrobeWeatherMagic.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void setTargetVec3Param(ksys::act::ai::ActionBase* child, void* value, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0298a3b4u;
    child->setDynamicParamImpl<0x0298a6f8u>(value, key.ptr(), setter.ptr());
}

void writeWeatherEventTag(void* dst) {
    detail::writeField<u32>(dst, 0x0, detail::readGlobal<u32>(0x10174a18u));
    detail::writeField<u32>(dst, 0x4, detail::readGlobal<u32>(0x10174a1cu));
}

} // namespace

void WizzrobeWeatherMagic::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> key_cast(sead::SafeString::fromGuestAddr(0x10174afcu));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_cast.ptr()) != 0u) {
            botw::abi::call<void>(0x02989714u, this);
            return;
        }
        botw::GuestLocal<sead::SafeString> key_invoke(sead::SafeString::fromGuestAddr(0x10174b04u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_invoke.ptr()) != 0u)
            setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> key_cast(sead::SafeString::fromGuestAddr(0x10174afcu));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_cast.ptr()) != 0u) {
        void* actor = detail::ptrOf(mActor);
        if (void* as_list = detail::readPtr(actor, 0x394)) {
            if (botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u) {
                botw::abi::call<void>(0x02989714u, this);
                return;
            }
        }
        setTargetVec3Param(child, detail::ptrOf(mTargetPos_d), 0x10174b0cu);
        botw::GuestLocal<sead::Vector3f> aim_pos;
        botw::abi::call<void>(0x02988ed0u, this, aim_pos.ptr());
        setTargetVec3Param(child, aim_pos.ptr(), 0x10174b1cu);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_chant(sead::SafeString::fromGuestAddr(0x10174b14u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_chant.ptr()) != 0u) {
        const f32 threshold = detail::readGlobal<f32>(0x10174af8u);
        bool ready_to_check = !(detail::readField<f32>(this, 0x34) > threshold);
        if (!ready_to_check) {
            botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x30));
            ready_to_check = !(detail::readField<f32>(this, 0x34) > threshold);
        }
        if (ready_to_check) {
            void* actor = detail::ptrOf(mActor);
            if (void* as_list = detail::readPtr(actor, 0x394)) {
                botw::GuestLocal<LocalStorage<0x8u>> event_tag;
                writeWeatherEventTag(event_tag.ptr());
                if (botw::abi::call<u32>(0x0370f324u, as_list, 0x47u, 0u, 0u, 0u, event_tag.ptr(),
                                         1u) != 0u) {
                    botw::abi::call<void>(0x029897f4u, this);
                    return;
                }
            }
        }
        setTargetVec3Param(child, detail::ptrOf(mTargetPos_d), 0x10174b0cu);
        botw::GuestLocal<sead::Vector3f> aim_pos;
        botw::abi::call<void>(0x02988ed0u, this, aim_pos.ptr());
        setTargetVec3Param(child, aim_pos.ptr(), 0x10174b1cu);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_invoke(sead::SafeString::fromGuestAddr(0x10174b04u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_invoke.ptr()) == 0u)
        return;

    setTargetVec3Param(child, detail::ptrOf(mTargetPos_d), 0x10174b1cu);
    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    botw::GuestLocal<sead::SafeString> event_name(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (as_list == nullptr)
        return;

    botw::GuestLocal<LocalStorage<0x8u>> event_tag;
    writeWeatherEventTag(event_tag.ptr());
    if (botw::abi::call<u32>(0x0370f324u, as_list, 0x47u, event_name.ptr(), 0u, 0u, event_tag.ptr(),
                             1u) == 0u)
        return;

    botw::GuestLocal<sead::SafeString> expected_name(sead::SafeString::fromGuestAddr(0x10174b28u));
    if (!event_name->isEqual(*expected_name))
        return;

    void* weather_handle = detail::ptrOf(mWeatherHandle);
    if (weather_handle == nullptr)
        return;

    void* gparam_list = getGParamList();
    const u32 count = detail::readField<u32>(gparam_list, 0x240);
    void* list_base = detail::readPtr(gparam_list, 0x244);
    if (void* entry = detail::readPtr(list_base, count > 0x3fu ? 0xfc : 0))
        botw::abi::call<void>(0x02b825dcu, weather_handle, detail::readField<u32>(entry, 0x2c));
}

void WizzrobeWeatherMagic::leave_() {
    auto* mgr = rawPtr(botw::global_at<gptr<u8>, 0x1046378cu>());
    auto* sub = mgr + 0x5c0;
    if (sub && botw::abi::call<bool>(0x02a27aa8u, sub, rawPtr(mActor)))
        return;
    if (auto* handle = rawPtr(mWeatherHandle))
        handle->mState = 2u;
}

bool WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e320u, 0x1048e324u, 0x10174a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174a40u>>(type);
}

void WizzrobeWeatherMagic::loadParams_() {
    getStaticParam(&mRiseLength_s, "RiseLength");
    getStaticParam(&mTimer_s, "Timer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

BOTW_EXPORT(0x02988e74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0298989c, &WizzrobeWeatherMagic::calc_);
BOTW_EXPORT(0x0298a108, &WizzrobeWeatherMagic::leave_);
BOTW_EXPORT(0x0298a164, &WizzrobeWeatherMagic::loadParams_);
BOTW_EXPORT(0x0298a844, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298a880, &aiPostLeave);
BOTW_EXPORT(0x0298a88c, &WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
