// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "Game/Actor/actorHelpers.h"

#include <cstdint>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

[[maybe_unused]] f32 navQuietNan() {
    auto& guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 v = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
    return static_cast<f32>(static_cast<f64>(v));
}

inline u32 navIsCurrentChild(const NavMoveTarget* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

inline void navResetRepathTimer(NavMoveTarget* self, const void* repath_param) {
    const u32 repath_bits = detail::readField<u32>(repath_param, 0);
    detail::writeField<f32>(self, 0x268, -1.0f);
    detail::writeField<u32>(self, 0x260, repath_bits);
    detail::writeField<u32>(self, 0x264, repath_bits);
}

inline void navPropagateTargetPos(ksys::act::ai::ActionBase* child, void* pos_ptr) {
    botw::GuestLocal<sead::SafeString> key_target(rodataStr<0x1012bbccu>("TargetPos"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02783b78u;
    child->setDynamicParamImpl<0x02783ec8u>(pos_ptr, key_target.ptr(), setter.ptr());
}

inline void navHandleNonMovingChild(NavMoveTarget* self, const be<bool>* last_line_check) {
    const char* look_str =
        rodataStr<0x1012bbe8u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99");
    if (navIsCurrentChild(self, look_str) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 3>> next_pos{};
        if (botw::abi::call<u32>(0x0278184cu, self, next_pos.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x02781928u, self) == 0u) {
                botw::abi::call<void>(0x027819f4u, self, next_pos.ptr());
                return;
            }
            detail::setFailed(self);
        }
        return;
    }

    const char* wait_str = rodataStr<0x1012bbc4u>("\xe5\xbe\x85\xe6\xa9\x9f");
    if (navIsCurrentChild(self, wait_str) != 0u && botw::abi::call<u32>(0x027827b8u, self) != 0u) {
        if (!detail::readBool(*last_line_check) || detail::vcallAt<u32>(self, 0x0c, 0x124) != 0u) {
            detail::setFinished(self);
        }
    }
}

} // namespace

NavMoveTarget* NavMoveTarget::construct(NavMoveTarget* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NavMoveTarget*>(kOperatorNew, 0x26cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1012bbfcu);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<be<u32>>(self, 0x28u) = 0u;

    u8* list_base = reinterpret_cast<u8*>(self) + 0x2cu;
    fieldAt<gptr<void>>(list_base, 0x0u) = list_base;
    fieldAt<gptr<void>>(list_base, 0x4u) = list_base;
    fieldAt<be<u32>>(list_base, 0x8u) = 0u;
    fieldAt<gptr<void>>(list_base, 0xcu) = list_base + 0x18u;
    for (u32 i = 0; i < 19u; ++i)
        fieldAt<gptr<void>>(list_base, 0x18u + i * 0x18u) = list_base + 0x18u + (i + 1u) * 0x18u;
    fieldAt<be<u32>>(list_base, 0x18u + 19u * 0x18u) = 0u;
    fieldAt<gptr<void>>(list_base, 0x10u) = list_base + 0x18u;
    fieldAt<be<u32>>(list_base, 0x14u) = 20u;

    const u32 val_ba1c = static_cast<u32>(botw::global_at<be<u32>, 0x1012ba1cu>());
    const u32 val_ba20 = static_cast<u32>(botw::global_at<be<u32>, 0x1012ba20u>());
    fieldAt<be<u32>>(self, 0x224u) = val_ba1c;
    fieldAt<be<u32>>(self, 0x228u) = val_ba1c;
    fieldAt<be<u32>>(self, 0x22cu) = val_ba1c;
    for (u32 off = 0x230u; off <= 0x25cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x260u) = val_ba1c;
    fieldAt<be<u32>>(self, 0x264u) = val_ba1c;
    fieldAt<be<u32>>(self, 0x268u) = val_ba20;

    for (u8* node = rawPtr(fieldAt<gptr<u8>>(list_base, 0x4u)); node != list_base;) {
        u8* next = rawPtr(fieldAt<gptr<u8>>(node, 0x4u));
        botw::abi::call<void>(0x0308e808u, node);
        fieldAt<be<s32>>(list_base, 0x8u) = static_cast<s32>(fieldAt<be<s32>>(list_base, 0x8u)) - 1;
        fieldAt<gptr<void>>(node - 0x10u, 0x0u) = rawPtr(fieldAt<gptr<void>>(list_base, 0xcu));
        fieldAt<gptr<void>>(list_base, 0xcu) = node - 0x10u;
        node = next;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool NavMoveTarget::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, rawPtr(mActor));
    const f32 threshold = detail::readGlobal<f32>(0x1012baf4u);
    const u32 threshold_bits = detail::readGlobal<u32>(0x1012baf4u);

    if (static_cast<s32>(fieldAt<be<s32>>(rawPtr(mVibrateCheckTime_s), 0u)) > 0) {
        auto* pos_slot = static_cast<gptr<void>*>(rawPtr(mRefPosVibrateCheckerForAI_a));
        fieldAt<be<u32>>(this, 0x230u) = 0u;
        if (pos_slot == nullptr)
            return false;

        using PosCheckerType =
            sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x1012b96cu>;
        void* existing = rawPtr(*pos_slot);
        if (existing == nullptr) {
            u8* mem = botw::abi::call<u8*>(0x0308e5a0u, 0xb0u, heap, 4u);
            if (mem == nullptr)
                return false;
            fieldAt<be<u32>>(mem, 0x0u) = 0x1012b98cu;
            u8* inner = mem + 0x4u;
            botw::abi::call<void>(0x0420cbd8u, inner, 10u, 0xcu, 0x02783b08u);
            fieldAt<u8>(inner, 0x8cu) = 0u;
            fieldAt<be<u32>>(inner, 0x7cu) = 0u;

            const u32 g_baf8 = detail::readGlobal<u32>(0x1012baf8u);
            const u32 g_ba1c = detail::readGlobal<u32>(0x1012ba1cu);
            const u32 g_bafc = detail::readGlobal<u32>(0x1012bafcu);
            fieldAt<be<u32>>(inner, 0x78u) = g_baf8;
            fieldAt<be<u32>>(inner, 0x80u) = g_ba1c;
            fieldAt<be<u32>>(inner, 0x84u) = g_bafc;
            fieldAt<be<u32>>(inner, 0x88u) = g_baf8;

            u8* sub = inner + 0x90u;
            const u32 g_bb04 = detail::readGlobal<u32>(0x1012bb04u);
            const u32 g_bb00 = detail::readGlobal<u32>(0x1012bb00u);
            fieldAt<be<u32>>(sub, 0x0cu) = g_bb04;
            fieldAt<be<u32>>(sub, 0x00u) = g_bb00;
            fieldAt<be<u32>>(sub, 0x10u) = g_bb04;
            fieldAt<be<u32>>(sub, 0x14u) = g_bb04;
            fieldAt<be<u32>>(sub, 0x04u) = g_bb00;
            fieldAt<be<u32>>(sub, 0x08u) = g_bb00;

            fieldAt<be<u32>>(mem, 0xacu) = 1u;
            fieldAt<be<u32>>(mem, 0x0u) = 0x1012b9acu;
            *pos_slot = mem;
            fieldAt<gptr<void>>(this, 0x230u) = pos_slot;
        } else {
            void* casted = dynamicCast<PosCheckerType>(existing, 0u);
            if (casted == nullptr)
                return false;
            fieldAt<be<s32>>(casted, 0xacu) = static_cast<s32>(fieldAt<be<s32>>(casted, 0xacu)) + 1;
            fieldAt<gptr<void>>(this, 0x230u) = pos_slot;
        }

        void* pos_obj = dynamicCast<PosCheckerType>(rawPtr(*pos_slot), 0u);
        void* pos_inner = (pos_obj != nullptr) ? (static_cast<u8*>(pos_obj) + 0x4u) : nullptr;
        fieldAt<be<u32>>(pos_inner, 0x84u) = threshold_bits;

        auto* cur_pos_slot = static_cast<gptr<void>*>(rawPtr(fieldAt<gptr<void>>(this, 0x230u)));
        void* pos_obj2 = dynamicCast<PosCheckerType>(rawPtr(*cur_pos_slot), 0u);
        void* pos_inner2 = (pos_obj2 != nullptr) ? (static_cast<u8*>(pos_obj2) + 0x4u) : nullptr;
        const f32 check_time_f =
            static_cast<f32>(static_cast<s32>(fieldAt<be<s32>>(rawPtr(mVibrateCheckTime_s), 0u)));
        if (check_time_f > detail::readGlobal<f32>(0x1012ba1cu))
            fieldAt<be<f32>>(pos_inner2, 0x88u) = check_time_f;
    }

    if (static_cast<s32>(fieldAt<be<s32>>(rawPtr(mRotVibrateCheckTime_s), 0u)) > 0) {
        auto* rot_slot = static_cast<gptr<void>*>(rawPtr(mRefVelRotVibrateCheckerforAI_a));
        fieldAt<be<u32>>(this, 0x234u) = 0u;
        if (rot_slot == nullptr)
            return false;

        using RotCheckerType =
            sead::RuntimeTypeInfo::TypeNode<0x1048b3d0u, 0x1048b3d4u, 0x1012b9ccu>;
        void* existing = rawPtr(*rot_slot);
        if (existing == nullptr) {
            u8* mem = botw::abi::call<u8*>(0x0308e5a0u, 0x1cu, heap, 4u);
            if (mem == nullptr)
                return false;
            fieldAt<be<u32>>(mem, 0x0u) = 0x1012b9dcu;
            u8* inner = mem + 0x4u;
            fieldAt<u8>(inner, 0x10u) = 0u;
            fieldAt<be<u32>>(inner, 0x08u) = 5u;

            const u32 g_bb10 = detail::readGlobal<u32>(0x1012bb10u);
            fieldAt<be<u32>>(inner, 0x0cu) = g_bb10;
            fieldAt<be<u32>>(inner, 0x04u) = g_bb10;
            fieldAt<be<u32>>(inner, 0x00u) = g_bb10;

            fieldAt<be<u32>>(mem, 0x18u) = 1u;
            fieldAt<be<u32>>(mem, 0x0u) = 0x1012b9fcu;
            *rot_slot = mem;
            fieldAt<gptr<void>>(this, 0x234u) = rot_slot;
        } else {
            void* casted = dynamicCast<RotCheckerType>(existing, 0u);
            if (casted == nullptr)
                return false;
            fieldAt<be<s32>>(casted, 0x18u) = static_cast<s32>(fieldAt<be<s32>>(casted, 0x18u)) + 1;
            fieldAt<gptr<void>>(this, 0x234u) = rot_slot;
        }

        void* rot_obj = dynamicCast<RotCheckerType>(rawPtr(*rot_slot), 0u);
        void* rot_inner = (rot_obj != nullptr) ? (static_cast<u8*>(rot_obj) + 0x4u) : nullptr;
        botw::abi::call<void>(
            0x02b52dfcu, rot_inner,
            static_cast<s32>(fieldAt<be<s32>>(rawPtr(mRotVibrateCheckTime_s), 0u)), threshold);
    }

    return true;
}

void NavMoveTarget::leave_() {
    void* holder = rawPtr(fieldAt<gptr<void>>(this, 0x25cu));
    if (holder == nullptr)
        return;
    if (void* nav = rawPtr(fieldAt<gptr<void>>(holder, 0x0u)); nav != nullptr) {
        u8* mutex = static_cast<u8*>(nav) + 0x198u;
        botw::abi::call<void>(0x030bb668u, mutex);
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
        fieldAt<u8>(nav, 0x248u) = 0u;
        const f32 nan1 = navQuietNan();
        fieldAt<be<f32>>(nav, 0x15cu) = nan1;
        fieldAt<be<f32>>(nav, 0x160u) = nan1;
        fieldAt<be<f32>>(nav, 0x164u) = nan1;
        const f32 nan2 = navQuietNan();
        fieldAt<be<f32>>(nav, 0x168u) = nan2;
        fieldAt<be<f32>>(nav, 0x16cu) = nan2;
        fieldAt<be<f32>>(nav, 0x170u) = nan2;
        fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
        fieldAt<u8>(nav, 0x197u) = 0u;
        botw::abi::call<void>(0x030bb69cu, mutex);
    }
    fieldAt<be<s32>>(rawPtr(fieldAt<gptr<void>>(this, 0x25cu)), 0x4u) = -1;
}

void NavMoveTarget::loadParams_() {
    getStaticParam(&mVibrateCheckTime_s, "VibrateCheckTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mUseCharacterRadius_s, "UseCharacterRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
    getStaticParam(&mIsLastLineReachCheck_s, "IsLastLineReachCheck");
    getStaticParam(&mRotVibrateCheckTime_s, "RotVibrateCheckTime");
}

bool NavMoveTarget::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool NavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012b95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012b94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012b93cu>>(type);
}

void NavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kReset = 0x02781220u;
    constexpr u32 kChangeToLookAround = 0x02781470u;
    constexpr u32 kCanMove = 0x02781548u;
    constexpr u32 kStartMove = 0x02781d38u;
    constexpr u32 kGetNavMeshRequest = 0x0295aac0u;
    constexpr s32 kGetNavMeshCharacter = 0x16c;
    constexpr s32 kCharacterSystem = 0x0c;
    constexpr u32 kNavMeshMgr = 0x1046fe50u;
    constexpr u32 kAddCharacter = 0x03478da0u;
    constexpr u32 kSetSearchRadius = 0x03467784u;
    constexpr f32 kSearchRadius = 0.2f;
    constexpr s32 kCharacterRadius = 0x25c;
    constexpr s32 kCharacterScale = 0x260;
    (void)params;
    botw::abi::call<void>(kReset, this);
    auto* actor = detail::ptrOf(mActor);
    auto* character =
        detail::vcallAt<void*>(actor, uking::actor::ActorView::kVtableOffset, kGetNavMeshCharacter);
    if (character == nullptr) {
        botw::abi::call<void>(kChangeToLookAround, this);
        return;
    }
    mNavMeshRequest = botw::abi::call<gptr<void>*>(kGetNavMeshRequest, actor);
    if (detail::ptrOf(mNavMeshRequest) == nullptr || botw::abi::call<u32>(kCanMove, this) == 0u) {
        botw::abi::call<void>(kChangeToLookAround, this);
        return;
    }
    mPathPoints.clear();
    if (detail::readPtr(character, kCharacterSystem) == nullptr)
        botw::abi::call<void>(kAddCharacter, detail::readGlobalPtr(kNavMeshMgr), character);
    if (auto* path_finder = detail::ptrOf(*detail::ptrOf(mNavMeshRequest))) {
        const f32 radius = detail::readBool(*detail::ptrOf(mUseCharacterRadius_s))
                               ? detail::readField<f32>(path_finder, kCharacterRadius) *
                                     detail::readField<f32>(path_finder, kCharacterScale)
                               : kSearchRadius;
        botw::abi::call<void>(kSetSearchRadius, path_finder, radius);
    }
    botw::abi::call<void>(kStartMove, this);
}

void NavMoveTarget::calc_() {
    if (detail::ptrOf(mNavMeshRequest) == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const char* straight_str = rodataStr<0x1012bbacu>("\xe7\x9b\xb4\xe9\x80\xb2");
    const char* move_str = rodataStr<0x1012bbb4u>("\xe7\xa7\xbb\xe5\x8b\x95");
    const char* look_str =
        rodataStr<0x1012bbe8u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99");

    const bool is_moving =
        (navIsCurrentChild(this, straight_str) != 0u) || (navIsCurrentChild(this, move_str) != 0u);
    if (is_moving) {
        botw::abi::call<void>(0x02782314u, this);
        if (botw::abi::call<u32>(0x02782550u, this) != 0u) {
            detail::setFailed(this);
        }
    }

    auto* cur_child = vcallGetCurrentChild();
    const bool child_done = (detail::vcallAt<u32>(cur_child, 0x0c, 0x2c) != 0u) ||
                            (detail::vcallAt<u32>(cur_child, 0x0c, 0x24) != 0u);

    if (child_done) {
        const char* jump_str =
            rodataStr<0x1012bbd8u>("\xe3\x82\xb8\xe3\x83\xa3\xe3\x83\xb3\xe3\x83\x97");
        const char* escape_str = rodataStr<0x1012bbbcu>("\xe8\x84\xb1\xe5\x87\xba");
        if (navIsCurrentChild(this, jump_str) != 0u || navIsCurrentChild(this, escape_str) != 0u) {
            botw::abi::call<void>(0x02781d38u, this);
            return;
        }
        if (navIsCurrentChild(this, look_str) != 0u) {
            void* req = detail::ptrOf(mNavMeshRequest);
            if (req != nullptr && detail::readField<s32>(req, 4) == 0) {
                botw::abi::call<void>(0x02781470u, this);
                return;
            }
            detail::setFailed(this);
            return;
        }
        if (!is_moving) {
            navHandleNonMovingChild(this, detail::ptrOf(mIsLastLineReachCheck_s));
            return;
        }

        if (botw::abi::call<u32>(0x027827b8u, this) != 0u) {
            if (!detail::readBool(*detail::ptrOf(mIsLastLineReachCheck_s)) ||
                detail::vcallAt<u32>(this, 0x0c, 0x124) != 0u) {
                if (botw::abi::call<u32>(0x0278218cu, this) != 0u) {
                    detail::setFinished(this);
                    return;
                }
            }
            botw::GuestLocal<std::array<u8, 0x10u>> reach_buf{};
            if (botw::abi::call<u32>(0x02781adcu, this, reach_buf.ptr()) == 0u) {
                detail::setFailed(this);
                return;
            }
        }

        auto* child_after = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(child_after, 0x0c, 0x24) != 0u &&
            detail::readField<s32>(detail::ptrOf(mNavMeshRequest), 4) == -1) {
            if (navIsCurrentChild(this, straight_str) != 0u) {
                navResetRepathTimer(this, detail::ptrOf(mRepathTime_s));
                botw::abi::call<void>(0x02781bb0u, this);
                botw::abi::call<void>(0x02781470u, this);
                return;
            }
            botw::abi::call<void>(0x02781d38u, this);
            return;
        }

        bool restart_move = false;
        auto* child_fin = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(child_fin, 0x0c, 0x2c) != 0u &&
            navIsCurrentChild(this, move_str) != 0u &&
            botw::abi::call<u32>(0x027827b8u, this) == 0u) {
            restart_move = true;
        }
        if (!restart_move) {
            detail::setFailed(this);
            return;
        }

        if (detail::readField<s32>(detail::ptrOf(mNavMeshRequest), 4) != 0) {
            navResetRepathTimer(this, detail::ptrOf(mRepathTime_s));
            botw::abi::call<void>(0x02781bb0u, this);
            void* target_pos = detail::vcallAt<void*>(this, 0x0c, 0x114);
            botw::abi::call<void>(0x027819f4u, this, target_pos);
            auto* prop_child = vcallGetCurrentChild();
            void* prop_pos = detail::vcallAt<void*>(this, 0x0c, 0x114);
            navPropagateTargetPos(prop_child, prop_pos);
        }
        return;
    }

    if (!is_moving) {
        navHandleNonMovingChild(this, detail::ptrOf(mIsLastLineReachCheck_s));
        return;
    }

    auto* active_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(active_child, 0x0c, 0x34) != 0u &&
        botw::abi::call<u32>(0x027827b8u, this) != 0u) {
        const u32 reached = botw::abi::call<u32>(0x0278218cu, this);
        if ((!detail::readBool(*detail::ptrOf(mIsLastLineReachCheck_s)) ||
             detail::vcallAt<u32>(this, 0x0c, 0x124) != 0u) &&
            reached != 0u) {
            detail::setFinished(this);
            return;
        }
        botw::GuestLocal<std::array<u8, 0x10u>> reach_buf{};
        if (botw::abi::call<u32>(0x02781adcu, this, reach_buf.ptr()) == 0u) {
            detail::setFailed(this);
            return;
        }
        void* req = detail::ptrOf(mNavMeshRequest);
        if (detail::readField<s32>(req, 4) == 3) {
            detail::setFinished(this);
            return;
        }
        if (detail::readField<s32>(req, 4) == -1) {
            botw::abi::call<void>(0x02781d38u, this);
            return;
        }
    }

    auto* stuck_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(stuck_child, 0x0c, 0x34) != 0u &&
        botw::abi::call<u32>(0x02781928u, this) != 0u && navIsCurrentChild(this, move_str) != 0u) {
        detail::setFailed(this);
        return;
    }

    if (detail::readField<s32>(detail::ptrOf(mNavMeshRequest), 8) == 1) {
        botw::abi::call<void>(0x0278296cu, this);
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> next_pos{};
    if (botw::abi::call<u32>(0x0278184cu, this, next_pos.ptr()) != 0u) {
        if (navIsCurrentChild(this, move_str) != 1u) {
            botw::abi::call<void>(0x027819f4u, this, next_pos.ptr());
            return;
        }
        detail::writeField<s32>(detail::ptrOf(mNavMeshRequest), 4, -1);
        navResetRepathTimer(this, detail::ptrOf(mRepathTime_s));
        auto* prop_child = vcallGetCurrentChild();
        navPropagateTargetPos(prop_child, next_pos.ptr());
        return;
    }

    if (detail::readField<s32>(detail::ptrOf(mNavMeshRequest), 4) == 2) {
        botw::abi::call<void>(0x02781470u, this);
        return;
    }

    if (detail::readField<f32>(this, 0x260) > std::numeric_limits<f32>::epsilon()) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x260));
        if (navIsCurrentChild(this, straight_str) != 0u) {
            auto* prop_child = vcallGetCurrentChild();
            void* prop_pos = detail::vcallAt<void*>(this, 0x0c, 0x114);
            navPropagateTargetPos(prop_child, prop_pos);
        }
    }
}

BOTW_EXPORT(0x02780660, &NavMoveTarget::construct);
BOTW_EXPORT(0x02780ac4, &NavMoveTarget::loadParams_);
BOTW_EXPORT(0x02780d50, &NavMoveTarget::init_);
BOTW_EXPORT(0x02782b4c, &NavMoveTarget::calc_);
BOTW_EXPORT(0x02783620, &NavMoveTarget::leave_);

BOTW_EXPORT(0x02780a88, &NavMoveTarget::isChangeable);
BOTW_EXPORT(0x02784014, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027842ec, &NavMoveTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02782028, &NavMoveTarget::enter_);

} // namespace uking::ai
