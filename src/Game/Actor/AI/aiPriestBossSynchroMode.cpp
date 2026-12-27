#include "Game/Actor/AI/aiPriestBossSynchroMode.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

class SynchroChildNames {
  public:
    static constexpr u32 kNum = 6;

    static const char* get(u32 index) {
        if (botw::global_at<be<u32>, kNamesGuard>() == 0u) {
            botw::global_at<gptr<gptr<const char>>, kNames>() = nullptr;
            botw::global_at<be<u32>, kNamesGuard>() = 1u;
        }
        if (index >= kNum)
            return nullptr;
        if (botw::global_at<gptr<gptr<const char>>, kNames>() == nullptr)
            init();
        return rawPtr(botw::global_at<gptr<gptr<const char>>, kNames>()[index]);
    }

  private:
    static constexpr u32 kText = 0x10143764u;
    static constexpr s32 kTextSize = 63;
    static constexpr u32 kTextBuffer = 0x1048d550u;
    static constexpr u32 kTextBufferGuard = 0x1048d5a4u;
    static constexpr u32 kTextBufferDestructor = 0x10463348u;
    static constexpr u32 kNameArray = 0x1048d5a8u;
    static constexpr u32 kNames = 0x1048d5a0u;
    static constexpr u32 kNamesGuard = 0x1048d59cu;

    static void init() {
        auto* lock = botw::abi::call<void*>(0x030ac724u);
        botw::abi::call<void>(0x030bb668u, lock);
        if (botw::global_at<gptr<gptr<const char>>, kNames>() == nullptr) {
            auto* text = botw::global_ptr_at<sead::FixedSafeString<kTextSize>, kTextBuffer>();
            if (botw::global_at<be<u32>, kTextBufferGuard>() == 0u) {
                botw::global_at<be<u32>, kTextBufferGuard>() = 1u;
                botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(kText));
                new (text) sead::FixedSafeString<kTextSize>(*src, 0x1014372cu);
                botw::abi::call<void>(0x0420ce6cu,
                                      botw::global_ptr_at<u8, kTextBufferDestructor>());
            }
            if (text->calcLength() == kTextSize - 1) {
                text->callAssureTermination();
                botw::abi::call<void>(0x030ac648u, botw::global_ptr_at<u8, kNameArray>(),
                                      text->cstr(), kNum);
            }
            botw::global_at<gptr<gptr<const char>>, kNames>() =
                botw::global_ptr_at<gptr<const char>, kNameArray>();
        }
        botw::abi::call<void>(0x030bb69cu, lock);
    }
};

} // namespace

bool PriestBossSynchroMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossSynchroMode::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    void* owner = botw::abi::call<void*>(0x027fe888u, this);
    if (owner == nullptr) {
        botw::abi::call<bool>(0x037b7e9cu, this, 4u, 0u);
        mState = 4u;
        *rawPtr(mBoolVar_a) = 0u;
        return;
    }

    const u32 phase = botw::abi::call<u32>(0x02b48ed0u, owner);
    const u32 sub_mode = botw::abi::call<u32>(0x02b48e7cu, owner);
    const u32 child_idx = botw::abi::call<u32>(0x02840cbcu, this, phase, sub_mode);
    *rawPtr(mAttackType_a) = (child_idx == 0u) ? 0 : ((child_idx == 4u) ? -1 : 1);

    const char* child_name = SynchroChildNames::get(child_idx);
    botw::abi::call<bool>(0x037b8284u, this, child_name, nullptr);
    mState = child_idx;

    const u32 mode_arg = botw::abi::call<u32>(0x02b482e0u, owner, rawPtr(mActor));
    const u32 has_flag = botw::abi::call<u32>(0x02b48700u, owner, mode_arg);
    auto* av = actorState(rawPtr(mActor));
    const u32 flags = av->mActorFlags2;
    av->mActorFlags2 = (has_flag == 0u) ? (flags & ~0x20u) : (flags | 0x20u);
    *rawPtr(mBoolVar_a) = 0u;
}

void PriestBossSynchroMode::calc_() {
    auto* child = vcallGetCurrentChild();
    void* owner = botw::abi::call<void*>(0x027fe888u, this);
    if (child == nullptr || owner == nullptr)
        return;

    if (static_cast<u32>(mState) != 4u && (fieldAt<be<u32>>(owner, 0x64u) & 0x800u) != 0u) {
        const char* child_name = SynchroChildNames::get(4u);
        botw::abi::call<bool>(0x037b8284u, this, child_name, nullptr);
        mState = 4u;
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        botw::abi::call<void>(0x027fea34u, this);
        return;
    }

    if ((fieldAt<be<u32>>(owner, 0x64u) & 0x800u) != 0u)
        return;

    const u32 mode_arg = botw::abi::call<u32>(0x02b482e0u, owner, rawPtr(mActor));
    const u32 mode = botw::abi::call<u32>(0x02b48f1cu, owner, mode_arg);
    if (mode != 0u && mode != 7u) {
        const u32 phase = botw::abi::call<u32>(0x02b48ed0u, owner);
        const u32 sub_mode = botw::abi::call<u32>(0x02b48e7cu, owner);
        const u32 child_idx = botw::abi::call<u32>(0x02840cbcu, this, phase, sub_mode);
        *rawPtr(mAttackType_a) = (child_idx == 0u) ? 0 : ((child_idx == 4u) ? -1 : 1);

        const char* child_name = SynchroChildNames::get(child_idx);
        botw::abi::call<bool>(0x037b8284u, this, child_name, nullptr);
        mState = child_idx;
    }

    botw::abi::call<void>(0x027fea34u, this);
}

void PriestBossSynchroMode::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossSynchroMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5c0u, 0x1048d5c4u, 0x101436ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x101436dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101436ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101436bcu>>(type);
}

BOTW_EXPORT(0x02840c64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x02840cb8, &PriestBossSynchroMode::init_);
BOTW_EXPORT(0x02840d04, &PriestBossSynchroMode::enter_);
BOTW_EXPORT(0x028410d4, &PriestBossSynchroMode::calc_);
BOTW_EXPORT(0x02841728, &PriestBossSynchroMode::leave_);
BOTW_EXPORT(0x02841a04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02841a40, &aiPostLeave);
BOTW_EXPORT(0x02841a4c, &PriestBossSynchroMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
