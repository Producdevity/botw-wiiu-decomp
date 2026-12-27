#include "Game/Actor/AI/aiWaitAndFaceLeader.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiObjectPropsCommon.h"

namespace uking::ai {

namespace {

struct LeaderInlineParamPack {
    u8 mEntries[0x680]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(LeaderInlineParamPack, 0x684);

class LeaderAccessGuard {
  public:
    LeaderAccessGuard() = default;
    LeaderAccessGuard(const LeaderAccessGuard&) = delete;
    LeaderAccessGuard& operator=(const LeaderAccessGuard&) = delete;
    ~LeaderAccessGuard() { botw::abi::call<void>(0x031f9d70u, mData.ptr(), 2u); }

    bool acquire(const ksys::act::BaseProcLink* link) {
        const auto* link_view = reinterpret_cast<const props::BaseProcLinkView*>(link);
        if (static_cast<s32>(link_view->id) == -1) {
            botw::abi::call<void>(0x031f9dc0u, mData.ptr(), nullptr);
            return false;
        }
        void* mgr = rawPtr(link_view->mgr);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<s32>(link_view->id),
                                            static_cast<u32>(link_view->flag));
        bool acquired = false;
        if (proc != nullptr) {
            if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1016ef58u;
            }
            void* actor =
                virtualCall<u32>(proc, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) != 0u
                    ? proc
                    : nullptr;
            acquired = botw::abi::call<u32>(0x031f9dc0u, mData.ptr(), actor) != 0u;
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
        return acquired;
    }

    props::ActorHandle* ptr() { return mData.ptr(); }

  private:
    botw::GuestLocal<props::ActorHandle> mData{};
};

void changeChildWithLeaderVelocity(WaitAndFaceLeader* self, LeaderAccessGuard& access,
                                   const char* key_cstr, const char* child_name,
                                   sead::Vector3f& target_pos) {
    const auto* vel = botw::abi::call<const sead::Vector3f*>(0x030e4334u, access.ptr());
    const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x1016ef70u>());
    target_pos.x = std::fmaf(static_cast<f32>(vel->x), scale, static_cast<f32>(target_pos.x));
    target_pos.y = std::fmaf(static_cast<f32>(vel->y), scale, static_cast<f32>(target_pos.y));
    target_pos.z = std::fmaf(static_cast<f32>(vel->z), scale, static_cast<f32>(target_pos.z));

    botw::GuestLocal<LeaderInlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x02964adcu);
    pack->mCount = 0;

    botw::GuestLocal<sead::SafeString> key(key_cstr);
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), &target_pos, key.ptr(), -1);
    botw::abi::call<void>(0x037b8284u, self, child_name, pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02964b78u, 0u, 0u);
}

bool updateLeaderTarget(WaitAndFaceLeader* self, const ksys::act::BaseProcLink* link,
                        const char* key_cstr, const char* child_name, bool fallback_on_false) {
    LeaderAccessGuard access;
    if (!access.acquire(link)) {
        self->setFailed();
        return false;
    }
    const auto* mtx = botw::abi::call<const props::Matrix34f*>(0x030e3a9cu, access.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos;
    target_pos->x = mtx->m[0][3];
    target_pos->y = mtx->m[1][3];
    target_pos->z = mtx->m[2][3];
    if (botw::abi::call<u32>(0x02964204u, self, target_pos.ptr()) != 0u) {
        changeChildWithLeaderVelocity(self, access, key_cstr, child_name, *target_pos);
    } else if (fallback_on_false) {
        botw::abi::call<void>(0x037b8284u, self, botw::global_ptr_at<u8, 0x1016ef74u>(), nullptr);
    }
    return true;
}

} // namespace

void WaitAndFaceLeader::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    updateLeaderTarget(this, rawPtr(mLeaderActor_d), botw::global_ptr_at<const char, 0x1016ef7cu>(),
                       botw::global_ptr_at<const char, 0x1016ef88u>(), true);
}

void WaitAndFaceLeader::calc_() {
    if (aiIsChildFailed(this))
        return;

    const char* face_child = botw::global_ptr_at<const char, 0x1016efa0u>();
    if (aiIsCurrentChildRaw(this, face_child)) {
        if (!updateLeaderTarget(this, rawPtr(mLeaderActor_d),
                                botw::global_ptr_at<const char, 0x1016efa8u>(),
                                botw::global_ptr_at<const char, 0x1016efb4u>(), false)) {
            return;
        }
    }

    auto* child = static_cast<ksys::act::ai::ActionBase*>(props::getCurrentChild(this));
    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        aiChangeChildRaw(this, face_child);
}

bool WaitAndFaceLeader::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e190u, 0x1048e194u, 0x1016ef48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ef38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ef28u>>(type);
}

void WaitAndFaceLeader::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

BOTW_EXPORT(0x02964380, &WaitAndFaceLeader::enter_);
BOTW_EXPORT(0x029645d4, &WaitAndFaceLeader::calc_);
BOTW_EXPORT(0x029648c0, &WaitAndFaceLeader::loadParams_);
BOTW_EXPORT(0x02964138, (&constructAiZero<WaitAndFaceLeader, kAiCtor, 0x1016eff0u>));
BOTW_EXPORT(0x029641a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02964dc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02964e00, &aiPostLeave);
BOTW_EXPORT(0x02964e0c, &WaitAndFaceLeader::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
