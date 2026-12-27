#include "Game/Actor/AI/aiStunBossReaction.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

u32 isCurrentChildU32(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

} // namespace

void StunBossReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto* life = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
    if (life != nullptr && static_cast<s32>(*life) <= 0) {
        botw::abi::call<void>(0x029047ccu, this, params);
        return;
    }

    if (void* react = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor))) {
        if (virtualCall<bool>(react, 0x1cu, 8u, 1u)) {
            botw::abi::call<void>(0x0290481cu, this, params);
            return;
        }
        const u32 kind = virtualCall<u32>(react, 0x1cu, 7u);
        if (kind == 5u || kind == 15u || kind == 17u) {
            botw::abi::call<void>(0x0290483cu, this, params);
            return;
        }
        if (kind >= 11u && kind <= 13u) {
            botw::abi::call<void>(0x0290482cu, this, params);
            return;
        }
        botw::abi::call<void>(0x0290484cu, this, params);
        return;
    }

    botw::abi::call<void>(0x0290483cu, this, params);
}

void StunBossReaction::calc_() {
    if (isCurrentChildU32(this, rodataStr<0x1016046cu>("")) != 1u) {
        const auto* life = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
        if (life != nullptr && static_cast<s32>(*life) <= 0) {
            botw::abi::call<void>(0x029047ccu, this, nullptr);
            return;
        }
    }

    bool active_reaction_child = aiIsCurrentChildRaw(this, rodataStr<0x10160474u>(""));
    if (!active_reaction_child)
        active_reaction_child = aiIsCurrentChildRaw(this, rodataStr<0x10160480u>(""));

    if (active_reaction_child) {
        if (void* react = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor))) {
            if (virtualCall<bool>(react, 0x1cu, 8u, 1u)) {
                botw::abi::call<void>(0x0290481cu, this, nullptr);
            } else {
                const u32 kind = virtualCall<u32>(react, 0x1cu, 7u);
                if (kind == 15u || kind == 17u) {
                    if (aiIsCurrentChildRaw(this, rodataStr<0x10160474u>(""))) {
                        botw::abi::call<void>(0x0290483cu, this, nullptr);
                        return;
                    }
                    if (aiIsCurrentChildRaw(this, rodataStr<0x10160480u>(""))) {
                        void* sub_react = virtualCall<void*>(react, 0x1cu, 35u);
                        if (botw::abi::call<bool>(0x02b71f60u, sub_react)) {
                            botw::abi::call<void>(0x0290483cu, this, nullptr);
                            return;
                        }
                    }
                } else if (kind == 21u || kind == 22u) {
                    botw::abi::call<void>(0x0290484cu, this, nullptr);
                    return;
                }
            }
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1016046cu>("")))
            setFinished();
    } else if (aiIsChildChangeable(child)) {
        aiIsCurrentChildRaw(this, rodataStr<0x1016046cu>(""));
    }
}

bool StunBossReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcecu, 0x1048dcf0u, 0x10160424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160404u>>(type);
}

BOTW_EXPORT(0x0290470c, (&constructAiZero<StunBossReaction, kAiCtor, 0x10160498u>));
BOTW_EXPORT(0x02904770, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290485c, &StunBossReaction::enter_);
BOTW_EXPORT(0x02904a00, &StunBossReaction::calc_);
BOTW_EXPORT(0x02904dc8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02904e04, &aiPostLeave);
BOTW_EXPORT(0x02904e10, &StunBossReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
