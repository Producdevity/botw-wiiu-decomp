// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTwiceJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerTwiceJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490094u, 0x10491138u, 0x101dbb50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101dbb40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dbb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dbb20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dbb10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dbb00u>>(type);
}

void PlayerTwiceJump::calc_() {
    botw::abi::call<void>(0x02d88658u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02c8d250u, this);
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        void* actor = detail::ptrOf(mActor);
        auto* str2 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, actor, 0u);
        auto* str1 = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
        bool equal = false;
        if (str1 && str2) {
            str1->callAssureTermination();
            str1->callAssureTermination();
            const char* s1 = str1->cstr();
            str2->callAssureTermination();
            const char* s2 = str2->cstr();
            equal = (s1 == s2);
            if (!equal) {
                const u8 nul = detail::readGlobal<u8>(0x10263a00u);
                for (u32 i = 0; i < 0x80001u; ++i) {
                    const u8 a = static_cast<u8>(s1[i]);
                    const u8 b = static_cast<u8>(s2[i]);
                    if (a != b)
                        break;
                    if (a == nul) {
                        equal = true;
                        break;
                    }
                }
            }
        }
        if (equal) {
            if ((detail::readField<u32>(actor, 0x83c) & 8u) == 0u) {
                detail::setFinished(this);
                return;
            }
        }
        if (botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor)) != 0u) {
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
        }
    }
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerTwiceJump::loadParams_() {
    botw::abi::call<void>(0x02c8d6c4u, this);
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

bool PlayerTwiceJump::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02ced614, &PlayerTwiceJump::isFinished);
BOTW_EXPORT(0x02ced6f4, &PlayerTwiceJump::calc_);
BOTW_EXPORT(0x02ced874, &PlayerTwiceJump::loadParams_);
BOTW_EXPORT(0x02cedb80, &PlayerTwiceJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cedd00, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ced5a8, &constructActionWithPad<PlayerTwiceJump, 0x101dbb88u, 0x02c8cc68u, 0x10u>);

} // namespace uking::action
