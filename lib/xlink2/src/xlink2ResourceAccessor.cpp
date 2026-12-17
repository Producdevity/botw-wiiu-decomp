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

s32 ResourceAccessor::getCustomParamValueInt(u32 idx, const ResAssetCallTable& asset_ctb) const {
    ParamDefineTable* pdt = getSystemParamDefineTable();
    const u32 id = pdt->getNumStandardAssetParam() + idx;
    if (id >= pdt->getNumAssetParam()) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c691cu), idx);
#endif
        return 0;
    }
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<u32>(kGetAssetParamType, pdt, id) != 0u) {
        botw::abi::call<void>(kSystemAddError, static_cast<System*>(mpSystem),
                              kCustomParamAccessFailed, getErrorUser(this),
                              botw::guest_to_host<const char>(0x103c693cu), idx);
        return 0;
    }
    if (!botw::abi::call<bool>(kCheckAndErrorIsAsset, this, &asset_ctb,
                               botw::guest_to_host<const char>(0x103c6954u), idx))
        return 0;
    const ResParam* param =
        getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), id);
    if (param)
        return getResParamValueInt_(*param);
    return botw::abi::call<s32>(kGetAssetParamDefaultValueInt, pdt, id);
#else
    (void)asset_ctb;
    return 0;
#endif
}

namespace {

[[maybe_unused]] s32 getResParamValueIntImpl(const ResourceAccessor* self, const ResParam& param) {
    const UserResourceParam* user_param = self->mpUserResource->getParam();
    return static_cast<s32>(user_param->pCommonResourceParam->directValueTable[param.getValue()]);
}

[[maybe_unused]] const u8* getResRandomCallTableImpl(const ResourceAccessor* self,
                                                     const ResParam& param) {
    const UserResourceParam* user_param = self->mpUserResource->getParam();
    const u8* tbl = user_param->pCommonResourceParam->randomCallTable;
    if (!tbl)
        return nullptr;
    return tbl + param.getValue() * 8u;
}

[[maybe_unused]] f32 getResParamValueFloatImpl(const ResourceAccessor* self, const ResParam& param,
                                               const UserInstance* user_instance) {
    const u32 ref_type = param.getRefType();
#if BOTW_GUEST_LAYOUT
    auto get_random_table = [&]() -> const void* {
        return botw::abi::call<const void*>(ResourceAccessor::kGetResRandomCallTable, self, &param);
    };
    auto eval_random_pow = [&](f32 exp_val) -> f32 {
        const void* tbl = get_random_table();
        if (!tbl)
            return 0.0f;
        return botw::abi::call<f32>(ResourceAccessor::kGetRandomValuePow, self, tbl, exp_val);
    };
    auto eval_random_weight_min = [&](f32 exp_val) -> f32 {
        const void* tbl = get_random_table();
        if (!tbl)
            return 0.0f;
        return botw::abi::call<f32>(ResourceAccessor::kGetRandomValueWeightMin, self, tbl, exp_val);
    };
    auto eval_random_weight_max = [&](f32 exp_val) -> f32 {
        const void* tbl = get_random_table();
        if (!tbl)
            return 0.0f;
        return botw::abi::call<f32>(ResourceAccessor::kGetRandomValueWeightMax, self, tbl, exp_val);
    };

    switch (ref_type) {
    case 0:
        return std::bit_cast<f32>(static_cast<u32>(self->getResParamValueInt_(param)));
    case 2: {
        const UserResourceParam* user_param = self->mpUserResource->getParam();
        const u8* curve_tbl = user_param->pCommonResourceParam->curveCallTable;
        const u8* entry = curve_tbl + param.getValue() * 20u;
        if (!entry)
            return 0.0f;
        return botw::abi::call<f32>(ResourceAccessor::kGetCurveValue, self, entry, user_instance);
    }
    case 3: {
        const void* tbl = get_random_table();
        if (!tbl)
            return 0.0f;
        return botw::abi::call<f32>(ResourceAccessor::kGetRandomValue, self, tbl);
    }
    case 6:
        return eval_random_pow(2.0f);
    case 7:
        return eval_random_pow(3.0f);
    case 8:
        return eval_random_pow(4.0f);
    case 9:
        return eval_random_pow(1.5f);
    case 10:
        return eval_random_weight_min(2.0f);
    case 11:
        return eval_random_weight_min(3.0f);
    case 12:
        return eval_random_weight_min(4.0f);
    case 13:
        return eval_random_weight_min(1.5f);
    case 14:
        return eval_random_weight_max(2.0f);
    case 15:
        return eval_random_weight_max(3.0f);
    case 16:
        return eval_random_weight_max(4.0f);
    case 17:
        return eval_random_weight_max(1.5f);
    default:
        botw::abi::call<void>(ResourceAccessor::kSetError, self,
                              botw::guest_to_host<const char>(0x103c699cu), ref_type);
        return 0.0f;
    }
#else
    (void)self;
    (void)user_instance;
    (void)ref_type;
    return 0.0f;
#endif
}

} // namespace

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
BOTW_EXPORT(0x03b9806c, &getResParamValueIntImpl);
BOTW_EXPORT(0x03b980a4, &ResourceAccessor::getCustomParamValueBool);
BOTW_EXPORT(0x03b98288, &ResourceAccessor::getCustomParamValueInt);
BOTW_EXPORT(0x03b9845c, &getResRandomCallTableImpl);
BOTW_EXPORT(0x03b98990, &getResParamValueFloatImpl);
BOTW_EXPORT(0x03b98d14, &ResourceAccessor::getCustomParamValueFloat);

} // namespace xlink2
