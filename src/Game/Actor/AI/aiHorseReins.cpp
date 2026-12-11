// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseReins.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::act {

namespace detail = uking::action::detail;

namespace {
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kAiCtor = 0x037b7cf0u;
constexpr u32 kAiDtor = 0x037b7d90u;
constexpr u32 kAiChangeChildByName = 0x037b8284u;
constexpr u32 kAiChangeChildByIdx = 0x037b7e9cu;
constexpr u32 kAiLeaveChild = 0x037b7cd4u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kHorseReinsVtable = 0x10110468u;
#endif
constexpr u32 kDefaultChildName = 0x10110460u;
} // namespace

HorseReins* HorseReins::construct(HorseReins* self, const InitArg& arg) {
    if (!self) {
        self = botw::abi::call<HorseReins*>(kOperatorNew, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, &arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(kHorseReinsVtable);
#endif
    return self;
}

void HorseReins::destroy(ksys::act::ai::ActionBase* self, u32 flags) {
    ksys::act::ai::ActionBase::destroyBaseDefault<kAiDtor>(self, flags);
}

void HorseReins::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(kAiChangeChildByName, this, detail::globalPtr(kDefaultChildName),
                               0u);
}

void HorseReins::handlePendingChildChange_() {
    botw::abi::tail_call<void>(kAiChangeChildByIdx, this,
                               static_cast<u32>(static_cast<u16>(mPendingChildIdx)), 0u);
}

ksys::act::ai::ActionBase* HorseReins::getChild(s32 idx) const {
    return ksys::act::ai::Ai::getChild(idx);
}

void HorseReins::postLeave() {
    botw::abi::tail_call<void>(kAiLeaveChild, this, static_cast<u32>(kInvalidIdx));
}

bool HorseReins::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5d4u, 0x1048c5d8u, 0x10110450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110430u>>(type);
}

BOTW_EXPORT(0x026bd4dc, &HorseReins::construct);
BOTW_EXPORT(0x026bd540, &HorseReins::enter_);
BOTW_EXPORT(0x026bd5a8, &HorseReins::handlePendingChildChange_);
BOTW_EXPORT(0x026bd5bc, &HorseReins::getChild);
BOTW_EXPORT(0x026bd5e4, &HorseReins::postLeave);
BOTW_EXPORT(0x026bd5f0, &HorseReins::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026bd6ac, &HorseReins::destroy);

} // namespace uking::act
