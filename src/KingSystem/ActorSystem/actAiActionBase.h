// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <type_traits>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadBitFlag.h"
#include "prim/seadRuntimeTypeInfo.h"
#include "prim/seadSafeString.h"

namespace ksys {

class Message;
class MessageAck;
class MessageType;
class Rail;
struct AIDef;
struct AIDefSet;
struct MesTransceiverId;
enum class AIDefInstParamKind : s32;

namespace res {
class AIProgram;
class GParamList;
} // namespace res

namespace act {

class Actor;
class BaseProc;
class BaseProcHandle;
class BaseProcLink;

namespace ai {

class Action;
class InlineParamPack;
class ParamNameTypePairs;
struct Param;

enum class ActionType : u32 {
    AI = 0,
    Action = 1,
};

enum class AIDefParamType : s32 {
    String = 0,
    Int = 1,
    Float = 2,
    Vec3 = 3,
    Bool = 4,
    Tree = 5,
    AITreeVariablePointer = 6,
    UInt = 7,
    BaseProcLink = 8,
    MesTransceiverId = 9,
    BaseProcHandle = 10,
    Rail = 11,
    Other = 12,
};

// GHS PowerPC 32-bit pointer-to-member-function layout (8 bytes).
struct GhsPmf {
    be<s16> delta;
    be<s16> index;
    be<u32> fn_or_vptr_off;
};
BOTW_CHECK_SIZE(GhsPmf, 0x08);

class ParamPack {
  public:
    static constexpr u32 kCalcStringHash = 0x030eb970u;
    static constexpr u32 kGetAITreeVarPtr = 0x030ec10cu;
    static constexpr u32 kGetString = 0x030ec1b8u;
    static constexpr u32 kLoad = 0x030eb974u;

    struct Node {
        gptr<Node> next;
        be<u32> hash;
        gptr<const char> name;
        gptr<void> data;
        be<u16> type;
        be<bool> used;
        u8 _13;
    };
    BOTW_CHECK_SIZE(Node, 0x14);

    void* getAITreeVariablePointer(const sead::SafeString& key, AIDefParamType type,
                                   bool x = false) const {
        return botw::abi::call<void*>(kGetAITreeVarPtr, this, &key, static_cast<s32>(type), x);
    }

    void* getAITreeVariablePointerImpl(const sead::SafeString& key, AIDefParamType type,
                                       bool mark_used) const;

    template <typename T, AIDefParamType Type>
    bool getPtrGeneric(gptr<T>* value, const sead::SafeString& key) const {
        auto* ptr = static_cast<T*>(getAITreeVariablePointer(key, Type, false));
        *value = ptr;
        return ptr != nullptr;
    }

    bool getString(sead::SafeString* value, const sead::SafeString& key) const {
        return botw::abi::call<bool>(kGetString, this, value, &key);
    }

    static ParamPack* construct(ParamPack* self);

    bool load(Actor* actor, const AIDef& def, sead::Heap* heap, AIDefInstParamKind kind) {
        return botw::abi::call<bool>(kLoad, this, actor, &def, heap, kind);
    }

    void copy(InlineParamPack* dest, bool skip_unique) const;

    bool getStringImpl(sead::SafeString* value, const sead::SafeString& key) const;
    bool setString(const sead::SafeString& value, const sead::SafeString& key) const;
    bool setActor(const BaseProcLink& link, const sead::SafeString& key) const;
    bool acquireActor(BaseProc* proc, const sead::SafeString& key) const;
    bool setBaseProcHandle(BaseProcHandle* handle, const sead::SafeString& key) const;

    template <typename T, AIDefParamType Type>
    bool setAITreeVariable(const T& value, const sead::SafeString& key) const {
        auto* variable = static_cast<T*>(getAITreeVariablePointer(key, Type, true));
        if (!variable)
            return false;
        copyVariable(variable, value);
        return true;
    }

    // lfs/stfs copies go through a double register, which quiets signalling NaNs.
    static void copyVariable(be<f32>* dst, const be<f32>& src) {
        *dst = static_cast<f32>(static_cast<f64>(static_cast<f32>(src)));
    }
    static void copyVariable(sead::Vector3f* dst, const sead::Vector3f& src) {
        copyVariable(&dst->x, src.x);
        copyVariable(&dst->y, src.y);
        copyVariable(&dst->z, src.z);
    }
    static void copyVariable(be<bool>* dst, const be<bool>& src) { std::memcpy(dst, &src, 1); }

    gptr<Node> mParams;
};
BOTW_CHECK_SIZE(ParamPack, 0x04);

// Base of all BotW AIs and Actions.
// On Wii U (GHS), mVtable sits at +0x0C after the base data members.
class ActionBase {
  public:
    using TypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2118u>;

    struct InitArg {
        gptr<Actor> actor;
        be<s32> def_idx;
        be<s32> root_idx;
    };
    BOTW_CHECK_SIZE(InitArg, 0x0C);

    enum Flag : u8 {
        Flag_Finished = 0x01,
        Flag_Failed = 0x02,
        Flag_Changeable = 0x04,
        Flag_TriggerAction = 0x08,
        Flag_DynamicParamChild = 0x10,
        Flag_20 = 0x20,
        Flag_40 = 0x40,
        Flag_80 = 0x80,
    };

    // Wii U v208 static/mapunit/aitree parameter lookup addresses.
    static constexpr u32 kGetStaticParamString = 0x030e9aa8u;
    static constexpr u32 kGetStaticParamInt = 0x030e9b44u;
    static constexpr u32 kGetStaticParamFloat = 0x030e9be0u;
    static constexpr u32 kGetStaticParamVec3 = 0x030e9c7cu;
    static constexpr u32 kGetStaticParamBool = 0x030e9d18u;

    static constexpr u32 kGetMapUnitParamString = 0x030e9facu;
    static constexpr u32 kGetMapUnitParamInt = 0x030e9ff4u;
    static constexpr u32 kGetMapUnitParamFloat = 0x030ea03cu;
    static constexpr u32 kGetMapUnitParamVec3 = 0x030ea084u;
    static constexpr u32 kGetMapUnitParamBool = 0x030ea0ccu;

    static constexpr u32 kGetAITreeVarString = 0x030ea11cu;
    static constexpr u32 kGetAITreeVarInt = 0x030ea164u;
    static constexpr u32 kGetAITreeVarFloat = 0x030ea1acu;
    static constexpr u32 kGetAITreeVarVec3 = 0x030ea1f4u;
    static constexpr u32 kGetAITreeVarBool = 0x030ea23cu;
    static constexpr u32 kGetAITreeVarPtr = 0x030ea284u;

    static constexpr u32 kLogMissingParam = 0x030e9e50u;
    static constexpr u32 kGetDefaultString = 0x030eb5e4u;
    static constexpr u32 kGetDefaultInt = 0x030eb5f0u;
    static constexpr u32 kGetDefaultFloat = 0x030eb5fcu;
    static constexpr u32 kGetDefaultVec3 = 0x030eb608u;
    static constexpr u32 kGetDefaultBool = 0x030eb614u;
    static constexpr u32 kGetDefaultBaseProcLink = 0x030eb620u;
    static constexpr u32 kGetDefaultMesTransceiverId = 0x030eb62cu;
    static constexpr u32 kGetDefaultBaseProcHandle = 0x030eb638u;
    static constexpr u32 kGetDefaultRail = 0x030eb644u;
    static constexpr u32 kParamPackDtor = 0x030eb73cu;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;

    static void destroyActionDefault(ActionBase* self, u32 flags) {
        if (!self)
            return;
        botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
        if ((flags & 1u) != 0u)
            botw::abi::call<void>(kOperatorDelete, self);
    }

    template <u32 BaseDtorAddr> static void destroyBaseDefault(ActionBase* self, u32 flags) {
        if (!self)
            return;
        botw::abi::call<void>(BaseDtorAddr, self, 0u);
        if ((flags & 1u) != 0u)
            botw::abi::call<void>(kOperatorDelete, self);
    }

    // Calls the virtual function whose pointer is at the given byte offset in the vtable.
    template <typename R, typename... Args>
    R callVirtual(u32 vtable_offset, const Args&... args) const {
#if BOTW_GUEST_LAYOUT
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + vtable_offset);
        return botw::abi::call<R>(fn, this, args...);
#else
        (void)vtable_offset;
        ((void)args, ...);
        if constexpr (!std::is_void_v<R>)
            return R{};
#endif
    }

    static ActionBase* construct(ActionBase* self, const InitArg& arg);

    bool init(sead::Heap* heap, bool skip_loading_map_or_tree_params);
    void enter(InlineParamPack* params, const sead::SafeString& context);
    void leave();
    // Continues from another instance of the same action.
    bool takeOver(ActionBase* src, const sead::SafeString& context);
    bool oneShot(InlineParamPack* params);
    void applyInlineParams(InlineParamPack* params);
    void copyParams(InlineParamPack* dest, bool skip_unique) const;

    void updateBehaviorsOnEnter();
    void updateBehaviorsOnLeave();

    bool handleMessage(const Message& message);
    bool handleAck(const MessageAck& ack);
    void sendMessageToBroker(const MesTransceiverId& dest, const MessageType& type,
                             void* user_data);

    void setFinished();
    void setFailed();

    ActionType getActionType() const;
    const char* getName() const;
    const char* getClassName() const;
    const char* getDefaultName() const;
    Action* getCurrentAction();
    res::GParamList* getGParamList() const;

    void setRootAiFlag(u32 flag) const;
    void resetRootAiFlag(u32 flag) const;
    bool isActorDeletedOrDeleting() const;

    template <typename OutPtr>
    bool getMapUnitParam(OutPtr* value, const sead::SafeString& key) const;
    template <typename OutPtr>
    bool getAITreeVariable(OutPtr* value, const sead::SafeString& key) const;

    // Null if the action has no behaviors.
    const sead::Buffer<u8>* getBehaviorIndices() const;

    void logMissingParam(const sead::SafeString& key) const {
        botw::abi::call<void>(kLogMissingParam, this, &key);
    }

    s32 vcallGetNumChildren() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0xC4u);
        return botw::abi::call<s32>(fn, this);
#else
        return getNumChildren();
#endif
    }

    ActionBase* vcallGetCurrentChild() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0xD4u);
        return botw::abi::call<ActionBase*>(fn, this);
#else
        return getCurrentChild();
#endif
    }

    ActionBase* vcallGetChild(s32 idx) const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0xF4u);
        return botw::abi::call<ActionBase*>(fn, this, idx);
#else
        return getChild(idx);
#endif
    }

    static bool invokeParamPackGetter(const ParamPack* pack, void* value,
                                      const sead::SafeString* key, s16 delta, s16 idx,
                                      u32 fn_word) {
#if BOTW_GUEST_LAYOUT
        u32 base = botw::host_to_guest(pack);
        u32 obj = base + static_cast<u32>(static_cast<s32>(delta));
        u32 target = fn_word;
        if (idx >= 0) {
            u32 vptr_off = static_cast<u32>(static_cast<s32>(static_cast<s16>(fn_word & 0xFFFFu)));
            u32 vptr = *botw::guest_to_host<be<u32>>(obj + vptr_off);
            target = *botw::guest_to_host<be<u32>>(vptr + (static_cast<u32>(idx) << 3) + 4u);
        }
        return botw::abi::call<bool>(target, botw::guest_to_host<void>(obj), value, key);
#else
        (void)pack;
        (void)value;
        (void)key;
        (void)delta;
        (void)idx;
        (void)fn_word;
        return false;
#endif
    }

    // Shared implementation for all Wii U ActionBase::getDynamicParamImpl<T> instantiations.
    template <u32 SelfAddr, bool IsSafeString>
    bool getDynamicParamImpl(void* value, const sead::SafeString* key, const GhsPmf* getter,
                             const void* default_value) const {
        s16 idx = getter->index;
        u32 fn_word = getter->fn_or_vptr_off;
        s16 delta = getter->delta;
        const ActionBase* action = this;
        while (true) {
            if (action->mFlags.isOn(Flag_80)) {
                s32 count = action->vcallGetNumChildren();
                for (s32 i = 0; i < count; ++i) {
                    ActionBase* child = action->vcallGetChild(i);
                    botw::GuestLocal<GhsPmf> pmf_copy(*getter);
                    if (botw::abi::call<bool>(SelfAddr, child, value, key, pmf_copy.ptr(),
                                              default_value)) {
                        return true;
                    }
                }
                break;
            }
            if (invokeParamPackGetter(&action->mParams, value, key, delta, idx, fn_word))
                return true;
            if (action->mFlags.isOff(Flag_DynamicParamChild))
                break;
            action = action->vcallGetCurrentChild();
            if (!action)
                break;
        }
        logMissingParam(*key);
        if constexpr (IsSafeString) {
            static_cast<sead::SafeString*>(value)->assignVirtual(
                *static_cast<const sead::SafeString*>(default_value));
        } else {
            *static_cast<be<u32>*>(value) = *static_cast<const be<u32>*>(default_value);
        }
        return false;
    }

    template <AIDefParamType Type, typename T>
    bool getDynamicParamPtrRecurse(gptr<T>* value, const sead::SafeString& key,
                                   T* default_value) const {
        const ActionBase* action = this;
        while (true) {
            if (action->mFlags.isOn(Flag_80)) {
                s32 count = action->vcallGetNumChildren();
                for (s32 i = 0; i < count; ++i) {
                    ActionBase* child = action->vcallGetChild(i);
                    if (child->getDynamicParamPtrRecurse<Type>(value, key, default_value))
                        return true;
                }
                break;
            }
            if (action->mParams.getPtrGeneric<T, Type>(value, key))
                return true;
            if (action->mFlags.isOff(Flag_DynamicParamChild))
                break;
            action = action->vcallGetCurrentChild();
            if (!action)
                break;
        }
        logMissingParam(key);
        *value = default_value;
        return false;
    }

    template <AIDefParamType Type, typename T>
    bool getDynamicParamPtr(gptr<T>* value, const char* key_str, u32 default_fn) const {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        auto* default_value = botw::abi::call<T*>(default_fn);
        return getDynamicParamPtrRecurse<Type>(value, *key, default_value);
    }

    bool getDynamicParamStringRecurse(sead::SafeString* value, const sead::SafeString& key,
                                      const sead::SafeString* default_value) const {
        const ActionBase* action = this;
        while (true) {
            if (action->mFlags.isOn(Flag_80)) {
                s32 count = action->vcallGetNumChildren();
                for (s32 i = 0; i < count; ++i) {
                    ActionBase* child = action->vcallGetChild(i);
                    if (child->getDynamicParamStringRecurse(value, key, default_value))
                        return true;
                }
                break;
            }
            if (action->mParams.getString(value, key))
                return true;
            if (action->mFlags.isOff(Flag_DynamicParamChild))
                break;
            action = action->vcallGetCurrentChild();
            if (!action)
                break;
        }
        logMissingParam(key);
        value->assignVirtual(*default_value);
        return false;
    }

    bool getDynamicParam(sead::SafeString* value, const char* key_str) const {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        const auto* default_value = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        return getDynamicParamStringRecurse(value, *key, default_value);
    }

    bool getDynamicParam(gptr<be<s32>>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::Int>(value, key, kGetDefaultInt);
    }
    bool getDynamicParam(gptr<be<f32>>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::Float>(value, key, kGetDefaultFloat);
    }
    bool getDynamicParam(gptr<sead::Vector3f>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::Vec3>(value, key, kGetDefaultVec3);
    }
    bool getDynamicParam(gptr<be<bool>>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::Bool>(value, key, kGetDefaultBool);
    }
    bool getDynamicParam(gptr<BaseProcLink>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::BaseProcLink>(value, key,
                                                                kGetDefaultBaseProcLink);
    }
    bool getDynamicParam(gptr<MesTransceiverId>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::MesTransceiverId>(value, key,
                                                                    kGetDefaultMesTransceiverId);
    }
    bool getDynamicParam(gptr<gptr<BaseProcHandle>>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::BaseProcHandle>(value, key,
                                                                  kGetDefaultBaseProcHandle);
    }
    bool getDynamicParam(gptr<gptr<Rail>>* value, const char* key) const {
        return getDynamicParamPtr<AIDefParamType::Rail>(value, key, kGetDefaultRail);
    }

    bool isFailed() const { return mFlags.isOn(Flag_Failed); }
    bool isFinished() const { return mFlags.isOn(Flag_Finished); }
    bool isChangeable() const { return mFlags.isOn(Flag_Changeable); }
    bool hasPreDeleteCb() { return false; }
    bool hasUpdateForPreDeleteCb() { return false; }
    bool oneShot_() { return true; }
    bool init_(sead::Heap*) { return true; }
    void enter_(InlineParamPack*) {}
    void leave_() {}
    void loadParams_() {}
    bool handleMessage_(const Message&) { return false; }
    bool handleAck_(const MessageAck&) { return false; }
    bool updateForPreDelete() { return true; }
    void onPreDelete() {}
    void calc() {}
    ActionBase* changeChildLater(const sead::SafeString&) { return nullptr; }
    s32 getNumChildren() const { return 0; }
    bool initChildren(const AIDefSet&, sead::Heap*) { return true; }
    ActionBase* getCurrentChild() const { return nullptr; }
    void postLeave() {}
    ActionBase* getChild(s32) const { return nullptr; }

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

    bool getMapUnitParam(sead::SafeString* out, const char* key) {
        return callParamLookup(out, kGetMapUnitParamString, key);
    }
    bool getMapUnitParam(gptr<const be<s32>>* out, const char* key) {
        return callParamLookup(out, kGetMapUnitParamInt, key);
    }
    bool getMapUnitParam(gptr<const be<f32>>* out, const char* key) {
        return callParamLookup(out, kGetMapUnitParamFloat, key);
    }
    bool getMapUnitParam(gptr<const sead::Vector3f>* out, const char* key) {
        return callParamLookup(out, kGetMapUnitParamVec3, key);
    }
    bool getMapUnitParam(gptr<const be<bool>>* out, const char* key) {
        return callParamLookup(out, kGetMapUnitParamBool, key);
    }

    bool getAITreeVariable(gptr<sead::SafeString>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarString, key);
    }
    bool getAITreeVariable(gptr<be<s32>>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarInt, key);
    }
    bool getAITreeVariable(gptr<be<f32>>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarFloat, key);
    }
    bool getAITreeVariable(gptr<sead::Vector3f>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarVec3, key);
    }
    bool getAITreeVariable(gptr<be<bool>>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarBool, key);
    }
    bool getAITreeVariable(gptr<void>* out, const char* key) {
        return callParamLookup(out, kGetAITreeVarPtr, key);
    }

    gptr<Actor> mActor;
    ParamPack mParams;
    be<s16> mDefinitionIdx;
    be<s8> mRootIdx;
    sead::BitFlag8 mFlags;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(ActionBase, 0x10);
BOTW_CHECK_OFFSET(ActionBase, mDefinitionIdx, 0x08);
BOTW_CHECK_OFFSET(ActionBase, mFlags, 0x0B);
BOTW_CHECK_OFFSET(ActionBase, mVtable, 0x0C);

class Action : public ActionBase {
  public:
    using TypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2128u>;

    ActionType getType() const { return ActionType::Action; }
    void calc_() {}
};
BOTW_CHECK_SIZE(Action, 0x10);

class Ai : public ActionBase {
  public:
    using TypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102d2128u>;

    static constexpr u16 kInvalidIdx = 0xFFFFu;

    s32 getNumChildren() const { return mChildren.size(); }
    ActionType getType() const { return ActionType::AI; }
    ActionBase* getChild(s32 idx) const {
#if BOTW_GUEST_LAYOUT
        u32 u_idx = static_cast<u32>(idx);
        u32 addr = mChildren.mBuffer.raw();
        if (mChildren.isRangeValid(u_idx))
            addr += u_idx * sizeof(gptr<ActionBase>);
        return *botw::guest_to_host<gptr<ActionBase>>(addr);
#else
        return mChildren[static_cast<u32>(idx)];
#endif
    }
    void calc_() {}

    be<u16> mChildIdx;
    be<u16> mPrevChildIdx;
    be<u16> mPendingChildIdx;
    be<u16> mNewChildIdx;
    sead::Buffer<gptr<ActionBase>> mChildren;
};
BOTW_CHECK_SIZE(Ai, 0x20);
BOTW_CHECK_OFFSET(Ai, mChildren, 0x18);

} // namespace ai
} // namespace act
} // namespace ksys
