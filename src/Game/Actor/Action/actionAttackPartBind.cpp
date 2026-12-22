// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAttackPartBind.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct AttackPartBindCtrlView {
    BOTW_PAD(0x00, 0x4c);
    be<s32> mASSlot{};
};
BOTW_CHECK_OFFSET(AttackPartBindCtrlView, mASSlot, 0x4c);

} // namespace

void AttackPartBind::destroy(AttackPartBind* self, u32 flags) {
    if (!self)
        return;

    void* cb1 = detail::readPtr(self, 0xa8);
    detail::writeField<u32>(self, 0xb0, 0x1001ec74u);
    if (cb1 != nullptr)
        detail::vcallAt<void>(cb1, 0x1c, 0x64, detail::fieldPtr(self, 0xa0));

    void* cb0 = detail::readPtr(self, 0x58);
    detail::writeField<u32>(self, 0x60, 0x1001ec74u);
    if (cb0 != nullptr)
        detail::vcallAt<void>(cb0, 0x1c, 0x64, detail::fieldPtr(self, 0x50));

    botw::abi::call<void>(0x024020ccu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool AttackPartBind::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048777cu, 0x10487780u, 0x1001ecccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048774cu, 0x10487750u, 0x1001ecacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487744u, 0x10487748u, 0x1001ec64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001ec54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001ec44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001ec34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001ec24u>>(type);
}

void AttackPartBind::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* ctrl = detail::vcallAt<AttackPartBindCtrlView*>(this, 0x0c, 0x104);
    if (detail::readGlobal<u32>(0x10487770u) == 0) {
        detail::writeGlobal<u32>(0x10487770u, 1u);
        detail::writeGlobal<u32>(0x10487774u, 0x1001ecbcu);
    }
    if (ctrl && detail::vcallAt<u32>(ctrl, 0x08, 0x0c, detail::globalPtr<void>(0x10487774u)) != 0) {
        ctrl->mASSlot = static_cast<s32>(*mASSlot_s);
    }
    botw::abi::call<void>(0x020f2a04u, this, params);
}

void AttackPartBind::calc_() { botw::abi::tail_call<void>(0x020f2a8cu, this); }
void AttackPartBind::leave_() { botw::abi::tail_call<void>(0x020f2adcu, this); }

void AttackPartBind::loadParams_() {
    botw::abi::call<void>(0x020f2b3cu, this);
    getStaticParam(&mASSlot_s, "ASSlot");
}

BOTW_EXPORT(0x020f38d0, &AttackPartBind::destroy);
BOTW_EXPORT(0x020f399c, &AttackPartBind::enter_);
BOTW_EXPORT(0x020f3a64, &AttackPartBind::loadParams_);
BOTW_EXPORT(0x020f3a5c, &AttackPartBind::calc_);
BOTW_EXPORT(0x020f3a60, &AttackPartBind::leave_);
BOTW_EXPORT(0x020f3e08, &AttackPartBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
