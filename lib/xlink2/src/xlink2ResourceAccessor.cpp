// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceAccessor.h"

#include <bit>

namespace xlink2 {

#if BOTW_GUEST_LAYOUT
namespace {

static constexpr u32 kCustomParamAccessFailed = 24u;

User* getErrorUser(const ResourceAccessor* self) {
    const UserResource* res = self->mpUserResource;
    return res ? res->getUser() : nullptr;
}

} // namespace
#endif

const char* ResourceAccessor::getKeyName(const ResAssetCallTable& asset_ctb) const {
    return asset_ctb.keyName;
}

bool ResourceAccessor::isContainer(const ResAssetCallTable& asset_ctb) const {
    return (static_cast<u16>(asset_ctb.flag) & 1u) != 0u;
}

const ResContainerParam* ResourceAccessor::getContainer(const ResAssetCallTable& asset_ctb) const {
    if (isContainer(asset_ctb)) {
#if BOTW_GUEST_LAYOUT
        return botw::guest_to_host<const ResContainerParam>(
            static_cast<u32>(asset_ctb.paramStartPos));
#else
        return nullptr;
#endif
    }
    return nullptr;
}

const char* ResourceAccessor::getCustomParamValueString(u32 idx,
                                                        const ResAssetCallTable& asset_ctb) const {
    ParamDefineTable* pdt = getSystemParamDefineTable();
#if BOTW_GUEST_LAYOUT
    const char* empty_str = botw::guest_to_host<const char>(0x103c6868u);
#else
    const char* empty_str = "";
#endif
    const u32 id = pdt->getNumStandardAssetParam() + idx;
    if (id >= pdt->getNumAssetParam()) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c686cu), idx);
#endif
        return empty_str;
    }
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(kGetAssetParamType, pdt, id) != 4u) {
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c68acu), idx);
        return empty_str;
    }
    if (!botw::abi::call<bool>(kCheckAndErrorIsAsset, this, &asset_ctb,
                               botw::guest_to_host<const char>(0x103c688cu), idx))
        return empty_str;
    const ResParam* param =
        getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), id);
    if (param)
        return getResParamValueString_(*param);
    return botw::abi::call<const char*>(kGetAssetParamDefaultValueString, pdt, id);
#else
    (void)asset_ctb;
    return empty_str;
#endif
}

bool ResourceAccessor::getCustomParamValueBool(u32 idx, const ResAssetCallTable& asset_ctb) const {
    ParamDefineTable* pdt = getSystemParamDefineTable();
    const u32 id = pdt->getNumStandardAssetParam() + idx;
    if (id >= pdt->getNumAssetParam()) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c68c8u), idx);
#endif
        return false;
    }
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(kGetAssetParamType, pdt, id) != 2u) {
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c68e8u), idx);
        return false;
    }
    if (!botw::abi::call<bool>(kCheckAndErrorIsAsset, this, &asset_ctb,
                               botw::guest_to_host<const char>(0x103c6900u), idx))
        return false;
    const ResParam* param =
        getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), id);
    if (param)
        return getResParamValueInt_(*param) != 0;
    return botw::abi::call<s32>(kGetAssetParamDefaultValueInt, pdt, id) != 0;
#else
    (void)asset_ctb;
    return false;
#endif
}

f32 ResourceAccessor::getCustomParamValueFloat(u32 idx, const ResAssetCallTable& asset_ctb,
                                               const UserInstance* user_instance) const {
    ParamDefineTable* pdt = getSystemParamDefineTable();
    const u32 id = pdt->getNumStandardAssetParam() + idx;
    if (id >= pdt->getNumAssetParam()) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c69c4u), idx);
#endif
        return 0.0f;
    }
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(kGetAssetParamType, pdt, id) != 1u) {
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c69e4u), idx);
        return 0.0f;
    }
    if (!botw::abi::call<bool>(kCheckAndErrorIsAsset, this, &asset_ctb,
                               botw::guest_to_host<const char>(0x103c6a00u), idx))
        return 0.0f;
    const ResParam* param =
        getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), id);
    if (param)
        return getResParamValueFloat_(*param, user_instance);
    return botw::abi::call<f32>(kGetAssetParamDefaultValueFloat, pdt, id);
#else
    (void)asset_ctb;
    (void)user_instance;
    return 0.0f;
#endif
}

BOTW_EXPORT(0x03b979d4, &ResourceAccessor::getKeyName);
BOTW_EXPORT(0x03b979dc, &ResourceAccessor::isContainer);
BOTW_EXPORT(0x03b979e8, &ResourceAccessor::getContainer);
BOTW_EXPORT(0x03b97e94, &ResourceAccessor::getCustomParamValueString);
BOTW_EXPORT(0x03b980a4, &ResourceAccessor::getCustomParamValueBool);
BOTW_EXPORT(0x03b98d14, &ResourceAccessor::getCustomParamValueFloat);

} // namespace xlink2
