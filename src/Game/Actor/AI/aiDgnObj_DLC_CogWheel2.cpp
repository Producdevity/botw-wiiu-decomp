// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel2.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void DgnObj_DLC_CogWheel2::loadParams_() {
    getStaticParam(&mCorrectConstraint_s, "CorrectConstraint");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mRegistFromBeginning_m, "RegistFromBeginning");
    getMapUnitParam(&mJoinSystemGroup_m, "JoinSystemGroup");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

void DgnObj_DLC_CogWheel2::leave_() {
    struct CogSub4CView {
        BOTW_PAD(0x0, 0x24);
        be<u16> mFlags24{};
    };
    BOTW_CHECK_OFFSET(CogSub4CView, mFlags24, 0x24);

    struct CogSafeStringLocal {
        gptr<const char> mTop{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(CogSafeStringLocal, 0x8);

    auto* actor = rawPtr(mActor);
    if (actor == nullptr)
        return;

    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463748u>()))
        botw::abi::call<void>(0x02a19a0cu, mgr, actor);

    if (auto* sub4c = reinterpret_cast<CogSub4CView*>(rawPtr(mSub4C))) {
        if ((static_cast<u16>(sub4c->mFlags24) & 1u) != 0u)
            botw::abi::call<void>(0x03458474u, sub4c);
    }

    const char nul = *rodataStr<0x10263a00u>("");
    auto* entries = &botw::global_at<gptr<const char>, 0x104631f8u>();
    const char* sentinel = rodataStr<0x100dfab0u>("");
    for (u32 idx = 0;; ++idx) {
        botw::GuestLocal<CogSafeStringLocal> cur;
        botw::GuestLocal<CogSafeStringLocal> end;
        cur->mTop = entries[idx];
        cur->mVtable = 0x10263910u;
        end->mTop = sentinel;
        end->mVtable = 0x10263910u;

        virtualCall<void>(cur.ptr(), 0x4u, 2u);
        virtualCall<void>(cur.ptr(), 0x4u, 2u);
        virtualCall<void>(end.ptr(), 0x4u, 2u);

        const char* s1 = rawPtr(cur->mTop);
        const char* s2 = rawPtr(end->mTop);
        bool diff = false;
        if (s1 != s2) {
            for (u32 n = 0; n <= 0x80000u; ++n) {
                const char c1 = s1[n];
                const char c2 = s2[n];
                if (c1 != c2) {
                    diff = true;
                    break;
                }
                if (c1 == nul)
                    break;
            }
            if (!diff)
                break;
        } else {
            break;
        }

        if (void* body = botw::abi::call<void*>(0x037a7f44u, actor, rodataStr<0x100dfa58u>(""),
                                                rawPtr(entries[idx]))) {
            botw::abi::call<void>(0x03485f68u, body);
            break;
        }
    }

    if (static_cast<u8>(*rawPtr(mCorrectConstraint_s)) != 0u)
        botw::abi::call<void>(0x0379884cu, actor, mSub20);
}

bool DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a0u, 0x1048b9a4u, 0x100dfa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfa28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfa18u>>(type);
}

BOTW_EXPORT(0x02560280, &DgnObj_DLC_CogWheel2::leave_);
BOTW_EXPORT(0x02560414, &DgnObj_DLC_CogWheel2::loadParams_);

BOTW_EXPORT(0x02560808, &DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02560a1c, &aiHandlePendingChildChange);

} // namespace uking::ai
