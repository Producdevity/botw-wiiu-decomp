// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel2.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct CogSafeStringLocal {
    gptr<const char> mTop{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(CogSafeStringLocal, 0x8);

struct CogConstraintArg {
    gptr<void> mActorSub{};
    gptr<void> mBody{};
    be<u32> mField08{};
    u8 mFlag0C{};
    u8 mFlag0D{};
    u8 mPad0E[2]{};
    be<f32> mParam10{};
    u8 mFlag14{};
    u8 mPad15[3]{};
    be<u32> mMatA[12]{};
    be<u32> mMatB[12]{};
};
BOTW_CHECK_SIZE(CogConstraintArg, 0x78);

struct CogMat34 {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(CogMat34, 0x30);

using CogHingeTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486f30u, 0x10486f34u, 0x100dfa48u>;

[[maybe_unused]] bool cogEntryNotEmpty(const gptr<const char>& entry, const char* sentinel,
                                       char nul) {
    botw::GuestLocal<CogSafeStringLocal> cur;
    botw::GuestLocal<CogSafeStringLocal> end;
    cur->mTop = entry;
    cur->mVtable = 0x10263910u;
    end->mTop = sentinel;
    end->mVtable = 0x10263910u;

    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(end.ptr(), 0x4u, 2u);

    const char* s1 = rawPtr(cur->mTop);
    const char* s2 = rawPtr(end->mTop);
    if (s1 == s2)
        return false;
    for (u32 n = 0; n <= 0x80000u; ++n) {
        const char c1 = s1[n];
        const char c2 = s2[n];
        if (c1 != c2)
            return true;
        if (c1 == nul)
            return false;
    }
    return true;
}

} // namespace

bool DgnObj_DLC_CogWheel2::init_(sead::Heap* heap) {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463748u>()))
        botw::abi::call<void>(0x02a192f0u, mgr, static_cast<f32>(*rawPtr(mGearRatio_m)));

    if (static_cast<u8>(*rawPtr(mRegistFromBeginning_m)) != 0u)
        virtualCall<void>(this, 0xcu, 33u);

    if (auto* actor = rawPtr(mActor); actor != nullptr) {
        if (void* actor_sub = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u)); actor_sub != nullptr) {
            const char nul = *rodataStr<0x10263a00u>("");
            auto* entries = &botw::global_at<gptr<const char>, 0x104631f8u>();
            const char* sentinel = rodataStr<0x100dfa7cu>("");
            for (u32 idx = 0; cogEntryNotEmpty(entries[idx], sentinel, nul); ++idx) {
                if (void* body = botw::abi::call<void*>(0x037a7f44u, actor,
                                                        rodataStr<0x100dfa58u>("BodyParts_00"),
                                                        rawPtr(entries[idx]))) {
                    botw::GuestLocal<CogConstraintArg> arg;
                    arg->mActorSub = actor_sub;
                    arg->mBody = body;
                    arg->mField08 = 0u;
                    arg->mFlag0C = 1u;
                    arg->mFlag0D = 0u;
                    arg->mParam10 = 10.0f;
                    arg->mFlag14 = 1u;
                    const auto* ident = botw::global_ptr_at<be<u32>, 0x10549864u>();
                    for (u32 k = 0; k < 12u; ++k) {
                        arg->mMatA[k] = ident[k];
                        arg->mMatB[k] = ident[k];
                    }
                    mSub4C = botw::abi::call<void*>(0x0345c924u, arg.ptr(), heap);
                    break;
                }
            }
        }

        if (static_cast<u8>(*rawPtr(mCorrectConstraint_s)) != 0u)
            botw::abi::call<void>(0x03798804u, actor, mSub20);
    }

    for (u32 i = 0; i < 3u; ++i)
        mVec50[i] = 0.0f;
    return true;
}

void DgnObj_DLC_CogWheel2::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (auto* actor = rawPtr(mActor); actor != nullptr) {
        const char nul = *rodataStr<0x10263a00u>("");
        auto* entries = &botw::global_at<gptr<const char>, 0x104631f8u>();
        const char* sentinel = rodataStr<0x100dfa7du>("");
        for (u32 idx = 0; cogEntryNotEmpty(entries[idx], sentinel, nul); ++idx) {
            if (void* body = botw::abi::call<void*>(0x037a7f44u, actor,
                                                    rodataStr<0x100dfa58u>("BodyParts_00"),
                                                    rawPtr(entries[idx]))) {
                botw::abi::call<void>(0x03485e4cu, body);
                break;
            }
        }
    }

    if (void* hinge = dynamicCast<CogHingeTypeNode>(rawPtr(mSub4C), 0x78u); hinge != nullptr) {
        botw::GuestLocal<CogMat34> mat;
        for (u32 i = 0; i < 12u; ++i)
            mat->m[i] = (i == 0u || i == 5u || i == 10u) ? 1.0f : 0.0f;
        botw::abi::call<void>(0x0345cbe8u, hinge, mat.ptr(), mat.ptr());
        botw::abi::call<void>(0x034583fcu, hinge);
    }

    for (u32 i = 0; i < 3u; ++i)
        mVec50[i] = 0.0f;
    mField5C = 0u;
    aiChangeChildRaw(this, rodataStr<0x100dfa80u>("待機"), nullptr);
}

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

bool DgnObj_DLC_CogWheel2::handleMessage_(const ksys::Message* message) {
    if (message == nullptr)
        return false;
    auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463748u>());
    if (mgr == nullptr)
        return false;
    auto* actor = rawPtr(mActor);
    if (actor == nullptr)
        return false;

    if (botw::abi::call<bool>(0x02a19644u, mgr, actor)) {
        if (msgType(*message) == 0x03000003u) {
            botw::abi::call<void>(0x02a19eacu, mgr, 1);
            botw::abi::call<void>(0x0383eb84u, rawPtr(mActor), 3, 0, 0.0f);
            return false;
        }
        if (msgType(*message) == 0x03000004u) {
            botw::abi::call<void>(0x02a19eacu, mgr, 0);
            return true;
        }
    } else {
        if (msgType(*message) == 0x03000003u) {
            virtualCall<void>(this, 0xcu, 35u);
            botw::abi::call<void>(0x0383eb84u, rawPtr(mActor), 3, 0, 0.0f);
            return false;
        }
        if (msgType(*message) == 0x03000004u) {
            virtualCall<void>(this, 0xcu, 36u);
            return true;
        }
    }
    return false;
}

bool DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a0u, 0x1048b9a4u, 0x100dfa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfa28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfa18u>>(type);
}

BOTW_EXPORT(0x0255fb3c, &DgnObj_DLC_CogWheel2::init_);
BOTW_EXPORT(0x0255fdcc, &DgnObj_DLC_CogWheel2::enter_);
BOTW_EXPORT(0x02560280, &DgnObj_DLC_CogWheel2::leave_);
BOTW_EXPORT(0x02560414, &DgnObj_DLC_CogWheel2::loadParams_);
BOTW_EXPORT(0x025604e8, &DgnObj_DLC_CogWheel2::handleMessage_);

BOTW_EXPORT(0x02560808, &DgnObj_DLC_CogWheel2::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02560a1c, &aiHandlePendingChildChange);

} // namespace uking::ai
