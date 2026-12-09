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

} // namespace

BOTW_EXPORT(0x037b8544, &aiGetNamesImpl);

} // namespace ksys::act::ai
