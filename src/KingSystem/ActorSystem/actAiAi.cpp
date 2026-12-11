// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadSafeString.h"

namespace ksys::act::ai {

namespace {

[[maybe_unused]] void aiGetNamesImpl(const Ai* self, sead::BufferedSafeString* out) {
    u16 idx = self->mPrevChildIdx;
    if (idx == Ai::kInvalidIdx)
        return;

    ActionBase* child = self->getChild(static_cast<s32>(idx));
    if (!child)
        return;

#if BOTW_GUEST_LAYOUT
    const char* name = botw::abi::call<const char*>(0x030ea5e4u, child);
    botw::abi::call<s32>(0x030b0f34u, out, botw::guest_to_host<const char>(0x1031b5c0u), name);

    u32 vtbl = child->mVtable.raw();
    u32 rtti_fn = *botw::guest_to_host<be<u32>>(vtbl + 0x0Cu);
    using AiTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1031b5a0u>;
    if (botw::abi::call<bool>(rtti_fn, child, AiTypeNode::get())) {
        u32 get_names_fn = *botw::guest_to_host<be<u32>>(vtbl + 0xFCu);
        botw::abi::call<void>(get_names_fn, child, out);
    }
#else
    (void)out;
#endif
}

[[maybe_unused]] bool aiIsChangeableImpl(const Ai* self) {
    ActionBase* child = self->vcallGetCurrentChild();
    if (child) {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x34u);
        return botw::abi::call<bool>(fn, child);
#else
        return child->isChangeable();
#endif
    }
    return self->isChangeable();
}

[[maybe_unused]] ActionBase* aiChangeChildLaterImpl(Ai* self, const sead::SafeString* name) {
#if BOTW_GUEST_LAYOUT
    const u32 idx = botw::abi::call<u32>(0x037b81a4u, self, name);
    if (idx == Ai::kInvalidIdx)
        return nullptr;
    if (idx == static_cast<u32>(static_cast<u16>(self->mChildIdx)))
        return self->vcallGetCurrentChild();
    self->mPendingChildIdx = static_cast<u16>(idx);
    return self->getChild(static_cast<s32>(idx));
#else
    (void)self;
    (void)name;
    return nullptr;
#endif
}

[[maybe_unused]] void aiCalcImpl(Ai* self) {
#if BOTW_GUEST_LAYOUT
    u32 calc_fn = *botw::guest_to_host<be<u32>>(self->mVtable.raw() + 0x104u);
    botw::abi::call<void>(calc_fn, self);
    botw::abi::call<void>(0x037b88e0u, self);
    if (botw::abi::call<bool>(0x037b84ecu, self))
        botw::abi::call<void>(0x037b88e0u, self);
#else
    (void)self;
#endif
}

[[maybe_unused]] void aiGetParamsImpl(Ai* self, ParamNameTypePairs* out) {
#if BOTW_GUEST_LAYOUT
    using AiTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1031b5a0u>;
    ActionBase* cur = self;
    do {
        botw::abi::call<void>(0x030eaf1cu, cur, out);
        if (cur->mFlags.isOff(ActionBase::Flag_DynamicParamChild))
            break;
        u32 rtti_fn = *botw::guest_to_host<be<u32>>(cur->mVtable.raw() + 0x0Cu);
        if (!botw::abi::call<bool>(rtti_fn, cur, AiTypeNode::get()))
            break;
        if (cur->vcallGetNumChildren() <= 0)
            break;
        cur = cur->vcallGetChild(0);
    } while (cur);
#else
    (void)self;
    (void)out;
#endif
}

[[maybe_unused]] ActionBase* aiGetCurrentChildImpl(const Ai* self) {
    const u16 idx = self->mChildIdx;
    if (idx == Ai::kInvalidIdx)
        return nullptr;
    return self->getChild(static_cast<s32>(idx));
}

[[maybe_unused]] bool aiReenterImpl(Ai* self, ActionBase* other) {
#if BOTW_GUEST_LAYOUT
    using AiTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1031b5a0u>;
    const auto* rtti = AiTypeNode::get();
    if (!other)
        return false;

    const u32 other_vtbl = other->mVtable.raw();
    const u32 rtti_fn = *botw::guest_to_host<const be<u32>>(other_vtbl + 0x0Cu);
    if (!botw::abi::call<bool>(rtti_fn, other, rtti))
        return false;

    const u32 other_def_fn = *botw::guest_to_host<const be<u32>>(other_vtbl + 0xC4u);
    const u32 self_vtbl = self->mVtable.raw();
    const u32 other_def = botw::abi::call<u32>(other_def_fn, other);
    const u32 self_def_fn = *botw::guest_to_host<const be<u32>>(self_vtbl + 0xC4u);
    const u32 self_def = botw::abi::call<u32>(self_def_fn, self);
    if (other_def != self_def)
        return false;

    auto* other_ai = static_cast<Ai*>(other);
    self->mPendingChildIdx = Ai::kInvalidIdx;
    const u32 reenter_fn = *botw::guest_to_host<const be<u32>>(self->mVtable.raw() + 0x6Cu);
    u32 ok = botw::abi::call<u32>(reenter_fn, self, other, 0u);

    if (self->mFlags.isOn(ActionBase::Flag_40)) {
        const u32 cur_fn = *botw::guest_to_host<const be<u32>>(self->mVtable.raw() + 0xD4u);
        ActionBase* cur = botw::abi::call<ActionBase*>(cur_fn, self);
        if (cur)
            botw::abi::call<void>(0x030eaaacu, cur);
        self->mFlags.reset(ActionBase::Flag_40);
    }

    self->mPrevChildIdx = other_ai->mPrevChildIdx;
    self->mChildIdx = other_ai->mChildIdx;

    if (ok != 0u) {
        const u32 other_cur_fn = *botw::guest_to_host<const be<u32>>(other->mVtable.raw() + 0xD4u);
        ActionBase* other_child = botw::abi::call<ActionBase*>(other_cur_fn, other);
        const u32 self_cur_fn = *botw::guest_to_host<const be<u32>>(self->mVtable.raw() + 0xD4u);
        ActionBase* self_child = botw::abi::call<ActionBase*>(self_cur_fn, self);
        if (other_child && self_child) {
            const u32 name_addr = botw::abi::call<u32>(0x030ea5e4u, self);
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
            ok &= botw::abi::call<u32>(0x030eab20u, self_child, other_child, name.ptr());
        }
    }
    return ok != 0u;
#else
    (void)self;
    (void)other;
    return false;
#endif
}

} // namespace

BOTW_EXPORT(0x037b7e30, &aiIsChangeableImpl);
BOTW_EXPORT(0x037b8544, &aiGetNamesImpl);
BOTW_EXPORT(0x037b8924, &aiChangeChildLaterImpl);
BOTW_EXPORT(0x037b89c4, &aiCalcImpl);
BOTW_EXPORT(0x037b8a1c, &aiGetParamsImpl);
BOTW_EXPORT(0x037b8db4, &aiGetCurrentChildImpl);
BOTW_EXPORT(0x037b8de8, &aiReenterImpl);

} // namespace ksys::act::ai
