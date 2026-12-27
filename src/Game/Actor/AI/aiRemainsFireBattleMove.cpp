#include "Game/Actor/AI/aiRemainsFireBattleMove.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using RemainsFireBattleMoveTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d738u, 0x1048d73cu, 0x10148050u>;

void initMsgSub(void* base, s32 offset, u32 actor_addr, u32 msg_id, u32 vtable) {
    void* sub = detail::addOffset(base, offset);
    detail::writeField<u32>(sub, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub, 0x4, msg_id);
    detail::writeField<u8>(sub, 0x8, 0u);
    detail::writeGuestPtr(sub, 0xc, vtable);
}

} // namespace

RemainsFireBattleMove* RemainsFireBattleMove::construct(RemainsFireBattleMove* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<RemainsFireBattleMove*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10148138u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initMsgSub(self, 0x20, actor_addr, 0x08000045u, 0x101480c0u);
    initMsgSub(self, 0x30, detail::readField<u32>(self, 0x0), 0x08000040u, 0x10148088u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x40));
    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x50, 0u);
    return self;
}

bool RemainsFireBattleMove::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (dynamicCast<RemainsFireBattleMoveTypeNode>(other, 0xcu) == nullptr)
        return false;
    mFlag50 = 0u;
    botw::abi::call<void>(0x0285cb80u, this);
    return true;
}

void RemainsFireBattleMove::handlePendingChildChange_() {
    auto* child = aiGetChild(this, static_cast<u16>(mPendingChildIdx));
    botw::GuestLocal<sead::SafeString> child_name(child->getName());
    botw::GuestLocal<sead::SafeString> attack_name(sead::SafeString::fromGuestAddr(0x101480fcu));
    if (child_name->isEqual(*attack_name)) {
        botw::abi::call<void>(0x0285ce18u, this);
        return;
    }
    botw::GuestLocal<sead::SafeString> wait_name(sead::SafeString::fromGuestAddr(0x10148104u));
    if (child_name->isEqual(*wait_name)) {
        botw::abi::call<void>(0x0285cee0u, this);
        return;
    }
    botw::abi::call<void>(0x0285cca4u, this);
}

void RemainsFireBattleMove::calc_() {
    bool should_wait = false;
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1014810cu));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u &&
            botw::abi::call<u32>(0x0285d0dcu, this) != 0u) {
            should_wait = true;
        }
    }
    if (should_wait) {
        botw::abi::call<void>(0x0285cee0u, this);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    ksys::act::ai::ActionBase* child = nullptr;
    bool child_finished = false;
    if (botw::abi::call<u32>(0x0339a0d0u, actor) == 0u) {
        child = vcallGetCurrentChild();
        child_finished = child->callVirtual<u32>(0x2cu) != 0u;
    } else {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10148114u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x0285ce18u, this);
            return;
        }
        child = vcallGetCurrentChild();
        child_finished = child->callVirtual<u32>(0x2cu) != 0u;
    }

    if (child_finished || child->callVirtual<u32>(0x24u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10148114u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            botw::abi::call<void>(0x0285cca4u, this);
            void* actor_cur = detail::ptrOf(mActor);
            void* comp = detail::readPtr(actor_cur, 0x3b0);
            detail::writeField<u32>(comp, 0x10, detail::readField<u32>(comp, 0x10) & ~0x40u);
            if (static_cast<u8>(mFlag50) == 0u) {
                botw::abi::call<void>(0x0285cb80u, this);
            }
            botw::abi::call<void>(0x02957330u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x20),
                                  0u);
            return;
        }
        botw::GuestLocal<sead::SafeString> key_other(sead::SafeString::fromGuestAddr(0x1014811cu));
        botw::abi::call<u32>(kAiIsCurrentChild, this, key_other.ptr());
    }

    botw::GuestLocal<sead::SafeString> key_check(sead::SafeString::fromGuestAddr(0x10148114u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_check.ptr()) == 0u) {
        return;
    }

    ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0285cdd4u, pos.ptr(), this);
    botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x10148124u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0285d5a8u});
    cur_child->setDynamicParamImpl<0x0285d760u>(pos.ptr(), key_pos.ptr(), pmf.ptr());
}

bool RemainsFireBattleMove::handleAck_(const ksys::MessageAck& ack) {
    if (botw::abi::call<u32>(0x02b38decu, reinterpret_cast<u8*>(this) + 0x30, &ack) == 0u)
        return false;
    if (fieldAt<u8>(this, 0x38u) != 0u)
        mFlag50 = 1u;
    return true;
}

bool RemainsFireBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d738u, 0x1048d73cu, 0x10148050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148030u>>(type);
}

BOTW_EXPORT(0x0285c9a8, &RemainsFireBattleMove::construct);
BOTW_EXPORT(0x0285cd08, &RemainsFireBattleMove::reenter_);
BOTW_EXPORT(0x0285cef0, &RemainsFireBattleMove::handlePendingChildChange_);
BOTW_EXPORT(0x0285d174, &RemainsFireBattleMove::calc_);
BOTW_EXPORT(0x0285d4ec, &RemainsFireBattleMove::handleAck_);
BOTW_EXPORT(0x0285d8dc, &aiPostLeave);
BOTW_EXPORT(0x0285d940, &RemainsFireBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
