// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceAccessor.h"

namespace xlink2 {

class ResourceAccessorELink : public ResourceAccessor {
  public:
    const char* getAssetName(const ResAssetCallTable& asset_ctb) const;
    s32 getClipType(const ResAssetCallTable& asset_ctb) const;
    bool isAutoOneTimeFade(const ResAssetCallTable& asset_ctb) const;
    s32 getForceCalc(const ResAssetCallTable& asset_ctb) const;
    s32 getMtxSetType(const ResAssetCallTable& asset_ctb) const;
    s32 getRotateSourceType(const ResAssetCallTable& asset_ctb) const;
    bool isFollow(const ResAssetCallTable& asset_ctb) const;
    bool isUseOneEmitter(const ResAssetCallTable& asset_ctb) const;
    f32 getDelay(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getDuration(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getScale(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getPositionX(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getPositionY(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getPositionZ(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getRotationX(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getRotationY(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getRotationZ(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getColorRed(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getColorGreen(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getColorBlue(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getAlpha(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getEmissionRate(const ResAssetCallTable& asset_ctb,
                        const UserInstance* user_instance) const;
    f32 getEmissionScale(const ResAssetCallTable& asset_ctb,
                         const UserInstance* user_instance) const;
    f32 getEmissionInterval(const ResAssetCallTable& asset_ctb,
                            const UserInstance* user_instance) const;
    f32 getDirectionalVel(const ResAssetCallTable& asset_ctb,
                          const UserInstance* user_instance) const;
    f32 getLifeScale(const ResAssetCallTable& asset_ctb, const UserInstance* user_instance) const;
    f32 getOverwriteDelay(u32 idx, const UserInstance* user_instance) const;
    const char* getOverwriteBoneName(u32 idx) const;
    f32 getOverwriteScale(u32 idx, const UserInstance* user_instance) const;
    s32 getTriggerOverwriteParamId_(u32 idx) const;
    u32 getAssetBitFlag_(const ResAssetCallTable& asset_ctb) const;
};

const char* ResourceAccessorELink::getAssetName(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueStringHelper("getAssetName", asset_ctb, 1u, 0x103c54b4u);
}

s32 ResourceAccessorELink::getClipType(const ResAssetCallTable& asset_ctb) const {
    if (!checkAndErrorIsAsset_(asset_ctb, "getClipType"))
        return 0;
    const ResParam* param =
        getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), 7u);
    s32 clip_type = 0;
    if (param) {
        clip_type = getResParamValueInt_(*param);
    } else {
#if BOTW_GUEST_LAYOUT
        clip_type =
            botw::abi::call<s32>(kGetAssetParamDefaultValueInt, getSystemParamDefineTable(), 7u);
#endif
    }
    if (clip_type != 0)
        return clip_type;
    return isNeedObserve(asset_ctb) ? 2 : 1;
}

bool ResourceAccessorELink::isAutoOneTimeFade(const ResAssetCallTable& asset_ctb) const {
    return (getAssetBitFlagVirtual(asset_ctb) & 1u) != 0u;
}

s32 ResourceAccessorELink::getForceCalc(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueIntHelper("getForceCalc", asset_ctb, 8u, 0);
}

s32 ResourceAccessorELink::getMtxSetType(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueIntHelper("getMtxSetType", asset_ctb, 9u, 0);
}

s32 ResourceAccessorELink::getRotateSourceType(const ResAssetCallTable& asset_ctb) const {
    return getResParamValueIntHelper("getRotateSourceType", asset_ctb, 10u, 0);
}

bool ResourceAccessorELink::isFollow(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 1u) & 1u) != 0u;
}

bool ResourceAccessorELink::isUseOneEmitter(const ResAssetCallTable& asset_ctb) const {
    return ((getAssetBitFlagVirtual(asset_ctb) >> 2u) & 1u) != 0u;
}

f32 ResourceAccessorELink::getDelay(const ResAssetCallTable& asset_ctb,
                                    const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getDelay", asset_ctb, 5u, 0.0f,
                                                     user_instance);
}

f32 ResourceAccessorELink::getDuration(const ResAssetCallTable& asset_ctb,
                                       const UserInstance* user_instance) const {
    return getResParamValueFloatWithLowerLimitHelper("getDuration", asset_ctb, 6u, 0.0f,
                                                     user_instance);
}

f32 ResourceAccessorELink::getScale(const ResAssetCallTable& asset_ctb,
                                    const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getScale", asset_ctb, 12u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getPositionX(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getPositionX", asset_ctb, 13u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getPositionY(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getPositionY", asset_ctb, 14u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getPositionZ(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getPositionZ", asset_ctb, 15u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getRotationX(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getRotationX", asset_ctb, 16u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getRotationY(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getRotationY", asset_ctb, 17u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getRotationZ(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getRotationZ", asset_ctb, 18u, 0.0f, user_instance);
}

f32 ResourceAccessorELink::getColorRed(const ResAssetCallTable& asset_ctb,
                                       const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getColorRed", asset_ctb, 19u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getColorGreen(const ResAssetCallTable& asset_ctb,
                                         const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getColorGreen", asset_ctb, 20u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getColorBlue(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getColorBlue", asset_ctb, 21u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getAlpha(const ResAssetCallTable& asset_ctb,
                                    const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getAlpha", asset_ctb, 22u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getEmissionRate(const ResAssetCallTable& asset_ctb,
                                           const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getEmissionRate", asset_ctb, 23u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getEmissionScale(const ResAssetCallTable& asset_ctb,
                                            const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getEmissionScale", asset_ctb, 24u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getEmissionInterval(const ResAssetCallTable& asset_ctb,
                                               const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getEmissionInterval", asset_ctb, 25u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getDirectionalVel(const ResAssetCallTable& asset_ctb,
                                             const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getDirectionalVel", asset_ctb, 26u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getLifeScale(const ResAssetCallTable& asset_ctb,
                                        const UserInstance* user_instance) const {
    return getResParamValueFloatHelper("getLifeScale", asset_ctb, 27u, 1.0f, user_instance);
}

f32 ResourceAccessorELink::getOverwriteDelay(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloatWithLimit_(idx, 5u, user_instance);
}

const char* ResourceAccessorELink::getOverwriteBoneName(u32 idx) const {
    return getResOverwriteParamValueString_(idx, 11u);
}

f32 ResourceAccessorELink::getOverwriteScale(u32 idx, const UserInstance* user_instance) const {
    return getResOverwriteParamValueFloat_(idx, 12u, user_instance);
}

s32 ResourceAccessorELink::getTriggerOverwriteParamId_(u32 idx) const {
    if (idx == 5u)
        return 0;
    if (idx < 11u || idx > 23u)
        return -1;
    return static_cast<s32>(idx - 10u);
}

u32 ResourceAccessorELink::getAssetBitFlag_(const ResAssetCallTable& asset_ctb) const {
    return static_cast<u32>(getResParamValueIntHelper("getAssetBitFlag_", asset_ctb, 28u, 0));
}

BOTW_EXPORT(0x03b84dcc, &ResourceAccessorELink::getAssetName);
BOTW_EXPORT(0x03b84ef8, &ResourceAccessorELink::getClipType);
BOTW_EXPORT(0x03b84ff0, &ResourceAccessorELink::isAutoOneTimeFade);
BOTW_EXPORT(0x03b85020, &ResourceAccessorELink::getForceCalc);
BOTW_EXPORT(0x03b850d0, &ResourceAccessorELink::getMtxSetType);
BOTW_EXPORT(0x03b85180, &ResourceAccessorELink::getRotateSourceType);
BOTW_EXPORT(0x03b85230, &ResourceAccessorELink::isFollow);
BOTW_EXPORT(0x03b85260, &ResourceAccessorELink::isUseOneEmitter);
BOTW_EXPORT(0x03b85290, &ResourceAccessorELink::getDelay);
BOTW_EXPORT(0x03b85378, &ResourceAccessorELink::getDuration);
BOTW_EXPORT(0x03b85460, &ResourceAccessorELink::getScale);
BOTW_EXPORT(0x03b8552c, &ResourceAccessorELink::getPositionX);
BOTW_EXPORT(0x03b855f8, &ResourceAccessorELink::getPositionY);
BOTW_EXPORT(0x03b856c4, &ResourceAccessorELink::getPositionZ);
BOTW_EXPORT(0x03b85790, &ResourceAccessorELink::getRotationX);
BOTW_EXPORT(0x03b8585c, &ResourceAccessorELink::getRotationY);
BOTW_EXPORT(0x03b85928, &ResourceAccessorELink::getRotationZ);
BOTW_EXPORT(0x03b859f4, &ResourceAccessorELink::getColorRed);
BOTW_EXPORT(0x03b85ac0, &ResourceAccessorELink::getColorGreen);
BOTW_EXPORT(0x03b85b8c, &ResourceAccessorELink::getColorBlue);
BOTW_EXPORT(0x03b85c58, &ResourceAccessorELink::getAlpha);
BOTW_EXPORT(0x03b85d24, &ResourceAccessorELink::getEmissionRate);
BOTW_EXPORT(0x03b85df0, &ResourceAccessorELink::getEmissionScale);
BOTW_EXPORT(0x03b85ebc, &ResourceAccessorELink::getEmissionInterval);
BOTW_EXPORT(0x03b85f88, &ResourceAccessorELink::getDirectionalVel);
BOTW_EXPORT(0x03b86054, &ResourceAccessorELink::getLifeScale);
BOTW_EXPORT(0x03b86120, &ResourceAccessorELink::getOverwriteDelay);
BOTW_EXPORT(0x03b86154, &ResourceAccessorELink::getOverwriteBoneName);
BOTW_EXPORT(0x03b8615c, &ResourceAccessorELink::getOverwriteScale);
BOTW_EXPORT(0x03b86670, &ResourceAccessorELink::getTriggerOverwriteParamId_);
BOTW_EXPORT(0x03b866ac, &ResourceAccessorELink::getAssetBitFlag_);

} // namespace xlink2
