// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace al {

struct ByamlIter {
    static constexpr u32 kTryGetStringByKey = 0x0396c384u;
    static constexpr u32 kTryGetFloatByKey = 0x0396c600u;
    static constexpr u32 kTryGetBoolByKey = 0x0396c6c8u;

    bool tryGetStringByKey(gptr<const char>* out, const char* key) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<bool>(kTryGetStringByKey, this, out, botw::guest_rodata_cstr(key));
#else
        (void)out;
        (void)key;
        return false;
#endif
    }

    bool tryGetFloatByKey(be<f32>* out, const char* key) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<bool>(kTryGetFloatByKey, this, out, botw::guest_rodata_cstr(key));
#else
        (void)out;
        (void)key;
        return false;
#endif
    }

    bool tryGetBoolByKey(be<bool>* out, const char* key) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<bool>(kTryGetBoolByKey, this, out, botw::guest_rodata_cstr(key));
#else
        (void)out;
        (void)key;
        return false;
#endif
    }

    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(ByamlIter, 8);

} // namespace al

namespace ksys::snd {

class InfoData {
  public:
    static constexpr u32 kVtable = 0x102e4360u;
    static constexpr u32 kResHandleDtor = 0x037e6024u;

    sead::SafeString* getSoundSettingUserName(sead::SafeString* out,
                                              const al::ByamlIter* iter) const;
    sead::SafeString* getReactionSettingLandType(sead::SafeString* out,
                                                 const al::ByamlIter* iter) const;
    f32 getReactionSettingLandPitch(const al::ByamlIter* iter) const;
    f32 getReactionSettingLandVolume(const al::ByamlIter* iter) const;
    f32 getReactionSettingLandVelocityRatio(const al::ByamlIter* iter) const;
    sead::SafeString* getReactionSettingSlideType(sead::SafeString* out,
                                                  const al::ByamlIter* iter) const;
    sead::SafeString* getReactionSettingSlideSlideType(sead::SafeString* out,
                                                       const al::ByamlIter* iter) const;
    f32 getReactionSettingSlidePitch(const al::ByamlIter* iter) const;
    f32 getReactionSettingSlideVolume(const al::ByamlIter* iter) const;
    f32 getReactionSettingSlideVelocityRatio(const al::ByamlIter* iter) const;
    sead::SafeString* getWeaponOwnerSettingOwnerType(sead::SafeString* out,
                                                     const al::ByamlIter* iter) const;
    sead::SafeString* getEquipSoundSettingEquipMaterial(sead::SafeString* out,
                                                        const al::ByamlIter* iter) const;
    bool getMiscInDoorOcclusion(const al::ByamlIter* iter) const;
    sead::SafeString* getMiscPlantShakeType(sead::SafeString* out, const al::ByamlIter* iter) const;

    BOTW_PAD(0x00, 0x10);
    gptr<al::ByamlIter> mRootIter;
    u8 mResHandle[0x30];
    gptr<const void> mVtable;
};
BOTW_CHECK_OFFSET(InfoData, mRootIter, 0x10);
BOTW_CHECK_OFFSET(InfoData, mResHandle, 0x14);
BOTW_CHECK_OFFSET(InfoData, mVtable, 0x44);

void destroyInfoData(InfoData* self, u32 flags);

} // namespace ksys::snd
