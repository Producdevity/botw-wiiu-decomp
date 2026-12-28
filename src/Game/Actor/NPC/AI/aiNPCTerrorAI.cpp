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
    botw::GuestLocal<sead::SafeString> terror_as_str(rodataStr<0x102b1514u>("Terror"));
    cur_as_str->callAssureTermination();
    if (cur_as_str->isEqual(*terror_as_str)) {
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
        pack->addInt(static_cast<s32>(terror_level), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b152cu>("IsNeedUnEquipWeapon"));
        const u32 val = static_cast<u32>(fieldAt<u8>(rawPtr(mIsNeedUnEquipWeapon_d), 0u));
        botw::abi::call<void>(0x030ec860u, pack, val, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x102b1558u>("IsSameAS"));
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
        pack->addInt(static_cast<s32>(*rawPtr(mTerrorLayer_d)), *key, -1);
    }

    mTerrorState = terror_level;
    switch (terror_level) {
    case 1u:
        aiChangeChildRaw(this, rodataStr<0x102b15acu>(""), pack);
        break;
    case 2u:
        aiChangeChildRaw(this, rodataStr<0x102b1504u>(""), pack);
        break;
    case 3u:
        aiChangeChildRaw(this, rodataStr<0x102b1580u>(""), pack);
        break;
    case 4u:
        aiChangeChildRaw(this, rodataStr<0x102b150cu>(""), pack);
        break;
    case 5u:
        aiChangeChildRaw(this, rodataStr<0x102b15bcu>(""), pack);
        break;
    default:
        aiChangeChildRaw(this, rodataStr<0x102b15acu>(""), pack);
        setFailed();
        break;
    }

    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x0332acd8u, 0u, 0u);
#endif
}

void NPCTerrorAI::loadParams_() {
    getStaticParam(&mTerrorEndTime_s, "TerrorEndTime");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

BOTW_EXPORT(0x0332939c, &NPCTerrorAI::enter_);
BOTW_EXPORT(0x0332a080, &NPCTerrorAI::loadParams_);

} // namespace uking::ai
