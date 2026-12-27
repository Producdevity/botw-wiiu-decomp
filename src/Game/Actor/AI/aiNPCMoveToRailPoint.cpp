// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMoveToRailPoint.h"

#include <bit>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

inline void initInlineParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 32u, 52u, 0x027b2f4cu);
    fieldAt<be<s32>>(pack, 0x680u) = 0;
}

inline void finalizeInlineParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 32u, 52u, 0x027b2fe8u, 0u, 0u);
}

inline void changeChildTurnToRailPointDir(NPCMoveToRailPoint* self, const sead::Vector3f& dir) {
    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initInlineParamPack(pack.ptr());

    botw::GuestLocal<sead::Vector3f> actor_pos;
    const void* actor_ptr = rawPtr(self->mActor);
#if BOTW_GUEST_LAYOUT
    std::memcpy(&actor_pos->x, static_cast<const u8*>(actor_ptr) + 0x204u, sizeof(be<f32>));
    std::memcpy(&actor_pos->y, static_cast<const u8*>(actor_ptr) + 0x214u, sizeof(be<f32>));
    std::memcpy(&actor_pos->z, static_cast<const u8*>(actor_ptr) + 0x224u, sizeof(be<f32>));
#else
    (void)actor_ptr;
#endif

    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101300f8u>(""));
    pack->addVec3(*actor_pos, *pos_key, -1);
    botw::GuestLocal<sead::SafeString> dir_key(rodataStr<0x10130104u>(""));
    pack->addVec3(dir, *dir_key, -1);
    aiChangeChildRaw(self, rodataStr<0x10130124u>(""), pack.ptr());
    finalizeInlineParamPack(pack.ptr());
}

} // namespace

void NPCMoveToRailPoint::loadParams_() {
    getDynamicParam(&mRailPointIndex_d, "RailPointIndex");
    getDynamicParam(&mIsTurnToRailPointDir_d, "IsTurnToRailPointDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mRailUniqueName_d, "RailUniqueName");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCMoveToRailPoint::init_(sead::Heap* heap) { return true; }

void NPCMoveToRailPoint::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* rail = nullptr;
    if (*rawPtr(mRailUniqueName_d.mStringTop) ==
        static_cast<char>(botw::global_at<u8, 0x10263a00u>())) {
        rail = botw::abi::call<void*>(0x033aafe8u, rawPtr(mActor), 0u);
    } else {
        rail = botw::abi::call<void*>(0x033ab05cu, rawPtr(mActor), &mRailUniqueName_d);
    }

    if (rail == nullptr) {
        setFailed();
        return;
    }

    const s32 point_idx = static_cast<s32>(*rawPtr(mRailPointIndex_d));
    if (point_idx < 0 || point_idx >= static_cast<s32>(botw::abi::call<u32>(0x0314dae8u, rail))) {
        setFailed();
        return;
    }

    const u32 idx_u32 = static_cast<u32>(*rawPtr(mRailPointIndex_d));
    const u64 dbl_bits = (0x43300000ULL << 32) | static_cast<u64>(idx_u32 ^ 0x80000000u);
    const f32 dist =
        static_cast<f32>(std::bit_cast<f64>(dbl_bits) - botw::global_at<be<f64>, 0x101300c0u>());
    botw::abi::call<void>(0x0314e2f8u, rail, &mRailPointPos, dist);

    const void* dir_ptr = botw::abi::call<const void*>(
        0x0314db80u, rail, static_cast<u32>(*rawPtr(mRailPointIndex_d)));
#if BOTW_GUEST_LAYOUT
    std::memcpy(&mRailPointDir.x, dir_ptr, sizeof(be<f32>));
    std::memcpy(&mRailPointDir.y, static_cast<const u8*>(dir_ptr) + 4, sizeof(be<f32>));
    std::memcpy(&mRailPointDir.z, static_cast<const u8*>(dir_ptr) + 8, sizeof(be<f32>));
#else
    if (dir_ptr != nullptr)
        mRailPointDir = *static_cast<const sead::Vector3f*>(dir_ptr);
#endif

    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initInlineParamPack(pack.ptr());

    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101300d0u>("TargetPos"));
    pack->addVec3(mRailPointPos, *pos_key, -1);

    botw::GuestLocal<sead::SafeString> as_key(rodataStr<0x101300dcu>("ASName"));
    mASName_d.callAssureTermination();
    pack->addPointer(const_cast<char*>(rawPtr(mASName_d.mStringTop)), *as_key,
                     ksys::act::ai::AIDefParamType::String, -1);

    aiChangeChildRaw(this, rodataStr<0x101300c8u>(""), pack.ptr());
    finalizeInlineParamPack(pack.ptr());
}

void NPCMoveToRailPoint::calc_() {
    if (vcallSelf<bool, 0x2cu>(this) || vcallSelf<bool, 0x24u>(this)) {
        const auto& world_up = botw::global_at<sead::Vector3f, 0x10549de8u>();
        const f32 blend = static_cast<f32>(botw::global_at<be<f32>, 0x101300ecu>());
        botw::GuestLocal<sead::Vector3f> dir;
        dir->x = -static_cast<f32>(world_up.x);
        dir->y = -static_cast<f32>(world_up.y);
        dir->z = -static_cast<f32>(world_up.z);
        botw::abi::call<void>(0x02b74230u, rawPtr(mActor), dir.ptr(), blend);
        botw::abi::call<void>(0x02b746c0u, rawPtr(mActor), blend);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x101300f0u>(""))) {
        if (aiIsChildFinished(vcallGetCurrentChild())) {
            if (*reinterpret_cast<const u8*>(rawPtr(mIsAlignmentAnchor_d)) != 0u) {
                botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
                initInlineParamPack(pack.ptr());
                botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x101300f8u>(""));
                pack->addVec3(mRailPointPos, *pos_key, -1);
                aiChangeChildRaw(this, rodataStr<0x10130110u>(""), pack.ptr());
                finalizeInlineParamPack(pack.ptr());
                return;
            }
            if (*reinterpret_cast<const u8*>(rawPtr(mIsTurnToRailPointDir_d)) != 0u) {
                changeChildTurnToRailPointDir(this, mRailPointDir);
                return;
            }
            setFinished();
            return;
        }
        if (aiIsChildFailed(vcallGetCurrentChild()))
            setFailed();
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10130124u>(""))) {
        if (aiIsChildFinished(vcallGetCurrentChild()))
            setFinished();
        return;
    }

    if (!aiIsCurrentChildRaw(this, rodataStr<0x10130110u>("")))
        return;

    if (aiIsChildFinished(vcallGetCurrentChild())) {
        if (*reinterpret_cast<const u8*>(rawPtr(mIsTurnToRailPointDir_d)) != 0u)
            changeChildTurnToRailPointDir(this, mRailPointDir);
        else
            setFinished();
    }

    if (aiIsChildFailed(vcallGetCurrentChild()))
        setFailed();
}

void NPCMoveToRailPoint::leave_() {}

bool NPCMoveToRailPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce80u, 0x1048ce84u, 0x101300b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101300a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130090u>>(type);
}

BOTW_EXPORT(0x027b2880, &NPCMoveToRailPoint::loadParams_);

BOTW_EXPORT(0x027b213c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b2190, &NPCMoveToRailPoint::init_);
BOTW_EXPORT(0x027b2198, &NPCMoveToRailPoint::enter_);
BOTW_EXPORT(0x027b236c, &NPCMoveToRailPoint::calc_);
BOTW_EXPORT(0x027b287c, &NPCMoveToRailPoint::leave_);
BOTW_EXPORT(0x027b35bc, &NPCMoveToRailPoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
