// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceAccessor.h"

namespace xlink2 {

class ResourceAccessorSLink : public ResourceAccessor {
  public:
    const char* getAssetName(const ResAssetCallTable& asset_ctb) const;
    const char* getGroupName(const ResAssetCallTable& asset_ctb) const;
    bool isFollow(const ResAssetCallTable& asset_ctb) const;
    bool isNoParamUpdate(const ResAssetCallTable& asset_ctb) const;
    bool isNoPos(const ResAssetCallTable& asset_ctb) const;
    bool isStopWhenEmitterDestroying(const ResAssetCallTable& asset_ctb) const;
    bool isUnified(const ResAssetCallTable& asset_ctb) const;
    bool isAutoOneTimeFade(const ResAssetCallTable& asset_ctb) const;
    f32 getVolume(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getVolumeTv(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getVolumeDrc(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getPitch(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getLpf(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getStopFrame(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getFadeInTime(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    s32 getFadeCurveType(const ResAssetCallTable& asset_ctb) const;
    f32 getDelay(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getDuration(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getPriority(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getDopplerFactor(const ResAssetCallTable& asset_ctb,
                         const UserInstance* user_instance) const;
    const char* getBoneName(const ResAssetCallTable& asset_ctb) const;
    const char* getDistanceParamSetName(const ResAssetCallTable& asset_ctb) const;
    f32 getOverwriteVolume(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwritePitch(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwriteLpf(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwriteStopFrame(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwriteFadeInTime(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwriteDelay(u32 idx, const UserInstance* user_instance) const;
    f32 getOverwritePriority(u32 idx, const UserInstance* user_instance) const;
    const char* getOverwriteBoneName(u32 idx) const;
    s32 getTriggerOverwriteParamId_(u32 idx) const;
    u32 getAssetBitFlag_(const ResAssetCallTable& asset_ctb) const;
};

const char* ResourceAccessorSLink::getAssetName(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueStringHelper("getAssetName", asset_ctb, 1u, 0x103c5e50u);
}

const char* ResourceAccessorSLink::getGroupName(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueStringHelper("getGroupName", asset_ctb, 2u, 0x103c5e64u);
}

bool ResourceAccessorSLink::isFollow(const ResAssetCallTable& asset_ctb) const {
    return (getAssetBitFlagVirtual(asset_ctb) & 1u) != 0u;
}

bool ResourceAccessorSLink::isNoParamUpdate(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 1u) & 1u) != 0u;
}

bool ResourceAccessorSLink::isNoPos(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 2u) & 1u) != 0u;
}

bool ResourceAccessorSLink::isStopWhenEmitterDestroying(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 3u) & 1u) != 0u;
}

bool ResourceAccessorSLink::isUnified(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 4u) & 1u) != 0u;
}

bool ResourceAccessorSLink::isAutoOneTimeFade(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 5u) & 1u) != 0u;
}

f32 ResourceAccessorSLink::getVolume(const ResAssetCallTable& asset_ctb,
                                     const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getVolume", asset_ctb, 3u, 0.0f,
                                                     user_instance);
}

f32 ResourceAccessorSLink::getVolumeTv(const ResAssetCallTable& asset_ctb,
                                       const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getVolumeTv", asset_ctb, 4u, -1.0f, user_instance);
}

f32 ResourceAccessorSLink::getVolumeDrc(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getVolumeDrc", asset_ctb, 5u, -1.0f, user_instance);
}

f32 ResourceAccessorSLink::getPitch(const ResAssetCallTable& asset_ctb,
                                    const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getPitch", asset_ctb, 6u, 1.0f,
                                                     user_instance);
}

f32 ResourceAccessorSLink::getLpf(const ResAssetCallTable& asset_ctb,
                                  const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getLpf", asset_ctb, 7u, 0.0f, user_instance);
}

f32 ResourceAccessorSLink::getStopFrame(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getStopFrame", asset_ctb, 8u, 0.0f, user_instance);
}

f32 ResourceAccessorSLink::getFadeInTime(const ResAssetCallTable& asset_ctb,
                                         const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getFadeInTime", asset_ctb, 9u, 0.0f, user_instance);
}

s32 ResourceAccessorSLink::getFadeCurveType(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueIntHelper("getFadeCurveType", asset_ctb, 10u, 0);
}

f32 ResourceAccessorSLink::getDelay(const ResAssetCallTable& asset_ctb,
                                    const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getDelay", asset_ctb, 11u, 0.0f,
                                                     user_instance);
}

f32 ResourceAccessorSLink::getDuration(const ResAssetCallTable& asset_ctb,
                                       const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getDuration", asset_ctb, 12u, 0.0f,
                                                     user_instance);
}

f32 ResourceAccessorSLink::getPriority(const ResAssetCallTable& asset_ctb,
                                       const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getPriority", asset_ctb, 13u, 0.0f, user_instance);
}

f32 ResourceAccessorSLink::getDopplerFactor(const ResAssetCallTable& asset_ctb,
                                            const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getDopplerFactor", asset_ctb, 14u, 0.0f, user_instance);
}

const char* ResourceAccessorSLink::getBoneName(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueStringHelper("getBoneName", asset_ctb, 15u, 0x103c5f28u);
}

const char*
ResourceAccessorSLink::getDistanceParamSetName(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueStringHelper("getDistanceParamSetName", asset_ctb, 16u, 0x103c5f38u);
}

f32 ResourceAccessorSLink::getOverwriteVolume(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloatWithLimit_(idx, 3u, user_instance);
}

f32 ResourceAccessorSLink::getOverwritePitch(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloatWithLimit_(idx, 6u, user_instance);
}

f32 ResourceAccessorSLink::getOverwriteLpf(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloat_(idx, 7u, user_instance);
}

f32 ResourceAccessorSLink::getOverwriteStopFrame(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloat_(idx, 8u, user_instance);
}

f32 ResourceAccessorSLink::getOverwriteFadeInTime(u32 idx,
                                                  const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloat_(idx, 9u, user_instance);
}

f32 ResourceAccessorSLink::getOverwriteDelay(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloatWithLimit_(idx, 11u, user_instance);
}

f32 ResourceAccessorSLink::getOverwritePriority(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloat_(idx, 13u, user_instance);
}

const char* ResourceAccessorSLink::getOverwriteBoneName(u32 idx) const {
    return getResOverwriteParamValueString_(idx, 15u);
}

s32 ResourceAccessorSLink::getTriggerOverwriteParamId_(u32 idx) const {
    static constexpr s32 kOverwriteParamIds[13] = {0, -1, -1, 1, 2, 3, 4, -1, 5, -1, 6, -1, 7};
    if (idx - 3u < 13u)
        return kOverwriteParamIds[idx - 3u];
    return -1;
}

u32 ResourceAccessorSLink::getAssetBitFlag_(const ResAssetCallTable& asset_ctb) const {
    return static_cast<u32>(getResParamValueIntHelper("getAssetBitFlag_", asset_ctb, 17u, 0));
}

BOTW_EXPORT(0x03b8f48c, &ResourceAccessorSLink::getAssetName);
BOTW_EXPORT(0x03b8f544, &ResourceAccessorSLink::getGroupName);
BOTW_EXPORT(0x03b8f5fc, &ResourceAccessorSLink::isFollow);
BOTW_EXPORT(0x03b8f62c, &ResourceAccessorSLink::isNoParamUpdate);
BOTW_EXPORT(0x03b8f65c, &ResourceAccessorSLink::isNoPos);
BOTW_EXPORT(0x03b8f68c, &ResourceAccessorSLink::isStopWhenEmitterDestroying);
BOTW_EXPORT(0x03b8f6bc, &ResourceAccessorSLink::isUnified);
BOTW_EXPORT(0x03b8f6ec, &ResourceAccessorSLink::isAutoOneTimeFade);
BOTW_EXPORT(0x03b8f71c, &ResourceAccessorSLink::getVolume);
BOTW_EXPORT(0x03b8f804, &ResourceAccessorSLink::getVolumeTv);
BOTW_EXPORT(0x03b8f8d0, &ResourceAccessorSLink::getVolumeDrc);
BOTW_EXPORT(0x03b8f99c, &ResourceAccessorSLink::getPitch);
BOTW_EXPORT(0x03b8fa68, &ResourceAccessorSLink::getLpf);
BOTW_EXPORT(0x03b8fb34, &ResourceAccessorSLink::getStopFrame);
BOTW_EXPORT(0x03b8fc00, &ResourceAccessorSLink::getFadeInTime);
BOTW_EXPORT(0x03b8fccc, &ResourceAccessorSLink::getFadeCurveType);
BOTW_EXPORT(0x03b8fd80, &ResourceAccessorSLink::getDelay);
BOTW_EXPORT(0x03b8fe68, &ResourceAccessorSLink::getDuration);
BOTW_EXPORT(0x03b8ff50, &ResourceAccessorSLink::getPriority);
BOTW_EXPORT(0x03b9001c, &ResourceAccessorSLink::getDopplerFactor);
BOTW_EXPORT(0x03b900e8, &ResourceAccessorSLink::getBoneName);
BOTW_EXPORT(0x03b901a0, &ResourceAccessorSLink::getDistanceParamSetName);
BOTW_EXPORT(0x03b90258, &ResourceAccessorSLink::getOverwriteVolume);
BOTW_EXPORT(0x03b9028c, &ResourceAccessorSLink::getOverwritePitch);
BOTW_EXPORT(0x03b902c0, &ResourceAccessorSLink::getOverwriteLpf);
BOTW_EXPORT(0x03b902cc, &ResourceAccessorSLink::getOverwriteStopFrame);
BOTW_EXPORT(0x03b902d8, &ResourceAccessorSLink::getOverwriteFadeInTime);
BOTW_EXPORT(0x03b902e4, &ResourceAccessorSLink::getOverwriteDelay);
BOTW_EXPORT(0x03b90318, &ResourceAccessorSLink::getOverwritePriority);
BOTW_EXPORT(0x03b90324, &ResourceAccessorSLink::getOverwriteBoneName);
BOTW_EXPORT(0x03b90570, &ResourceAccessorSLink::getAssetBitFlag_);

} // namespace xlink2
