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
BOTW_EXPORT(0x030eb6e0, &reenterImpl);
BOTW_EXPORT(0x030eb6f4, &ActionBase::postLeave);
BOTW_EXPORT(0x030eb6f8, &ActionBase::getChild);
BOTW_EXPORT(0x030ec10c, &ParamPack::getAITreeVariablePointerImpl);

} // namespace ksys::act::ai
