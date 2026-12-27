// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTargetMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct NpcParamEntryView {
    BOTW_PAD(0x00, 0x6c);
    be<u8> mFlag6c;
};
BOTW_CHECK_OFFSET(NpcParamEntryView, mFlag6c, 0x6c);

struct NpcParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<NpcParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(NpcParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(NpcParamSubView, mEntries, 0x244);

struct NpcParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<NpcParamSubView> mSub;
};
BOTW_CHECK_OFFSET(NpcParamHolderView, mSub, 0x78);

struct NpcMoveActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
    BOTW_PAD(0x0c, 0x390);
    gptr<NpcParamHolderView> mParamHolder;
};
BOTW_CHECK_OFFSET(NpcMoveActorView, mName, 0x04);
BOTW_CHECK_OFFSET(NpcMoveActorView, mParamHolder, 0x39c);

s32 calcSafeStringLen(const u8* str, u8 nul) {
    s32 len = 0;
    while (*str != nul) {
        ++len;
        if (len > 0x80000)
            return 0;
        ++str;
    }
    return len;
}

bool safeStringEquals(void* lhs, u32 rhs_addr, u8 nul) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_addr));
    rhs.ptr()->callAssureTermination();
    const u32 lhs_addr = detail::readField<u32>(lhs, 0x0);
    const u32 rhs_cstr_addr = detail::readField<u32>(rhs.ptr(), 0x0);
    if (lhs_addr == rhs_cstr_addr)
        return true;
    const u8* lhs_ptr = detail::globalPtr<const u8>(lhs_addr);
    const u8* rhs_ptr = detail::globalPtr<const u8>(rhs_cstr_addr);
    for (s32 i = 0; i <= 0x80000; ++i) {
        if (lhs_ptr[i] != rhs_ptr[i])
            return false;
        if (lhs_ptr[i] == nul)
            return true;
    }
    return false;
}

s32 findSubStringSafeString(void* haystack, u32 needle_addr, u8 nul) {
    detail::vcallAt<void>(haystack, 0x04, 0x1c);
    const s32 h_len = calcSafeStringLen(detail::readPtr<const u8>(haystack, 0x0), nul);
    botw::GuestLocal<sead::SafeString> needle(sead::SafeString::fromGuestAddr(needle_addr));
    needle.ptr()->callAssureTermination();
    const s32 n_len = calcSafeStringLen(detail::readPtr<const u8>(needle.ptr(), 0x0), nul);
    const s32 max_idx = h_len - n_len;
    if (max_idx < 0)
        return -1;
    const u32 h_base = detail::readField<u32>(haystack, 0x0);
    for (s32 i = 0; i <= max_idx; ++i) {
        botw::GuestLocal<detail::LocalStorage<0x08>> sub;
        detail::writeField<u32>(sub.ptr(), 0x0, h_base + static_cast<u32>(i));
        detail::writeGuestPtr(sub.ptr(), 0x4, 0x10263910u);
        botw::abi::call<void>(detail::readGlobal<u32>(0x10263910u + 0x1cu), sub.ptr());
        detail::vcallAt<void>(sub.ptr(), 0x04, 0x1c);
        needle.ptr()->callAssureTermination();
        const u32 s1_addr = detail::readField<u32>(sub.ptr(), 0x0);
        const u32 s2_addr = detail::readField<u32>(needle.ptr(), 0x0);
        if (s1_addr == s2_addr || n_len <= 0)
            return i;
        const u8* s1 = detail::globalPtr<const u8>(s1_addr);
        const u8* s2 = detail::globalPtr<const u8>(s2_addr);
        s32 rem = n_len;
        bool matched = true;
        while (true) {
            const u8 c1 = *s1;
            const u8 c2 = *s2;
            if (c1 != c2) {
                matched = false;
                break;
            }
            if (c1 == nul)
                break;
            --rem;
            if (rem == 0)
                break;
            ++s1;
            ++s2;
        }
        if (matched)
            return i;
    }
    return -1;
}

} // namespace

NPCTargetMove* NPCTargetMove::construct(NPCTargetMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCTargetMove*>(detail::allocObject(0x100u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x031162f8u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10086d40u);

    for (s32 off = 0x24; off <= 0x40; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u8>(self, 0x54, 0u);

    detail::writeGuestPtr(self, 0x58, detail::guestAddrOf(detail::fieldPtr(self, 0x64)));
    detail::writeGuestPtr(self, 0x5c, 0x10263950u);
    detail::writeField<s32>(self, 0x60, 0x20);
    botw::abi::call<void>(0x030b0fbcu, detail::fieldPtr(self, 0x58));
    detail::writeField<u8>(detail::readPtr(self, 0x58), 0x0, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(self, 0x5c, 0x10086a9cu);

    const u32 fill_word = detail::readGlobal<u32>(0x10086b34u);
    for (s32 off = 0x84; off <= 0xc8; off += 4)
        detail::writeField<u32>(self, off, fill_word);
    detail::writeField<u32>(self, 0xcc, detail::readGlobal<u32>(0x10086b38u));
    detail::writeField<u32>(self, 0xd0, detail::readGlobal<u32>(0x10086b3cu));

    detail::writeGuestPtr(self, 0xd4, 0x10086a28u);
    detail::writeGuestPtr(self, 0xd8, 0x10086a2cu);
    detail::writeGuestPtr(self, 0xdc, 0x10086a30u);
    detail::writeGuestPtr(self, 0xe0, 0x102ac7e8u);
    detail::writeGuestPtr(self, 0xe4, 0x102ac7ecu);
    detail::writeGuestPtr(self, 0xe8, 0x102ac7f0u);
    detail::writeField<u32>(self, 0xec, fill_word);
    detail::writeField<u32>(self, 0xf0, fill_word);
    detail::writeField<u32>(self, 0xf4, fill_word);

    detail::writeGuestPtr(self, 0xf8, 0x10086a34u);
    detail::writeField<u32>(self, 0xfc, fill_word);
    return self;
}

bool NPCTargetMove::init_(sead::Heap* heap) {
    (void)heap;
    if (detail::readGlobal<u32>(0x104868f4u) == 0) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x10086b14u);
    }

    void* npc = detail::ptrOf(mActor);
    if (npc != nullptr &&
        detail::vcallAt<u32>(npc, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) == 0) {
        npc = nullptr;
    }
    mNpcActor = npc;

    auto* actor = reinterpret_cast<NpcMoveActorView*>(detail::ptrOf(mActor));
    auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
    auto* entries = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 38u)
        entries += 38;

    u8 flags = static_cast<u8>(mMoveFlags);
    if (static_cast<u8>(detail::ptrOf(*entries)->mFlag6c) != 0)
        flags |= 4u;
    else
        flags &= static_cast<u8>(~4u);
    mMoveFlags = flags;

    actor = reinterpret_cast<NpcMoveActorView*>(detail::ptrOf(mActor));
    const char* name = actor->mName.cstr();
    const char* prefix = reinterpret_cast<const char*>(detail::globalPtr(0x10086b40u));
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    bool match = true;
    for (u32 i = 0; static_cast<u8>(prefix[i]) != nul; ++i) {
        if (static_cast<u8>(name[i]) != static_cast<u8>(prefix[i])) {
            match = false;
            break;
        }
    }
    if (match)
        mMoveFlags = static_cast<u8>(flags | 24u);
    return true;
}

void NPCTargetMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (void* npc = detail::ptrOf(mNpcActor)) {
        detail::writeField<u32>(npc, 0xb80, 0u);
        detail::writeField<u8>(detail::ptrOf(mNpcActor), 0x591, 0u);
        botw::GuestLocal<detail::LocalStorage<0x08>> as_key;
        detail::vcallAt<void>(this, 0x0c, 0x11c, as_key.ptr());
        const f32 dist = botw::abi::call<f32>(0x0202c418u, detail::ptrOf(mNpcActor), as_key.ptr());
        detail::writeField<f32>(this, 0xcc, dist);
    }

    void* comp_394 = detail::readPtr(detail::ptrOf(mActor), 0x394);
    void* str_obj = botw::abi::call<void*>(0x0370e458u, comp_394, 0u, 0u);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const u32 zero_bits = detail::readGlobal<u32>(0x10086b50u);
    const f32 zero_f = detail::readGlobal<f32>(0x10086b50u);
    if (detail::readField<u8>(detail::readPtr(str_obj, 0x0), 0x0) == nul) {
        botw::abi::call<void>(0x037946f0u, this, botw::global_ptr_at<const char, 0x10086bd4u>(), 0u,
                              0u, 0u, zero_f);
    }

    if (detail::readField<u8>(detail::readPtr(this, 0x10), 0x0) != 0u) {
        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<detail::LocalStorage<0x0c>> pos;
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x204));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x214));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x224));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::ptrOf(mTargetPos_d));
        const f32 goal = detail::readField<f32>(detail::ptrOf(mGoalDistance_s), 0x0) *
                         detail::readGlobal<f32>(0x10086b9cu);
        if (dist < goal) {
            detail::setFinished(this);
            return;
        }
    }

    mMoveFlags = static_cast<u8>(static_cast<u8>(mMoveFlags) & 0xfcu);
    const u32 fill_b34 = detail::readGlobal<u32>(0x10086b34u);
    const u32 fill_b3c = detail::readGlobal<u32>(0x10086b3cu);
    const u32 fill_ba0 = detail::readGlobal<u32>(0x10086ba0u);
    detail::writeField<u32>(this, 0xf4, fill_b34);
    detail::writeField<u32>(this, 0xf0, fill_b34);
    detail::writeField<u32>(this, 0xec, fill_b34);
    detail::writeField<u32>(this, 0xfc, fill_b34);
    detail::writeField<u32>(this, 0x9c, fill_b34);
    detail::writeField<u32>(this, 0xa0, fill_b34);
    detail::writeField<u32>(this, 0xa4, fill_b3c);
    detail::writeField<u32>(this, 0xa8, fill_b34);
    detail::writeField<u32>(this, 0xac, fill_b34);
    detail::writeField<u32>(this, 0xb0, fill_b3c);
    detail::writeField<u32>(this, 0xb4, zero_bits);
    detail::writeField<u32>(this, 0xb8, zero_bits);
    detail::writeField<u32>(this, 0xbc, fill_b34);
    detail::writeField<u32>(this, 0xc0, fill_ba0);
    detail::writeField<u32>(this, 0xc4, fill_ba0);
    detail::writeField<u32>(this, 0xc8, zero_bits);

    void* actor = detail::ptrOf(mActor);
    void* root_ai = detail::readPtr(actor, 0x390);
    if (((detail::readField<u16>(root_ai, 0xd0) >> 7) & 1u) != 0u) {
        botw::GuestLocal<detail::LocalStorage<0x08>> as_key;
        detail::vcallAt<void>(this, 0x0c, 0x11c, as_key.ptr());
        bool skip_timer = false;
        if (safeStringEquals(as_key.ptr(), 0x10086bf4u, nul)) {
            void* p444 = detail::readPtr(detail::ptrOf(mActor), 0x444);
            if (((detail::readField<u8>(p444, 0x6) >> 3) & 1u) != 0u)
                skip_timer = true;
        }
        if (!skip_timer) {
            u32 interval = 60u;
            if (void* p404 = detail::readPtr(detail::ptrOf(mActor), 0x404))
                interval = detail::readField<u32>(p404, 0x118);
            const f32 interval_f = static_cast<f32>(static_cast<f64>(interval));
            detail::writeField<f32>(this, 0x84, interval_f);
            detail::writeField<f32>(this, 0x88, interval_f);
            detail::writeField<u32>(this, 0x8c, zero_bits);
            botw::abi::call<void>(0x0232c488u, this);
        }
        actor = detail::ptrOf(mActor);
    } else {
        detail::writeField<u32>(this, 0x84, zero_bits);
        detail::writeField<u32>(this, 0x88, zero_bits);
        detail::writeField<u32>(this, 0x8c, fill_b34);
    }

    void* p444 = detail::readPtr(actor, 0x444);
    if (((detail::readField<u8>(p444, 0x6) >> 3) & 1u) == 0u) {
        const u32 fill_bb0 = detail::readGlobal<u32>(0x10086bb0u);
        detail::writeField<u32>(this, 0x90, fill_bb0);
        detail::writeField<u32>(this, 0x94, fill_bb0);
        detail::writeField<u32>(this, 0x98, zero_bits);
    } else {
        detail::writeField<u32>(this, 0x90, zero_bits);
        detail::writeField<u32>(this, 0x94, zero_bits);
        detail::writeField<u32>(this, 0x98, fill_b34);
    }

    botw::abi::call<void>(0x0311638cu, this, params);
    void* nav_ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (nav_ctrl == nullptr) {
        detail::setFailed(this);
        mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
        return;
    }

    botw::GuestLocal<detail::LocalStorage<0x08>> as_key;
    detail::vcallAt<void>(this, 0x0c, 0x11c, as_key.ptr());
    const bool has_substr = findSubStringSafeString(as_key.ptr(), 0x10086bc8u, nul) != -1;
    detail::writeField<u32>(this, 0xd0,
                            has_substr ? detail::readGlobal<u32>(0x10086bb4u) : fill_b34);

    f32 speed = has_substr ? detail::readField<f32>(detail::ptrOf(mRunGoalDistance_s), 0x0)
                           : detail::readField<f32>(detail::ptrOf(mGoalDistance_s), 0x0);
    detail::vcallAt<void>(this, 0x0c, 0x11c, as_key.ptr());
    if (safeStringEquals(as_key.ptr(), 0x10086bdcu, nul))
        speed = detail::readGlobal<f32>(0x10086bb8u);

    bool is_special_pair = false;
    if (safeStringEquals(detail::fieldPtr(detail::ptrOf(mActor), 0x04), 0x10086be4u, nul)) {
        void* p404 = detail::readPtr(detail::ptrOf(mActor), 0x404);
        if (safeStringEquals(detail::fieldPtr(p404, 0x50), 0x10086bccu, nul))
            is_special_pair = true;
    }
    if (is_special_pair)
        speed = detail::readGlobal<f32>(0x10086bbcu);

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<detail::LocalStorage<0x0c>> move_pos;
    detail::writeField<u32>(move_pos.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x200));
    detail::writeField<u32>(move_pos.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x210));
    detail::writeField<u32>(move_pos.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x220));
    botw::abi::call<void>(0x03467cfcu, nav_ctrl, move_pos.ptr());
    botw::abi::call<void>(0x03467784u, nav_ctrl, speed);

    bool use_bc0 = false;
    if (detail::readField<u8>(detail::ptrOf(mIsPathOptimization_s), 0x0) != 0u) {
        use_bc0 = true;
    } else if (botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0xe3b0b3f5u) != 0u) {
        use_bc0 = true;
    } else {
        botw::GuestLocal<detail::LocalStorage<0x08>> opt_key;
        detail::vcallAt<void>(this, 0x0c, 0x11c, opt_key.ptr());
        if (safeStringEquals(opt_key.ptr(), 0x10086bdcu, nul) &&
            safeStringEquals(detail::fieldPtr(detail::ptrOf(mActor), 0x04), 0x10086c00u, nul)) {
            use_bc0 = true;
        }
    }

    detail::writeField<u32>(nav_ctrl, 0x284,
                            detail::readGlobal<u32>(use_bc0 ? 0x10086bc0u : 0x10086bc4u));
    detail::writeField<u32>(nav_ctrl, 0x288,
                            detail::readField<u32>(detail::ptrOf(mDistOnFailure_s), 0x0));
    mFlags.set(ksys::act::ai::ActionBase::Flag_Changeable);
}

void NPCTargetMove::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRunGoalDistance_s, "RunGoalDistance");
    getStaticParam(&mDistOnFailure_s, "DistOnFailure");
    getStaticParam(&mIsPathOptimization_s, "IsPathOptimization");
    getStaticParam(&mIsShelterFromRain_s, "IsShelterFromRain");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool NPCTargetMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e44u, 0x10489e40u, 0x10086b24u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10086af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086a5cu>>(type);
}

BOTW_EXPORT(0x0232f5c8, &NPCTargetMove::loadParams_);

BOTW_EXPORT(0x0232bfe8, &NPCTargetMove::construct);
BOTW_EXPORT(0x0232c30c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0232c360, &NPCTargetMove::init_);
BOTW_EXPORT(0x0232c730, &NPCTargetMove::enter_);
BOTW_EXPORT(0x0232fda8, &NPCTargetMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
