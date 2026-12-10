// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace al {
class ByamlIter;
} // namespace al

namespace ksys::xlink {

class InfoData {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kResHandleDtor = 0x037e6024u;
    static constexpr u32 kTryGetStringByKey = 0x0396c384u;
    static constexpr u32 kTryGetFloatByKey = 0x0396c600u;
    static constexpr u32 kTryGetBoolByKey = 0x0396c6c8u;

    static void destroy(InfoData* self, s32 flags);
    sead::SafeString* getXLinkSettingPropertyTableName(sead::SafeString* out,
                                                       const al::ByamlIter* iter) const;
    sead::SafeString* getXLinkSettingFootStepProcTypeName(sead::SafeString* out,
                                                          const al::ByamlIter* iter) const;
    f32 getXLinkSettingVeloClampThreshold(const al::ByamlIter* iter) const;
    f32 getXLinkSettingVeloRollClampThreshold(const al::ByamlIter* iter) const;
    bool getXLinkSettingIsReactionTargetEnemy(const al::ByamlIter* iter) const;
    bool getXLinkSettingIsReactionTargetTinyEnemy(const al::ByamlIter* iter) const;
    bool getXLinkSettingIsReactionTargetObject(const al::ByamlIter* iter) const;
    bool getXLinkSettingIsIgnoreDamageToObject(const al::ByamlIter* iter) const;

  private:
    sead::SafeString* getSettingString(sead::SafeString* out, const al::ByamlIter* iter,
                                       u32 default_addr, u32 key_addr) const {
#if BOTW_GUEST_LAYOUT
        botw::GuestLocal<gptr<const char>> val(gptr<const char>::from_raw(default_addr));
        botw::abi::call<bool>(kTryGetStringByKey, iter, val.ptr(),
                              botw::guest_to_host<const char>(key_addr));
        gptr<const char> str = *val;
        if (!out)
            out = botw::abi::call<sead::SafeString*>(kOperatorNew, 8u);
        if (out) {
            out->mStringTop = str;
            out->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        }
        return out;
#else
        (void)iter;
        (void)default_addr;
        (void)key_addr;
        return out;
#endif
    }

    f32 getSettingFloat(const al::ByamlIter* iter, u32 default_addr, u32 key_addr) const {
#if BOTW_GUEST_LAYOUT
        botw::GuestLocal<be<f32>> val(*botw::guest_to_host<be<f32>>(default_addr));
        botw::abi::call<bool>(kTryGetFloatByKey, iter, val.ptr(),
                              botw::guest_to_host<const char>(key_addr));
        return *val;
#else
        (void)iter;
        (void)default_addr;
        (void)key_addr;
        return 0.0f;
#endif
    }

    bool getSettingBool(const al::ByamlIter* iter, u32 key_addr) const {
#if BOTW_GUEST_LAYOUT
        botw::GuestLocal<be<u8>> val(0);
        botw::abi::call<bool>(kTryGetBoolByKey, iter, val.ptr(),
                              botw::guest_to_host<const char>(key_addr));
        return static_cast<u8>(*val) != 0;
#else
        (void)iter;
        (void)key_addr;
        return false;
#endif
    }

  public:
    BOTW_PAD(0x00, 0x10);
    gptr<al::ByamlIter> mIter;
    u8 mResHandle[0x30];
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_OFFSET(InfoData, mIter, 0x10);
BOTW_CHECK_OFFSET(InfoData, mResHandle, 0x14);
BOTW_CHECK_OFFSET(InfoData, mVtable, 0x44);

void InfoData::destroy(InfoData* self, s32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10324758u);
    botw::abi::call<void>(kOperatorDelete, static_cast<al::ByamlIter*>(self->mIter));
    botw::abi::call<void>(kResHandleDtor, self->mResHandle, 2u);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)flags;
#endif
}

sead::SafeString* InfoData::getXLinkSettingPropertyTableName(sead::SafeString* out,
                                                             const al::ByamlIter* iter) const {
    return getSettingString(out, iter, 0x10324634u, 0x10324614u);
}

sead::SafeString* InfoData::getXLinkSettingFootStepProcTypeName(sead::SafeString* out,
                                                                const al::ByamlIter* iter) const {
    return getSettingString(out, iter, 0x10324640u, 0x10324648u);
}

f32 InfoData::getXLinkSettingVeloClampThreshold(const al::ByamlIter* iter) const {
    return getSettingFloat(iter, 0x1032466cu, 0x10324670u);
}

f32 InfoData::getXLinkSettingVeloRollClampThreshold(const al::ByamlIter* iter) const {
    return getSettingFloat(iter, 0x1032466cu, 0x10324690u);
}

bool InfoData::getXLinkSettingIsReactionTargetEnemy(const al::ByamlIter* iter) const {
    return getSettingBool(iter, 0x103246b4u);
}

bool InfoData::getXLinkSettingIsReactionTargetTinyEnemy(const al::ByamlIter* iter) const {
    return getSettingBool(iter, 0x103246d8u);
}

bool InfoData::getXLinkSettingIsReactionTargetObject(const al::ByamlIter* iter) const {
    return getSettingBool(iter, 0x10324700u);
}

bool InfoData::getXLinkSettingIsIgnoreDamageToObject(const al::ByamlIter* iter) const {
    return getSettingBool(iter, 0x10324724u);
}

BOTW_EXPORT(0x038349ac, &InfoData::destroy);
BOTW_EXPORT(0x03834bbc, &InfoData::getXLinkSettingPropertyTableName);
BOTW_EXPORT(0x03834c3c, &InfoData::getXLinkSettingFootStepProcTypeName);
BOTW_EXPORT(0x03834cbc, &InfoData::getXLinkSettingVeloClampThreshold);
BOTW_EXPORT(0x03834cfc, &InfoData::getXLinkSettingVeloRollClampThreshold);
BOTW_EXPORT(0x03834d3c, &InfoData::getXLinkSettingIsReactionTargetEnemy);
BOTW_EXPORT(0x03834d78, &InfoData::getXLinkSettingIsReactionTargetTinyEnemy);
BOTW_EXPORT(0x03834db4, &InfoData::getXLinkSettingIsReactionTargetObject);
BOTW_EXPORT(0x03834df0, &InfoData::getXLinkSettingIsIgnoreDamageToObject);

} // namespace ksys::xlink
