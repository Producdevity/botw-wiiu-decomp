// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadBitFlag.h"

namespace xlink2 {

struct ResAssetCallTable {
    BOTW_PAD(0x00, 0x18);
    be<u32> paramStartPos;
};

struct ResParam;
class UserInstance;
class UserResource;
class System;
class ParamDefineTable;

class ResourceAccessor {
  public:
    static constexpr u32 kCheckAndErrorIsAsset = 0x03b97cbcu;
    static constexpr u32 kGetResParamFromAssetParamPos = 0x03b97c28u;
    static constexpr u32 kGetResParamValueInt = 0x03b9806cu;
    static constexpr u32 kGetResParamValueFloat = 0x03b98990u;
    static constexpr u32 kGetResParamValueString = 0x03b97e5cu;
    static constexpr u32 kSystemGetParamDefineTable = 0x03b9b7b4u;
    static constexpr u32 kGetAssetParamDefaultValueInt = 0x03b97080u;
    static constexpr u32 kGetAssetParamDefaultValueFloat = 0x03b970a8u;
    static constexpr u32 kGetAssetParamDefaultValueString = 0x03b970d4u;
    static constexpr u32 kIsParamOverwritten = 0x03b99200u;
    static constexpr u32 kGetResOverwriteParamValueFloat = 0x03b99360u;
    static constexpr u32 kGetResOverwriteParamValueString = 0x03b993ccu;

    bool checkAndErrorIsAsset_(const ResAssetCallTable& asset_ctb, const char* func_name) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<bool>(kCheckAndErrorIsAsset, this, &asset_ctb,
                                     botw::guest_rodata_cstr(func_name));
#else
        (void)asset_ctb;
        (void)func_name;
        return false;
#endif
    }

    const ResParam* getResParamFromAssetParamPos(u32 param_start_pos, u32 idx) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<const ResParam*>(kGetResParamFromAssetParamPos, this,
                                                param_start_pos, idx);
#else
        (void)param_start_pos;
        (void)idx;
        return nullptr;
#endif
    }

    s32 getResParamValueInt_(const ResParam& param) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<s32>(kGetResParamValueInt, this, &param);
#else
        (void)param;
        return 0;
#endif
    }

    f32 getResParamValueFloat_(const ResParam& param, const UserInstance* user_instance) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<f32>(kGetResParamValueFloat, this, &param, user_instance);
#else
        (void)param;
        (void)user_instance;
        return 0.0f;
#endif
    }

    const char* getResParamValueString_(const ResParam& param) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<const char*>(kGetResParamValueString, this, &param);
#else
        (void)param;
        return "";
#endif
    }

    ParamDefineTable* getSystemParamDefineTable() const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<ParamDefineTable*>(kSystemGetParamDefineTable,
                                                  static_cast<System*>(mpSystem));
#else
        return nullptr;
#endif
    }

    s32 getResParamValueIntHelper(const char* func_name, const ResAssetCallTable& asset_ctb,
                                  u32 idx, s32 default_val) const {
        if (!checkAndErrorIsAsset_(asset_ctb, func_name))
            return default_val;
        const ResParam* param =
            getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), idx);
        if (param)
            return getResParamValueInt_(*param);
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<s32>(kGetAssetParamDefaultValueInt, getSystemParamDefineTable(),
                                    idx);
#else
        return default_val;
#endif
    }

    f32 getResParamValueFloatHelper(const char* func_name, const ResAssetCallTable& asset_ctb,
                                    u32 idx, f32 default_val,
                                    const UserInstance* user_instance) const {
        if (!checkAndErrorIsAsset_(asset_ctb, func_name))
            return default_val;
        const ResParam* param =
            getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), idx);
        if (param)
            return getResParamValueFloat_(*param, user_instance);
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<f32>(kGetAssetParamDefaultValueFloat, getSystemParamDefineTable(),
                                    idx);
#else
        return default_val;
#endif
    }

    f32 getResParamValueFloatWithLowerLimitHelper(const char* func_name,
                                                  const ResAssetCallTable& asset_ctb, u32 idx,
                                                  f32 default_val,
                                                  const UserInstance* user_instance) const {
        if (!checkAndErrorIsAsset_(asset_ctb, func_name))
            return default_val;
        const ResParam* param =
            getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), idx);
        f32 val = 0.0f;
        if (param) {
            val = getResParamValueFloat_(*param, user_instance);
        } else {
#if BOTW_GUEST_LAYOUT
            val = botw::abi::call<f32>(kGetAssetParamDefaultValueFloat, getSystemParamDefineTable(),
                                       idx);
#endif
        }
        return val >= 0.0f ? val : 0.0f;
    }

    const char* getResParamValueStringHelper(const char* func_name,
                                             const ResAssetCallTable& asset_ctb, u32 idx,
                                             u32 default_rodata_addr) const {
        if (!checkAndErrorIsAsset_(asset_ctb, func_name)) {
#if BOTW_GUEST_LAYOUT
            return botw::guest_to_host<const char>(default_rodata_addr);
#else
            (void)default_rodata_addr;
            return "";
#endif
        }
        const ResParam* param =
            getResParamFromAssetParamPos(static_cast<u32>(asset_ctb.paramStartPos), idx);
        if (param)
            return getResParamValueString_(*param);
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<const char*>(kGetAssetParamDefaultValueString,
                                            getSystemParamDefineTable(), idx);
#else
        return "";
#endif
    }

    u32 getAssetBitFlagVirtual(const ResAssetCallTable& asset_ctb) const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x5cu);
        return botw::abi::call<u32>(fn, this, &asset_ctb);
#else
        (void)asset_ctb;
        return 0u;
#endif
    }

    bool isParamOverwritten(u32 idx, u32 param_id) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<bool>(kIsParamOverwritten, this, idx, param_id);
#else
        (void)idx;
        (void)param_id;
        return false;
#endif
    }

    f32 getResOverwriteParamValueFloat_(u32 idx, u32 param_id,
                                        const UserInstance* user_instance) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<f32>(kGetResOverwriteParamValueFloat, this, idx, param_id,
                                    user_instance);
#else
        (void)idx;
        (void)param_id;
        (void)user_instance;
        return 0.0f;
#endif
    }

    f32 getResOverwriteParamValueFloatWithLimit_(u32 idx, u32 param_id,
                                                 const UserInstance* user_instance) const {
        f32 val = getResOverwriteParamValueFloat_(idx, param_id, user_instance);
        return val >= 0.0f ? val : 0.0f;
    }

    const char* getResOverwriteParamValueString_(u32 idx, u32 param_id) const {
#if BOTW_GUEST_LAYOUT
        return botw::abi::call<const char*>(kGetResOverwriteParamValueString, this, idx, param_id);
#else
        (void)idx;
        (void)param_id;
        return "";
#endif
    }

    gptr<ResAssetCallTable> mpCurrentAssetCallTable;
    gptr<UserResource> mpUserResource;
    gptr<System> mpSystem;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(ResourceAccessor, 0x10);

} // namespace xlink2
