// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCCheckHorseAssociated.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

struct BaseProcLinkView {
    gptr<void> mProc{};
    be<s32> mId{};
    u8 mFlag{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(BaseProcLinkView, 0x0c);

struct HorseMgrView {
    BOTW_PAD(0x00, 0x40);
    BaseProcLinkView mLink40{};
};
BOTW_CHECK_OFFSET(HorseMgrView, mLink40, 0x40);

struct ActorLinkLocal {
    u8 mByte0{};
    BOTW_PAD(0x01, 3);
    gptr<void> mActor{};
    u8 mByte8{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct Matrix34View {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34View, 0x30);

struct ActorPosView {
    BOTW_PAD(0x000, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x00c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x00c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(ActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorPosView, mPosZ, 0x224);

} // namespace

bool NPCCheckHorseAssociated::oneShot_() {
    void* gd_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>());
    botw::GuestLocal<sead::SafeString> flag_name(botw::global_ptr_at<const char, 0x10082334u>());
    if (botw::abi::call<s32>(0x032002d4u, gd_mgr, 0, flag_name.ptr()) != 1)
        return false;

    auto* horse_mgr = rawPtr(botw::global_at<gptr<HorseMgrView>, 0x10463f38u>());
    botw::GuestLocal<ActorLinkLocal> horse_link;
    horse_link->mByte0 = 0u;
    horse_link->mActor = nullptr;
    horse_link->mByte8 = 0u;

    if (botw::abi::call<s32>(0x0378da88u, &horse_mgr->mLink40) != 0) {
        if (static_cast<s32>(horse_mgr->mLink40.mId) == -1) {
            botw::abi::call<s32>(0x031f9dc0u, horse_link.ptr(), nullptr);
            botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
            return false;
        }

        s32 acquired = 0;
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(horse_mgr->mLink40.mProc));
        void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(horse_mgr->mLink40.mProc),
                                            static_cast<s32>(horse_mgr->mLink40.mId),
                                            static_cast<u32>(horse_mgr->mLink40.mFlag));
        if (proc != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x10082314u);
            }
            if (detail::vcallAt<s32>(proc, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) ==
                0) {
                proc = nullptr;
            }
            acquired = botw::abi::call<s32>(0x031f9dc0u, horse_link.ptr(), proc);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);

        if (acquired != 0) {
            const auto* mtx = botw::abi::call<const Matrix34View*>(0x030e3a9cu, horse_link.ptr());
            const f32 mx = static_cast<f32>(mtx->m[3]);
            const f32 mz = static_cast<f32>(mtx->m[11]);

            const auto* actor = reinterpret_cast<const ActorPosView*>(rawPtr(mActor));
            const f32 dx = static_cast<f32>(actor->mPosX) - mx;
            const f32 dz = static_cast<f32>(actor->mPosZ) - mz;
            const f32 sq = std::fma(dx, dx, dz * dz);
            const f32 eps = static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x10082324u>());
            const f32 dist = (sq > eps) ? std::sqrt(sq) : (eps * sq);
            const f32 max_dist =
                static_cast<f32>(*botw::global_ptr_at<const be<f32>, 0x10082330u>());
            if (dist < max_dist) {
                botw::GuestLocal<sead::SafeString> flag_name_set(
                    botw::global_ptr_at<const char, 0x10082334u>());
                if (botw::abi::call<s32>(0x032002d4u, gd_mgr, 1, flag_name_set.ptr()) != 0) {
                    botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
                    return true;
                }
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
    return false;
}

bool NPCCheckHorseAssociated::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cb4u, 0x10489cb0u, 0x10082304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100822f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100822e4u>>(type);
}

BOTW_EXPORT(0x0230f818, &constructAction<NPCCheckHorseAssociated, 0x10082354u>);
BOTW_EXPORT(0x0230f87c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230f8d0, &NPCCheckHorseAssociated::oneShot_);
BOTW_EXPORT(0x0230fe28, &NPCCheckHorseAssociated::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
