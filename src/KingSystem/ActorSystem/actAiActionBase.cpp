// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/AI/aiRootAi.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"

namespace ksys::act::ai {

namespace {

// Functions that call themselves on a child action.
constexpr u32 kCopyParams = 0x030ea934u;
constexpr u32 kLeave = 0x030eaaacu;
constexpr u32 kHandleMessage = 0x030eacacu;
constexpr u32 kHandleAck = 0x030ead44u;

constexpr u32 kGetDefaultActionName = 0x0315e190u;
constexpr u32 kSendMessageToBroker = 0x03799f4cu;

constexpr u32 kRootAiFlag8 = 8;

// Byte offsets of the function pointers in the vtable.
constexpr u32 kVtOneShot = 0x54;
constexpr u32 kVtInit = 0x5c;
constexpr u32 kVtEnter = 0x64;
constexpr u32 kVtLeave = 0x74;
constexpr u32 kVtLoadParams = 0x7c;
constexpr u32 kVtHandleMessage = 0x84;
constexpr u32 kVtHandleAck = 0x8c;
constexpr u32 kVtInitChildren = 0xcc;
constexpr u32 kVtGetType = 0xdc;
constexpr u32 kVtReenter = 0xe4;
constexpr u32 kVtPostLeave = 0xec;

const res::AIProgram& getAIProgram(const ActionBase& action) {
    return *action.mActor->getParam()->getRes().mAIProgram;
}

const res::AIProgram::AIActionDef& getDef(const ActionBase& action) {
    const s32 idx = action.mDefinitionIdx;
    return getAIProgram(action).getAction(action.getActionType(), idx);
}

// The shift is done on a full register, so out-of-range flags give an empty mask.
u16 makeFlagMask(u32 flag) {
    return (flag & 0x20u) != 0 ? u16(0) : static_cast<u16>(1u << (flag & 0x1fu));
}

using ActionBaseTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1027d728u>;
using ActionTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1027d7a0u>;

[[maybe_unused]] bool
checkDerivedRuntimeTypeInfoImpl(const ActionBase*, const sead::RuntimeTypeInfo::Interface* type) {
    return sead::RuntimeTypeInfo::checkChain<ActionBaseTypeNode>(type);
}

// These only do something in debug builds.
[[maybe_unused]] bool checkMapUnitParam(const ActionBase*, const sead::SafeString*,
                                        AIDefParamType) {
    return true;
}
[[maybe_unused]] bool checkAITreeVariable(const ActionBase*, const sead::SafeString*,
                                          AIDefParamType) {
    return true;
}

template <u32 GlobalAddr> void* getDefaultGlobal() {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<void>(GlobalAddr);
#else
    static u64 storage[8]{};
    return storage;
#endif
}

[[maybe_unused]] void logMissingParamImpl(const ActionBase* self, const sead::SafeString* key) {
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0xDCu);
    botw::abi::tail_call<void>(fn, self, key);
#else
    (void)self;
    (void)key;
#endif
}

[[maybe_unused]] void reenterImpl(ActionBase* self, InlineParamPack* params) {
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x6Cu);
    botw::abi::tail_call<void>(fn, self, params, nullptr);
#else
    (void)self;
    (void)params;
#endif
}

[[maybe_unused]] bool reenterVirtualImpl(ActionBase* self, InlineParamPack* params,
                                         bool is_same_params) {
#if BOTW_GUEST_LAYOUT
    (void)params;
    if (!is_same_params) {
        u32 enter_fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x64u);
        botw::abi::call<void>(enter_fn, self, nullptr);
        self->mFlags.set(ActionBase::Flag_40);
    }
    return true;
#else
    (void)self;
    (void)params;
    (void)is_same_params;
    return true;
#endif
}

[[maybe_unused]] void getParamsImpl(ActionBase* self, ParamNameTypePairs* out) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x030ece38u, &self->mParams, out);
#else
    (void)self;
    (void)out;
#endif
}

[[maybe_unused]] void getCurrentNameImpl(const ActionBase* self, sead::BufferedSafeString* out,
                                         const ActionBase* stop_at) {
#if BOTW_GUEST_LAYOUT
    using RootTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ee4u, 0x10492520u, 0x1027d7b0u>;
    const void* type_info = RootTypeNode::get();
    bool is_root = false;
    if (self) {
        u32 rtti_fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x0Cu);
        is_root = botw::abi::call<bool>(rtti_fn, self, type_info);
    }
    if (!is_root) {
        const char* name = botw::abi::call<const char*>(0x030ea5e4u, self);
        botw::abi::call<s32>(0x030b0f34u, out, botw::guest_to_host<const char>(0x1027d7c4u), name);
    }
    if (self != stop_at && self->vcallGetCurrentChild()) {
        ActionBase* child = self->vcallGetCurrentChild();
        u32 get_name_fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0xACu);
        botw::abi::call<void>(get_name_fn, child, out, stop_at);
    }
#else
    (void)self;
    (void)out;
    (void)stop_at;
#endif
}

} // namespace

void* ParamPack::getAITreeVariablePointerImpl(const sead::SafeString& key, AIDefParamType type,
                                              bool mark_used) const {
    const u32 hash = botw::abi::call<u32>(kCalcStringHash, &key);
    for (Node* p = mParams; p; p = p->next) {
        if (static_cast<u32>(p->hash) == hash &&
            static_cast<u32>(static_cast<u16>(p->type)) == static_cast<u32>(type)) {
            if (mark_used)
                p->used = true;
            return p->data;
        }
    }
    return nullptr;
}

ActionBase* ActionBase::construct(ActionBase* self, const InitArg& arg) {
    if (!self) {
        self = botw::abi::call<ActionBase*>(0x0308e578u, 0x10u);
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1027d7d8u);
#endif
    self->mActor = arg.actor;
    ParamPack::construct(&self->mParams);
    self->mDefinitionIdx = static_cast<s16>(static_cast<s32>(arg.def_idx));
    self->mRootIdx = static_cast<s8>(static_cast<s32>(arg.root_idx));
    self->mFlags.makeAllZero();
    return self;
}

bool ActionBase::init(sead::Heap* heap, bool skip_loading_map_or_tree_params) {
    const res::AIProgram& aiprog = getAIProgram(*this);
    const ActionType type = getActionType();
    if (mDefinitionIdx >= 0) {
        const auto& def = aiprog.getAction(type, mDefinitionIdx);
        if (def.mTriggerAction != 0)
            mFlags.set(Flag_TriggerAction);
        if (def.mDynamicParamChild != 0)
            mFlags.set(Flag_DynamicParamChild);
    }

    botw::GuestLocal<AIDefSet> set;
    set->dynamic_params.num_params = 0;
    set->ai_tree_params.num_params = 0;

    const AIDefType def_type =
        getActionType() == ActionType::Action ? AIDefType::Action : AIDefType::AI;
    botw::GuestLocal<sead::SafeString> class_name(getClassName());
    AIClassDef::instance()->getDef(*class_name, set.ptr(), def_type);

    if (!callVirtual<bool>(kVtInitChildren, set.ptr(), heap))
        return false;

    if (!skip_loading_map_or_tree_params) {
        if (!mActor->getRootAi()->loadMapUnitParams(set->map_unit_params, heap))
            return false;
        if (!mActor->getRootAi()->loadAITreeParams(set->ai_tree_params, heap))
            return false;
    }

    if (set->dynamic_params.num_params > 0 && mFlags.isOff(Flag_DynamicParamChild)) {
        if (!mParams.load(mActor, set->dynamic_params, heap, AIDefInstParamKind::Dynamic))
            return false;
    }

    callVirtual<void>(kVtLoadParams);
    return callVirtual<bool>(kVtInit, heap);
}

void ActionBase::enter(InlineParamPack* params, const sead::SafeString& context) {
    if (getActionType() == ActionType::Action ||
        (getActionType() == ActionType::AI && vcallGetNumChildren() == 0)) {
        context.callAssureTermination();
        const char* context_str = context.cstr();
        mActor->onAiEnter(getName(), context_str);
    }

    mFlags.reset(Flag_Finished | Flag_Failed | Flag_Changeable);
    applyInlineParams(params);
    updateBehaviorsOnEnter();
    callVirtual<void>(kVtEnter, params);
}

void ActionBase::leave() {
    if (ActionBase* child = vcallGetCurrentChild())
        botw::abi::call<void>(kLeave, child);

    updateBehaviorsOnLeave();
    callVirtual<void>(kVtLeave);
    callVirtual<void>(kVtPostLeave);
}

bool ActionBase::takeOver(ActionBase* src, const sead::SafeString& context) {
    bool ret = false;

    if (src->mDefinitionIdx == mDefinitionIdx && src->mRootIdx == mRootIdx) {
        if (getActionType() == ActionType::Action) {
            context.callAssureTermination();
            const char* context_str = context.cstr();
            mActor->onAiEnter(getName(), context_str);
        }

        mFlags = src->mFlags;

        botw::GuestLocal<InlineParamPack> params;
        params->initialize();
        src->copyParams(params.ptr(), true);
        applyInlineParams(params.ptr());

        if (ActionBase* child = vcallGetCurrentChild())
            child->leave();
        updateBehaviorsOnEnter();
        ret = (callVirtual<u32>(kVtReenter, src, &context) & 1u) != 0;
        params->finalize();
    }

    setRootAiFlag(kRootAiFlag8);
    return ret;
}

bool ActionBase::oneShot(InlineParamPack* params) {
    applyInlineParams(params);
    return callVirtual<bool>(kVtOneShot);
}

void ActionBase::applyInlineParams(InlineParamPack* params) {
    if (params)
        params->copyToParamPack(mParams);
}

void ActionBase::copyParams(InlineParamPack* dest, bool skip_unique) const {
    const ActionBase* action = this;
    while (action->mFlags.isOff(Flag_80)) {
        action->mParams.copy(dest, skip_unique);
        if (action->mFlags.isOff(Flag_DynamicParamChild))
            return;
        action = action->vcallGetCurrentChild();
        if (!action)
            return;
    }

    const s32 num_children = action->vcallGetNumChildren();
    for (s32 i = 0; i < num_children; ++i)
        botw::abi::call<void>(kCopyParams, action->vcallGetChild(i), dest, skip_unique);
}

const sead::Buffer<u8>* ActionBase::getBehaviorIndices() const {
    if (!mActor)
        return nullptr;
    if (mDefinitionIdx >= 0)
        return &getDef(*this).mBehaviorIndices;
    if (mRootIdx != 0 || getActionType() != ActionType::AI)
        return nullptr;
    return &getAIProgram(*this).getDemoBehaviorIndices();
}

void ActionBase::updateBehaviorsOnEnter() {
    const sead::Buffer<u8>* indices = getBehaviorIndices();
    if (!indices)
        return;
    const auto count = static_cast<u32>(indices->size());
    const u8* const data = indices->mBuffer;
    RootAi* root = mActor->getRootAi();
    for (u32 i = 0; i < count; ++i)
        root->setBehavior(root->getBehaviors()[data[i]]);
}

void ActionBase::updateBehaviorsOnLeave() {
    const sead::Buffer<u8>* indices = getBehaviorIndices();
    if (!indices)
        return;
    const auto count = static_cast<u32>(indices->size());
    const u8* const data = indices->mBuffer;
    RootAi* root = mActor->getRootAi();
    for (u32 i = 0; i < count; ++i)
        root->resetBehavior(root->getBehaviors()[data[i]]);
}

bool ActionBase::handleMessage(const Message& message) {
    if (callVirtual<bool>(kVtHandleMessage, &message))
        return true;
    ActionBase* child = vcallGetCurrentChild();
    return child && botw::abi::call<bool>(kHandleMessage, child, &message);
}

bool ActionBase::handleAck(const MessageAck& ack) {
    if (callVirtual<bool>(kVtHandleAck, &ack))
        return true;
    ActionBase* child = vcallGetCurrentChild();
    return child && botw::abi::call<bool>(kHandleAck, child, &ack);
}

void ActionBase::sendMessageToBroker(const MesTransceiverId& dest, const MessageType& type,
                                     void* user_data) {
    botw::abi::tail_call<void>(kSendMessageToBroker, static_cast<Actor*>(mActor), &dest, &type,
                               user_data, true);
}

void ActionBase::setFinished() {
    mFlags.set(Flag_Finished);
    mFlags.reset(Flag_Failed);
}

void ActionBase::setFailed() {
    mFlags.set(Flag_Failed);
    mFlags.reset(Flag_Finished);
}

ActionType ActionBase::getActionType() const {
    return static_cast<ActionType>(callVirtual<u32>(kVtGetType));
}

const char* ActionBase::getName() const {
    if (mDefinitionIdx >= 0)
        return getDef(*this).mName;
    return getDefaultName();
}

const char* ActionBase::getClassName() const {
    if (mDefinitionIdx >= 0)
        return getDef(*this).mClassName;
    return getDefaultName();
}

const char* ActionBase::getDefaultName() const {
    if (mRootIdx < 0)
        return botw::global_ptr_at<const char, 0x1027d7c0u>();
    if (getActionType() == ActionType::AI)
        return getDefaultAiName(mRootIdx);
    return botw::abi::call<const char*>(kGetDefaultActionName, static_cast<s32>(mRootIdx));
}

Action* ActionBase::getCurrentAction() {
    ActionBase* action = this;
    while (ActionBase* child = action->vcallGetCurrentChild())
        action = child;

    constexpr u32 kVtCheckDerivedRuntimeTypeInfo = 0x0c;
    if (!action->callVirtual<bool>(kVtCheckDerivedRuntimeTypeInfo, ActionTypeNode::get()))
        return nullptr;
    return static_cast<Action*>(action);
}

res::GParamList* ActionBase::getGParamList() const {
    return mActor->getParam()->getRes().mGParamList;
}

void ActionBase::setRootAiFlag(u32 flag) const {
    mActor->getRootAi()->mFlags1.set(makeFlagMask(flag));
}

void ActionBase::resetRootAiFlag(u32 flag) const {
    mActor->getRootAi()->mFlags1.reset(makeFlagMask(flag));
}

bool ActionBase::isActorDeletedOrDeleting() const {
    return mActor->getRootAi()->isActorDeletedOrDeleting();
}

template <typename OutPtr>
bool ActionBase::getMapUnitParam(OutPtr* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getMapUnitParam(value, key);
}

template <typename OutPtr>
bool ActionBase::getAITreeVariable(OutPtr* value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

BOTW_EXPORT(0x030e9980, &ActionBase::construct);
BOTW_EXPORT(0x030e9a18, &ActionBase::getGParamList);
BOTW_EXPORT(0x030e9a34, &ActionBase::sendMessageToBroker);
BOTW_EXPORT(0x030e9a40, &ActionBase::setRootAiFlag);
BOTW_EXPORT(0x030e9a60, &ActionBase::resetRootAiFlag);
BOTW_EXPORT(0x030e9e60, &getDefaultGlobal<0x1054aeb0u>);
BOTW_EXPORT(0x030e9e6c, &ActionBase::getDefaultName);
BOTW_EXPORT(0x030e9efc, &ActionBase::getClassName);
BOTW_EXPORT(0x030e9fa4, &checkMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x030e9fac,
                     bool (ActionBase::*)(sead::SafeString*, const sead::SafeString&) const,
                     &ActionBase::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x030ea084,
                     bool (ActionBase::*)(gptr<const sead::Vector3f>*, const sead::SafeString&)
                         const,
                     &ActionBase::getMapUnitParam);
BOTW_EXPORT_OVERLOAD(0x030ea0cc,
                     bool (ActionBase::*)(gptr<const be<bool>>*, const sead::SafeString&) const,
                     &ActionBase::getMapUnitParam);
BOTW_EXPORT(0x030ea114, &checkAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ea164,
                     bool (ActionBase::*)(gptr<be<s32>>*, const sead::SafeString&) const,
                     &ActionBase::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ea1ac,
                     bool (ActionBase::*)(gptr<be<f32>>*, const sead::SafeString&) const,
                     &ActionBase::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ea1f4,
                     bool (ActionBase::*)(gptr<sead::Vector3f>*, const sead::SafeString&) const,
                     &ActionBase::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ea23c,
                     bool (ActionBase::*)(gptr<be<bool>>*, const sead::SafeString&) const,
                     &ActionBase::getAITreeVariable);
BOTW_EXPORT_OVERLOAD(0x030ea284,
                     bool (ActionBase::*)(gptr<gptr<void>>*, const sead::SafeString&) const,
                     &ActionBase::getAITreeVariable);
BOTW_EXPORT(0x030ea2cc, &ActionBase::setFinished);
BOTW_EXPORT(0x030ea2e0, &ActionBase::setFailed);
BOTW_EXPORT(0x030ea310, &ActionBase::isActorDeletedOrDeleting);
BOTW_EXPORT(0x030ea38c, &ActionBase::init);
BOTW_EXPORT(0x030ea5e4, &ActionBase::getName);
BOTW_EXPORT(0x030ea68c, &ActionBase::applyInlineParams);
BOTW_EXPORT(0x030ea6a0, &ActionBase::getBehaviorIndices);
BOTW_EXPORT(0x030ea79c, &ActionBase::updateBehaviorsOnEnter);
BOTW_EXPORT(0x030ea83c, &ActionBase::enter);
BOTW_EXPORT(0x030ea934, &ActionBase::copyParams);
BOTW_EXPORT(0x030eaa0c, &ActionBase::updateBehaviorsOnLeave);
BOTW_EXPORT(0x030eaaac, &ActionBase::leave);
BOTW_EXPORT(0x030eab20, &ActionBase::takeOver);
BOTW_EXPORT(0x030eacac, &ActionBase::handleMessage);
BOTW_EXPORT(0x030ead44, &ActionBase::handleAck);
BOTW_EXPORT(0x030eaedc, &ActionBase::oneShot);
BOTW_EXPORT(0x030eaf24, &ActionBase::getCurrentAction);
BOTW_EXPORT(0x030eb554, &checkDerivedRuntimeTypeInfoImpl);
BOTW_EXPORT(0x030eb590, &ActionBase::destroyActionDefault);

BOTW_EXPORT(0x030e9e50, &logMissingParamImpl);
BOTW_EXPORT(0x030eb5e4, &getDefaultGlobal<0x1054ae90u>);
BOTW_EXPORT(0x030eb5f0, &getDefaultGlobal<0x1046ca38u>);
BOTW_EXPORT(0x030eb5fc, &getDefaultGlobal<0x1046ca3cu>);
BOTW_EXPORT(0x030eb608, &getDefaultGlobal<0x1054ae98u>);
BOTW_EXPORT(0x030eb614, &getDefaultGlobal<0x1046ca44u>);
BOTW_EXPORT(0x030eb620, &getDefaultGlobal<0x1054aea4u>);
BOTW_EXPORT(0x030eb62c, &getDefaultGlobal<0x1054ae80u>);
BOTW_EXPORT(0x030eb638, &getDefaultGlobal<0x1054aedcu>);
BOTW_EXPORT(0x030eb644, &getDefaultGlobal<0x1046ca40u>);

BOTW_EXPORT(0x030eb650, &ActionBase::isFailed);
BOTW_EXPORT(0x030eb65c, &ActionBase::isFinished);
BOTW_EXPORT(0x030eb668, &ActionBase::isChangeable);
BOTW_EXPORT(0x030eb674, &ActionBase::hasPreDeleteCb);
BOTW_EXPORT(0x030eb67c, &ActionBase::hasUpdateForPreDeleteCb);
BOTW_EXPORT(0x030eb684, &ActionBase::oneShot_);
BOTW_EXPORT(0x030eb68c, &ActionBase::init_);
BOTW_EXPORT(0x030eb694, &ActionBase::enter_);
BOTW_EXPORT(0x030eb698, &ActionBase::leave_);
BOTW_EXPORT(0x030eb69c, &ActionBase::loadParams_);
BOTW_EXPORT(0x030eb6a0, &ActionBase::handleMessage_);
BOTW_EXPORT(0x030eb6a8, &ActionBase::handleAck_);
BOTW_EXPORT(0x030eb6b0, &ActionBase::updateForPreDelete);
BOTW_EXPORT(0x030eb6b8, &ActionBase::onPreDelete);
BOTW_EXPORT(0x030eb6bc, &ActionBase::calc);
BOTW_EXPORT(0x030eb6c0, &ActionBase::changeChildLater);
BOTW_EXPORT(0x030eb6c8, &ActionBase::getNumChildren);
BOTW_EXPORT(0x030eb6d0, &ActionBase::initChildren);
BOTW_EXPORT(0x030eb6d8, &ActionBase::getCurrentChild);
BOTW_EXPORT(0x030ea334, &reenterVirtualImpl);
BOTW_EXPORT(0x030eaddc, &getCurrentNameImpl);
BOTW_EXPORT(0x030eaf1c, &getParamsImpl);
BOTW_EXPORT(0x020eb768, &reenterImpl);
BOTW_EXPORT(0x030eb6e0, &reenterImpl);
BOTW_EXPORT(0x0338f070, &reenterImpl);
BOTW_EXPORT(0x0350bfac, &reenterImpl);
BOTW_EXPORT(0x030eb6f4, &ActionBase::postLeave);
BOTW_EXPORT(0x030eb6f8, &ActionBase::getChild);
BOTW_EXPORT(0x030ec10c, &ParamPack::getAITreeVariablePointerImpl);

} // namespace ksys::act::ai
