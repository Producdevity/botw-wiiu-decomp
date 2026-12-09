// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {
class Heap;
}

namespace ksys::act::ai {

class Behavior {
  public:
    struct InitArg {
        gptr<Actor> actor;
        be<s32> def_idx;
    };
    BOTW_CHECK_SIZE(InitArg, 0x08);

    static constexpr u32 kGetStaticParamString = 0x030ff740u;
    static constexpr u32 kGetStaticParamInt = 0x030ff774u;
    static constexpr u32 kGetStaticParamFloat = 0x030ff7a8u;
    static constexpr u32 kGetStaticParamVec3 = 0x030ff7dcu;
    static constexpr u32 kGetStaticParamBool = 0x030ff810u;

    template <typename OutPtr> bool callParamLookup(OutPtr* out, u32 fn_addr, const char* key_str) {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        return botw::abi::call<bool>(fn_addr, this, out, key.ptr());
    }

    bool getStaticParam(sead::SafeString* out, const char* key) {
        return callParamLookup(out, kGetStaticParamString, key);
    }
    bool getStaticParam(gptr<const be<s32>>* out, const char* key) {
        return callParamLookup(out, kGetStaticParamInt, key);
    }
    bool getStaticParam(gptr<const be<f32>>* out, const char* key) {
        return callParamLookup(out, kGetStaticParamFloat, key);
    }
    bool getStaticParam(gptr<const sead::Vector3f>* out, const char* key) {
        return callParamLookup(out, kGetStaticParamVec3, key);
    }
    bool getStaticParam(gptr<const be<bool>>* out, const char* key) {
        return callParamLookup(out, kGetStaticParamBool, key);
    }

    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kBehaviorCtor = 0x030ff6a0u;

    template <typename T, u32 VtableAddr, u32 ZeroSize = 0>
    static T* constructBehavior(T* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
        if (!self)
            self = botw::abi::call<T*>(kOperatorNew, static_cast<u32>(sizeof(T)));
        if (self) {
            botw::abi::call<void>(kBehaviorCtor, self, arg);
            self->mVtable = gptr<const void>::from_raw(VtableAddr);
            if constexpr (ZeroSize > 0) {
                auto* bytes = reinterpret_cast<u8*>(self) + sizeof(Behavior);
                for (u32 i = 0; i < ZeroSize; ++i)
                    bytes[i] = 0;
            }
        }
        return self;
#else
        (void)arg;
        return self;
#endif
    }

    static void destroyBehaviorDefault(Behavior* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
        if (!self)
            return;
        if ((flags & 1u) != 0u)
            botw::abi::tail_call<void>(kOperatorDelete, self);
#else
        (void)self;
        (void)flags;
#endif
    }

    bool hasPreDeleteCb() { return false; }
    bool hasUpdateForPreDeleteCb() { return false; }
    bool init_(sead::Heap*) { return true; }
    void calc() {}
    void enter() {}
    void leave() {}
    void loadParams() {}
    void onChangeChild() {}
    bool updateForPreDelete() { return true; }
    void onPreDelete() {}

    gptr<Actor> mActor;
    be<u16> mDefIdx;
    u8 _06;
    u8 _07;
    gptr<void> _08;
    gptr<void> _0c;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(Behavior, 0x14);
BOTW_CHECK_OFFSET(Behavior, mDefIdx, 0x04);
BOTW_CHECK_OFFSET(Behavior, mVtable, 0x10);

} // namespace ksys::act::ai
