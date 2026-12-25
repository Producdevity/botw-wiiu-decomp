// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys {

class MessageReceiver;

struct MesTransceiverId {
    void reset() {
        queue_id = 0xffffffffu;
        id = 0xffffffffu;
        receiver = nullptr;
        self_ref = nullptr;
    }

    static void destroy(MesTransceiverId* self, s32 flags);

    be<u32> queue_id;
    be<u32> id;
    gptr<MessageReceiver> receiver;
    // Points to a pointer to this object while it is registered.
    gptr<gptr<MesTransceiverId>> self_ref;
};
BOTW_CHECK_SIZE(MesTransceiverId, 0x10);

namespace act::ai {

struct InlineParam {
    // Leaves everything to construct(), which the game calls through the array helpers.
    InlineParam() : ptr(nullptr) {}

    static InlineParam* construct(InlineParam* self);
    static void destroy(InlineParam* self, s32 flags);

    union {
        be<bool> b;
        be<s32> i;
        be<u32> u;
        be<f32> f;
        gptr<const char> cstr;
        gptr<void> ptr;
    };
    BaseProcLink base_proc_link;
    sead::Vector3f vec3;
    MesTransceiverId mes_transceiver_id;
    be<AIDefParamType> type;
    gptr<const char> key;
};
BOTW_CHECK_SIZE(InlineParam, 0x34);
BOTW_CHECK_OFFSET(InlineParam, base_proc_link, 0x04);
BOTW_CHECK_OFFSET(InlineParam, vec3, 0x10);
BOTW_CHECK_OFFSET(InlineParam, mes_transceiver_id, 0x1c);
BOTW_CHECK_OFFSET(InlineParam, type, 0x2c);
BOTW_CHECK_OFFSET(InlineParam, key, 0x30);

class InlineParamPack {
  public:
    static constexpr s32 kNumParamsMax = 32;
    static constexpr u32 kAddVec3 = 0x030ec7dcu;
    static constexpr u32 kAddBool = 0x030ec860u;
    static constexpr u32 kAddActor = 0x030ec8d0u;

    void initialize();
    void finalize();

    void copyToParamPack(ParamPack& pack) const {
        botw::abi::tail_call<void>(kCopyToParamPack, this, &pack);
    }

    // Returns the index of the parameter or -1.
    s32 findIndex(const sead::SafeString& name, AIDefParamType type) const;

    // A negative index appends a new parameter.
    InlineParam& getParam(s32 idx);

    void addPointer(void* value, const sead::SafeString& key, AIDefParamType type, s32 idx);
    void addInt(s32 value, const sead::SafeString& key, s32 idx);
    void addUInt(u32 value, const sead::SafeString& key, s32 idx);
    void addFloat(f32 value, const sead::SafeString& key, s32 idx);
    void addVec3(const sead::Vector3f& value, const sead::SafeString& key, s32 idx) {
        botw::abi::call<void>(kAddVec3, this, &value, &key, idx);
    }
    void addBool(bool value, const sead::SafeString& key, s32 idx) {
        botw::abi::call<void>(kAddBool, this, value, &key, idx);
    }
    void addActor(const BaseProcLink& value, const sead::SafeString& key, s32 idx) {
        botw::abi::call<void>(kAddActor, this, &value, &key, idx);
    }
    void addMesTransceiverId(const MesTransceiverId& value, const sead::SafeString& key, s32 idx);
    void acquireActor(BaseProc* proc, const sead::SafeString& key, s32 idx);

  protected:
    static constexpr u32 kCopyToParamPack = 0x030ecf44u;

    InlineParam& prepareParam(const sead::SafeString& key, s32 idx);

    InlineParam mParams[kNumParamsMax];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPack, 0x684);

} // namespace act::ai

} // namespace ksys
