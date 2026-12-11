// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

namespace {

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
