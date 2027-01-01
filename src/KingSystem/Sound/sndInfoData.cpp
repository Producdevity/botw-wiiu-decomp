// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Sound/sndInfoData.h"

#include "utility/aglParameter.h"

namespace ksys::snd {

namespace {

sead::SafeString* getStringSetting(sead::SafeString* out, const al::ByamlIter* iter,
                                   const char* default_val, const char* key) {
    botw::GuestLocal<gptr<const char>> value(botw::guest_rodata_cstr(default_val));
    iter->tryGetStringByKey(reinterpret_cast<const char**>(value.ptr()), key);
    if (!out) {
        out = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                 static_cast<u32>(sizeof(sead::SafeString)));
        if (!out)
            return nullptr;
    }
    out->mStringTop = *value;
#if BOTW_GUEST_LAYOUT
    out->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return out;
}

f32 getFloatSetting(const al::ByamlIter* iter, f32 default_val, const char* key) {
    botw::GuestLocal<be<f32>> value(default_val);
    iter->tryGetFloatByKey(value.ptr(), key);
    return static_cast<f32>(*value);
}

} // namespace

void destroyInfoData(InfoData* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    self->mVtable = gptr<const void>::from_raw(InfoData::kVtable);
    botw::abi::call<void>(agl::utl::kOperatorDelete, self->mRootIter.get());
    botw::abi::call<void>(InfoData::kResHandleDtor, self->mResHandle, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(agl::utl::kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

sead::SafeString* InfoData::getSoundSettingUserName(sead::SafeString* out,
                                                    const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "Dummy", "SoundSettingUserName");
}

sead::SafeString* InfoData::getReactionSettingLandType(sead::SafeString* out,
                                                       const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "Auto", "ReactionSettingLandType");
}

f32 InfoData::getReactionSettingLandPitch(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingLandPitch");
}

f32 InfoData::getReactionSettingLandVolume(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingLandVolume");
}

f32 InfoData::getReactionSettingLandVelocityRatio(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingLandVelocityRatio");
}

sead::SafeString* InfoData::getReactionSettingSlideType(sead::SafeString* out,
                                                        const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "Auto", "ReactionSettingSlideType");
}

sead::SafeString* InfoData::getReactionSettingSlideSlideType(sead::SafeString* out,
                                                             const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "Drag", "ReactionSettingSlideSlideType");
}

f32 InfoData::getReactionSettingSlidePitch(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingSlidePitch");
}

f32 InfoData::getReactionSettingSlideVolume(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingSlideVolume");
}

f32 InfoData::getReactionSettingSlideVelocityRatio(const al::ByamlIter* iter) const {
    return getFloatSetting(iter, 1.0f, "ReactionSettingSlideVelocityRatio");
}

sead::SafeString* InfoData::getWeaponOwnerSettingOwnerType(sead::SafeString* out,
                                                           const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "None", "WeaponOwnerSettingOwnerType");
}

sead::SafeString* InfoData::getEquipSoundSettingEquipMaterial(sead::SafeString* out,
                                                              const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "Dummy", "EquipSoundSettingEquipMaterial");
}

bool InfoData::getMiscInDoorOcclusion(const al::ByamlIter* iter) const {
    botw::GuestLocal<be<bool>> value(true);
    iter->tryGetBoolByKey(reinterpret_cast<bool*>(value.ptr()), "MiscInDoorOcclusion");
    return static_cast<bool>(*value);
}

sead::SafeString* InfoData::getMiscPlantShakeType(sead::SafeString* out,
                                                  const al::ByamlIter* iter) const {
    return getStringSetting(out, iter, "None", "MiscPlantShakeType");
}

BOTW_EXPORT(0x035766f0, &destroyInfoData);
BOTW_EXPORT(0x03576900, &InfoData::getSoundSettingUserName);
BOTW_EXPORT(0x035769cc, &InfoData::getReactionSettingLandType);
BOTW_EXPORT(0x03576a4c, &InfoData::getReactionSettingLandPitch);
BOTW_EXPORT(0x03576a8c, &InfoData::getReactionSettingLandVolume);
BOTW_EXPORT(0x03576acc, &InfoData::getReactionSettingLandVelocityRatio);
BOTW_EXPORT(0x03576b0c, &InfoData::getReactionSettingSlideType);
BOTW_EXPORT(0x03576b8c, &InfoData::getReactionSettingSlideSlideType);
BOTW_EXPORT(0x03576c0c, &InfoData::getReactionSettingSlidePitch);
BOTW_EXPORT(0x03576c4c, &InfoData::getReactionSettingSlideVolume);
BOTW_EXPORT(0x03576c8c, &InfoData::getReactionSettingSlideVelocityRatio);
BOTW_EXPORT(0x03576ccc, &InfoData::getWeaponOwnerSettingOwnerType);
BOTW_EXPORT(0x03576d4c, &InfoData::getEquipSoundSettingEquipMaterial);
BOTW_EXPORT(0x03576dcc, &InfoData::getMiscInDoorOcclusion);
BOTW_EXPORT(0x03576e08, &InfoData::getMiscPlantShakeType);

} // namespace ksys::snd
