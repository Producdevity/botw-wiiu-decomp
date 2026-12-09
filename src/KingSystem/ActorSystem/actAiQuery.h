// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadRuntimeTypeInfo.h"
#include "prim/seadSafeString.h"

namespace evfl {
class ParamAccessor;
struct QueryArg;
} // namespace evfl

namespace sead {
class Heap;
}

namespace ksys::act::ai {

class Query {
  public:
    struct InitArg {
        gptr<Actor> actor;
        be<s32> def_idx;
    };
    BOTW_CHECK_SIZE(InitArg, 0x08);

    static constexpr u32 kGetDynamicParamString = 0x0314b1c8u;
    static constexpr u32 kGetDynamicParamInt = 0x0314b24cu;
    static constexpr u32 kGetDynamicParamFloat = 0x0314b2c0u;
    static constexpr u32 kGetDynamicParamBool = 0x0314b334u;
    static constexpr u32 kLoadString = 0x0314b3a8u;
    static constexpr u32 kLoadInt = 0x0314b498u;
    static constexpr u32 kLoadFloat = 0x0314b5a0u;
    static constexpr u32 kLoadBool = 0x0314b6a8u;
    static constexpr u32 kGetStaticParam = 0x0314b7b0u;
    static constexpr u32 kGetAITreeVarString = 0x0314b7f8u;
    static constexpr u32 kGetAITreeVarPtr = 0x0314b840u;

    bool hasPreDeleteCb() { return false; }
    bool hasUpdateForPreDeleteCb() { return false; }
    void m6() {}
    bool init_(sead::Heap*) { return true; }
    void loadParams() {}
    s32 doQuery() { return 0; }
    void loadParams(const evfl::QueryArg&) {}
    bool updateForPreDelete() { return true; }
    void onPreDelete() {}

    template <typename OutPtr>
    bool callParamLookup(OutPtr* out, u32 fn_addr, const char* key_str) const {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        return botw::abi::call<bool>(fn_addr, this, out, key.ptr());
    }

    template <typename Accessor>
    bool callLoadParam(const Accessor& accessor, u32 fn_addr, const char* key_str) {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        return botw::abi::call<bool>(fn_addr, this, &accessor, key.ptr());
    }

    bool getDynamicParam(sead::SafeString* value, const char* key) const {
        return callParamLookup(value, kGetDynamicParamString, key);
    }
    bool getDynamicParam(gptr<be<s32>>* value, const char* key) const {
        return callParamLookup(value, kGetDynamicParamInt, key);
    }
    bool getDynamicParam(gptr<be<f32>>* value, const char* key) const {
        return callParamLookup(value, kGetDynamicParamFloat, key);
    }
    bool getDynamicParam(gptr<be<bool>>* value, const char* key) const {
        return callParamLookup(value, kGetDynamicParamBool, key);
    }

    bool loadString(const evfl::ParamAccessor& accessor, const char* key) {
        return callLoadParam(accessor, kLoadString, key);
    }
    bool loadInt(const evfl::ParamAccessor& accessor, const char* key) {
        return callLoadParam(accessor, kLoadInt, key);
    }
    bool loadFloat(const evfl::ParamAccessor& accessor, const char* key) {
        return callLoadParam(accessor, kLoadFloat, key);
    }
    bool loadBool(const evfl::ParamAccessor& accessor, const char* key) {
        return callLoadParam(accessor, kLoadBool, key);
    }

    bool getStaticParam(gptr<const be<f32>>* value, const char* key) const {
        return callParamLookup(value, kGetStaticParam, key);
    }

    bool getAITreeVariable(gptr<sead::SafeString>* value, const char* key) const {
        return callParamLookup(value, kGetAITreeVarString, key);
    }
    bool getAITreeVariable(gptr<void>* value, const char* key) const {
        return callParamLookup(value, kGetAITreeVarPtr, key);
    }

    gptr<Actor> mActor;
    ParamPack mParamPack;
    be<s32> mDefIdx;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(Query, 0x10);
BOTW_CHECK_OFFSET(Query, mDefIdx, 0x08);
BOTW_CHECK_OFFSET(Query, mVtable, 0x0C);

} // namespace ksys::act::ai
