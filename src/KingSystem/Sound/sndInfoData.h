// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Utils/Byaml/Byaml.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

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
