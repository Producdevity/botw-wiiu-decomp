// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRoam.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

using NpcActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10130980u>;

[[maybe_unused]] s32 calcSafeStringLength(const char* str, u8 null_ch) {
    if (static_cast<u8>(str[0]) == null_ch)
        return 0;
    s32 len = 0;
    do {
        ++len;
        if (len > 0x80000)
            return 0;
        ++str;
    } while (static_cast<u8>(str[0]) != null_ch);
    return len;
}

[[maybe_unused]] void copyToBufferedString(sead::BufferedSafeString* dst,
                                           const sead::SafeString* src, u8 null_ch) {
    char* dst_buf = const_cast<char*>(rawPtr(dst->mStringTop));
    src->callAssureTermination();
    const char* src_buf = rawPtr(src->mStringTop);
    if (dst_buf == src_buf)
        return;
    src->callAssureTermination();
    s32 len = calcSafeStringLength(rawPtr(src->mStringTop), null_ch);
    const s32 buf_size = static_cast<s32>(dst->mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, len, 0u);
    dst_buf[len] = static_cast<char>(null_ch);
}

} // namespace

NPCRoam* NPCRoam::construct(NPCRoam* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCRoam*>(kOperatorNew, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10130a9cu);
    self->mWaitFrame_s = nullptr;
    self->mWaitFrameRand_s = nullptr;
    self->mRadius_s = nullptr;
    self->mWalkDistMin_s = nullptr;
    self->mWalkDistMax_s = nullptr;
    self->mWaitASName_d.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    self->mWaitASName_d.mVtable = gptr<const void>::from_raw(0x10263910u);
    self->mBasisPos_d = nullptr;

    auto* walk_as = &fieldAt<sead::FixedSafeString<32>>(self, 0x4cu);
    walk_as->mStringTop = walk_as->mBuffer;
    walk_as->mVtable = gptr<const void>::from_raw(0x10263950u);
    walk_as->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, walk_as);
    walk_as->mVtable = gptr<const void>::from_raw(0x101308f8u);
    walk_as->mBuffer[0] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
    walk_as->mVtable = gptr<const void>::from_raw(0x10130928u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool NPCRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cea0u, 0x1048cea4u, 0x101308e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101308d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101308c8u>>(type);
}

bool NPCRoam::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void NPCRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* npc = dynamicCast<NpcActorTypeNode>(rawPtr(mActor), 0xe8u)) {
        fieldAt<be<u32>>(npc, 0xb34u) = static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) | 0x200u;
    }

    auto* walk_as = &fieldAt<sead::BufferedSafeString>(this, 0x4cu);
    const u8 null_ch = botw::global_at<u8, 0x10263a00u>();
    copyToBufferedString(walk_as, &mWaitASName_d, null_ch);

    botw::GuestLocal<sead::SafeString> walk_suffix(rodataStr<0x101309c8u>("Walk"));
    char* dst_buf = const_cast<char*>(rawPtr(walk_as->mStringTop));
    walk_as->callAssureTermination();
    const s32 cur_len = calcSafeStringLength(rawPtr(walk_as->mStringTop), null_ch);
    const s32 append_pos = (cur_len < 0) ? 0 : cur_len;

    walk_suffix->callAssureTermination();
    s32 add_len = calcSafeStringLength(rawPtr(walk_suffix->mStringTop), null_ch);
    const s32 avail = static_cast<s32>(walk_as->mBufferSize) - append_pos;
    if (add_len >= avail)
        add_len = avail - 1;
    if (add_len > 0) {
        walk_suffix->callAssureTermination();
        botw::abi::call<void>(0x04004fd0u, dst_buf + append_pos, rawPtr(walk_suffix->mStringTop),
                              add_len, 0u);
        if (append_pos + add_len > cur_len)
            dst_buf[append_pos + add_len] = static_cast<char>(null_ch);
    }

    void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    if (!botw::abi::call<bool>(0x0370d704u, as_list, walk_as)) {
        botw::GuestLocal<sead::SafeString> fallback(rodataStr<0x101309c8u>("Walk"));
        copyToBufferedString(walk_as, fallback.ptr(), null_ch);
    }

    botw::abi::call<void>(0x027b6764u, this);
}

void NPCRoam::calc_() {
    if (aiIsChildFailed(this))
        return;

    void* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos{};
    fieldAt<be<u32>>(actor_pos.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
    fieldAt<be<u32>>(actor_pos.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
    fieldAt<be<u32>>(actor_pos.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));

    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), rawPtr(mBasisPos_d));
    const f32 max_dist = static_cast<f32>(*rawPtr(mRadius_s)) *
                         static_cast<f32>(botw::global_at<be<f32>, 0x101309fcu>());
    if (dist > max_dist) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::SafeString> key_wait(rodataStr<0x10130a00u>(""));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_wait.ptr()) != 0u) {
        if (!aiIsChildFinished(vcallGetCurrentChild())) {
            if (aiIsChildFailed(vcallGetCurrentChild()))
                setFailed();
            return;
        }

        void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
        const char* cur_as_str = cur_as->cstr();

        botw::GuestLocal<sead::SafeString> event_name(
            botw::global_at<sead::SafeString, 0x101308c0u>());
        const u32 has_event =
            botw::abi::call<u32>(0x0370f324u, as_list, 0x16u, 0u, 0u, 0u, event_name.ptr(), 1u);
        botw::GuestLocal<sead::SafeString> as_name(has_event != 0u ? cur_as_str
                                                                   : rodataStr<0x10130a24u>(""));

        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        pack->initialize();

        botw::GuestLocal<sead::SafeString> target_pos_key(rodataStr<0x10130a18u>(""));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x40u), *target_pos_key, -1);

        botw::GuestLocal<sead::SafeString> as_name_key(rodataStr<0x10130a30u>(""));
        as_name->callAssureTermination();
        pack->addPointer(const_cast<char*>(as_name->cstr()), *as_name_key,
                         ksys::act::ai::AIDefParamType::String, -1);

        aiChangeChildRaw(this, rodataStr<0x10130a08u>(""), pack.ptr());
        pack->finalize();
        return;
    }

    botw::GuestLocal<sead::SafeString> key_walk(rodataStr<0x10130a08u>(""));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_walk.ptr()) != 0u) {
        bool trigger = true;
        void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_as(rodataStr<0x10130a24u>(""));
        if (!cur_as->isEqual(*target_as) || botw::abi::call<u32>(0x037b88c4u, this, 0u, 0u) == 0u) {
            const f32 blend = static_cast<f32>(botw::global_at<be<f32>, 0x10130994u>());
            if (botw::abi::call<u32>(0x0370e3f4u, as_list, 0u, 0u, blend) == 0u)
                trigger = false;
        }
        if (trigger)
            botw::abi::call<void>(0x027b6f88u, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_other(rodataStr<0x10130a10u>(""));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_other.ptr()) != 0u) {
        if (aiIsChildFinished(vcallGetCurrentChild()))
            botw::abi::call<void>(0x027b6764u, this);
    }
}

void NPCRoam::loadParams_() {
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mWalkDistMin_s, "WalkDistMin");
    getStaticParam(&mWalkDistMax_s, "WalkDistMax");
    getDynamicParam(&mWaitASName_d, "WaitASName");
    getDynamicParam(&mBasisPos_d, "BasisPos");
}

BOTW_EXPORT(0x027b6588, &NPCRoam::construct);
BOTW_EXPORT(0x027b7e30, &NPCRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027b6708, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b675c, &NPCRoam::init_);
BOTW_EXPORT(0x027b6c54, &NPCRoam::enter_);
BOTW_EXPORT(0x027b70e0, &NPCRoam::calc_);
BOTW_EXPORT(0x027b758c, &NPCRoam::loadParams_);

} // namespace uking::ai
