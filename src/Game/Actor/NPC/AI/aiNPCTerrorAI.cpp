// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/NPC/AI/aiNPCTerrorAI.h"

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

void NPCTerrorAI::enter_() {
#if BOTW_GUEST_LAYOUT
    const u32 terror_level = static_cast<u32>(toS32(static_cast<f32>(*rawPtr(mTerrorLevel_d))));
    u32 is_same_as = 0u;

    void* const as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    const char* const cur_as = botw::abi::call<const char*>(0x03712fd0u, as_ctrl, 0x3bu, 1u);
    botw::GuestLocal<sead::SafeString> cur_as_str(cur_as);
    botw::GuestLocal<sead::SafeString> sit_on_obj_str(rodataStr<0x102b1514u>("SitOnObject"));
    if (cur_as_str->isEqual(*sit_on_obj_str)) {
        is_same_as = 1u;
    } else {
        botw::GuestLocal<sead::SafeString> next_as_str(rodataStr<0x102b1500u>(""));
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                              0x3bu, next_as_str.ptr(), 0u);
    }

    botw::GuestLocal<LocalStorage<0x684u>> pack_storage;
    botw::abi::call<void>(0x0420cbd8u, pack_storage.ptr(), 0x20u, 0x34u, 0x0332ac3cu);
    auto* const pack = reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack_storage.ptr());
    fieldAt<be<u32>>(pack, 0x680u) = 0u;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b154cu>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack, rawPtr(mTargetPos_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b158cu>("IsReturnFromDemo"));
        const u32 val = static_cast<u32>(fieldAt<u8>(rawPtr(mIsReturnFromDemo_d), 0u));
        botw::abi::call<void>(0x030ec860u, pack, val, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b15a0u>("IsTimeOver"));
        const u32 val = static_cast<u32>(fieldAt<u8>(rawPtr(mIsTimeOver_d), 0u));
        botw::abi::call<void>(0x030ec860u, pack, val, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1520u>("TerrorLevel"));
        botw::abi::call<void>(0x030ec67cu, pack, static_cast<s32>(terror_level), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b152cu>("IsNeedUnEquipWeapon"));
        const u32 val = static_cast<u32>(fieldAt<u8>(rawPtr(mIsNeedUnEquipWeapon_d), 0u));
        botw::abi::call<void>(0x030ec860u, pack, val, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1558u>("IsSitting"));
        botw::abi::call<void>(0x030ec860u, pack, is_same_as, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1564u>("TargetVel"));
        botw::abi::call<void>(0x030ec7dcu, pack, rawPtr(mTargetVel_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1570u>("TerrorEmitter"));
        botw::abi::call<void>(0x030ec8d0u, pack, rawPtr(mTerrorEmitter_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1540u>("TerrorLayer"));
        botw::abi::call<void>(0x030ec67cu, pack, static_cast<s32>(*rawPtr(mTerrorLayer_d)),
                              key.ptr(), -1);
    }

    mTerrorState = terror_level;
    switch (terror_level) {
    case 1u:
        aiChangeChildRaw(
            this, rodataStr<0x102b15acu>("\xe8\xba\xab\xe6\xa7\x8b\xe3\x81\x88\xe3\x82\x8b"), pack);
        break;
    case 2u:
        aiChangeChildRaw(this, rodataStr<0x102b1504u>("\xe9\xa9\x9a\xe3\x81\x8f"), pack);
        break;
    case 3u:
        aiChangeChildRaw(this, rodataStr<0x102b1580u>("\xe6\x95\xb5\xe9\x81\xad\xe9\x81\x87"),
                         pack);
        break;
    case 4u:
        aiChangeChildRaw(this, rodataStr<0x102b150cu>("\xe9\x80\x83\xe8\xb5\xb0"), pack);
        break;
    case 5u:
        aiChangeChildRaw(
            this, rodataStr<0x102b15bcu>("\xe5\x85\xa8\xe5\x8a\x9b\xe9\x80\x83\xe8\xb5\xb0"), pack);
        break;
    default:
        aiChangeChildRaw(
            this, rodataStr<0x102b15acu>("\xe8\xba\xab\xe6\xa7\x8b\xe3\x81\x88\xe3\x82\x8b"), pack);
        aiSetFailed(this);
        break;
    }

    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x0332acd8u, 0u, 0u);
#endif
}

namespace {

#if BOTW_GUEST_LAYOUT
template <u32 RecurseAddr, u32 SetterAddr>
void setChildDynamicParam(ksys::act::ai::ActionBase* child, void* value, const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = SetterAddr;
    child->setDynamicParamImpl<RecurseAddr>(value, key.ptr(), setter.ptr());
}

template <u32 DefaultFn, u32 RecurseAddr, u32 GetterAddr, typename OutPtr>
void getDynamicParamDispatched(const ksys::act::ai::ActionBase* self, OutPtr* out,
                               const char* key_str) {
    botw::GuestCString cs(key_str);
    botw::GuestLocal<sead::SafeString> key(cs.cstr());
    botw::GuestLocal<LocalStorage<8u>> default_value;
    fieldAt<be<u32>>(default_value.ptr(), 0x0u) = botw::abi::call<u32>(DefaultFn);
    fieldAt<be<u32>>(default_value.ptr(), 0x4u) = 0u;
    botw::GuestLocal<ksys::act::ai::GhsPmf> getter{};
    getter->delta = 0;
    getter->index = -1;
    getter->fn_or_vptr_off = GetterAddr;
    self->getDynamicParamImpl<RecurseAddr, false>(out, key.ptr(), getter.ptr(),
                                                  default_value.ptr());
}
#endif

} // namespace

void NPCTerrorAI::calc_() {
#if BOTW_GUEST_LAYOUT
    auto* child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    setChildDynamicParam<0x0332b6b8u, 0x0332ab80u>(child, rawPtr(mTargetPos_d),
                                                   rodataStr<0x102b15f8u>("TargetPos"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    botw::GuestLocal<u8> is_time_over(fieldAt<u8>(rawPtr(mIsTimeOver_d), 0u));
    setChildDynamicParam<0x0332b804u, 0x0332abe8u>(child, is_time_over.ptr(),
                                                   rodataStr<0x102b1620u>("IsTimeOver"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    botw::GuestLocal<LocalStorage<8u>> terror_level;
    fieldAt<be<s32>>(terror_level.ptr(), 0x0u) = toS32(static_cast<f32>(*rawPtr(mTerrorLevel_d)));
    fieldAt<be<u32>>(terror_level.ptr(), 0x4u) = 0u;
    setChildDynamicParam<0x0332b56cu, 0x0332ab2cu>(child, terror_level.ptr(),
                                                   rodataStr<0x102b15ccu>("TerrorLevel"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    setChildDynamicParam<0x0332b6b8u, 0x0332ab80u>(child, rawPtr(mTargetVel_d),
                                                   rodataStr<0x102b1604u>("TargetVel"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    botw::GuestLocal<u8> is_need_unequip(fieldAt<u8>(rawPtr(mIsNeedUnEquipWeapon_d), 0u));
    setChildDynamicParam<0x0332b804u, 0x0332abe8u>(child, is_need_unequip.ptr(),
                                                   rodataStr<0x102b15d8u>("IsNeedUnEquipWeapon"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    setChildDynamicParam<0x0332b950u, 0x030ec3d8u>(child, rawPtr(mTerrorEmitter_d),
                                                   rodataStr<0x102b1610u>("TerrorEmitter"));

    child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    botw::GuestLocal<be<u32>> terror_layer(static_cast<u32>(*rawPtr(mTerrorLayer_d)));
    setChildDynamicParam<0x0332b56cu, 0x0332ab2cu>(child, terror_layer.ptr(),
                                                   rodataStr<0x102b15ecu>("TerrorLayer"));

    if (void* const sub = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x404u))) {
        fieldAt<u8>(sub, 0xb0u) = 1u;
    }

    if (virtualCall<u32>(this, 0x0cu, 4u) != 0u || virtualCall<u32>(this, 0x0cu, 3u) != 0u) {
        mFlags.set(Flag_Changeable);
        aiSetFinished(this);
    }

    auto* const cur = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
        aiSetFinished(this);
    }
#endif
}

void NPCTerrorAI::loadParams_() {
    getStaticParam(&mTerrorEndTime_s, "TerrorEndTime");
#if BOTW_GUEST_LAYOUT
    getDynamicParamDispatched<kGetDefaultInt, 0x0332ad9cu, 0x0332a9d8u>(this, &mTerrorLayer_d,
                                                                        "TerrorLayer");
    getDynamicParamDispatched<kGetDefaultFloat, 0x0332af2cu, 0x0332aa1cu>(this, &mTerrorLevel_d,
                                                                          "TerrorLevel");
    getDynamicParamDispatched<kGetDefaultBool, 0x0332b24cu, 0x0332aaa4u>(this, &mIsReturnFromDemo_d,
                                                                         "IsReturnFromDemo");
    getDynamicParamDispatched<kGetDefaultBool, 0x0332b24cu, 0x0332aaa4u>(this, &mIsTimeOver_d,
                                                                         "IsTimeOver");
    getDynamicParamDispatched<kGetDefaultBool, 0x0332b24cu, 0x0332aaa4u>(
        this, &mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParamDispatched<kGetDefaultVec3, 0x0332b0bcu, 0x0332aa60u>(this, &mTargetPos_d,
                                                                         "TargetPos");
    getDynamicParamDispatched<kGetDefaultVec3, 0x0332b0bcu, 0x0332aa60u>(this, &mTargetVel_d,
                                                                         "TargetVel");
    getDynamicParamDispatched<kGetDefaultBaseProcLink, 0x0332b3dcu, 0x0332aae8u>(
        this, &mTerrorEmitter_d, "TerrorEmitter");
#else
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
#endif
}

BOTW_EXPORT(0x0332939c, &NPCTerrorAI::enter_);
BOTW_EXPORT(0x033297d4, &NPCTerrorAI::calc_);
BOTW_EXPORT(0x0332a080, &NPCTerrorAI::loadParams_);

} // namespace uking::ai
