// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnchorSummon.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initSafeStringEmpty(sead::SafeString& str) {
#if BOTW_GUEST_LAYOUT
    str.mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str.mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    str.mStringTop = "";
#endif
}

template <u32 GuestAddr> const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

void* resolveHeap(sead::Heap* heap) {
    if (heap != nullptr)
        return heap;
    return botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
}

} // namespace

AnchorSummon* AnchorSummon::construct(AnchorSummon* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AnchorSummon*>(detail::allocObject(sizeof(AnchorSummon)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::setVtable(self, 0x0c, 0x10016b60u);
    initSafeStringEmpty(self->mASName_s);
    initSafeStringEmpty(self->mSummonActor_d);
    initSafeStringEmpty(self->mSummonActorEquip1_d);
    initSafeStringEmpty(self->mSummonActorEquip2_d);
    self->mEntries.mSize = 0;
    self->mEntries.mBuffer = nullptr;
    self->mLinks.mSize = 0;
    self->mLinks.mBuffer = nullptr;
    self->mFlag48 = 0u;
    return self;
}

void AnchorSummon::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mSummonActor_d, "SummonActor");
    getDynamicParam(&mSummonActorEquip1_d, "SummonActorEquip1");
    getDynamicParam(&mSummonActorEquip2_d, "SummonActorEquip2");
}

bool AnchorSummon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487390u, 0x1048738cu, 0x10016aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10016a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10016a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016a24u>>(type);
}

void AnchorSummon::destroy(AnchorSummon* self, u32 flags) {
    if (self == nullptr)
        return;

    detail::setVtable(self, 0x0c, 0x10016b60u);

    void* entry_buf = detail::ptrOf(self->mEntries.mBuffer);
    if (entry_buf != nullptr) {
        s32 count = static_cast<s32>(self->mEntries.mSize);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(entry_buf, i * 0x20);
            detail::vcallAt<void>(elem, 0x0c, 0x0c, 2u);
            count = static_cast<s32>(self->mEntries.mSize);
            entry_buf = detail::ptrOf(self->mEntries.mBuffer);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::ptrOf(self->mEntries.mBuffer));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::ptrOf(self->mEntries.mBuffer));
        self->mEntries.mSize = 0;
        self->mEntries.mBuffer = nullptr;
    }

    void* link_buf = detail::ptrOf(self->mLinks.mBuffer);
    if (link_buf != nullptr) {
        s32 count = static_cast<s32>(self->mLinks.mSize);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::fieldPtr(link_buf, i * 0x08);
            if (elem != nullptr)
                botw::abi::call<void>(0x0378c734u, elem);
            count = static_cast<s32>(self->mLinks.mSize);
            link_buf = detail::ptrOf(self->mLinks.mBuffer);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::ptrOf(self->mLinks.mBuffer));
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::ptrOf(self->mLinks.mBuffer));
        self->mLinks.mSize = 0;
        self->mLinks.mBuffer = nullptr;
    }

    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool AnchorSummon::init_(sead::Heap* heap) {
    s32 match_count = 0;
    void* actor = detail::ptrOf(mActor);
    void* ext = detail::readPtr(actor, 0x4fc);
    void* link_list = ext != nullptr ? detail::readPtr(ext, 0x28) : nullptr;
    if (link_list != nullptr) {
        const u32 list_size = detail::readField<u32>(link_list, 0x8);
        void* list_buf = detail::readPtr(link_list, 0x0c);
        if (static_cast<s32>(list_size) > 0) {
            const botw::GuestLocal<sead::SafeString> target_key{
                sead::SafeString(rodataStr<0x10016ac4u>(""))};
            for (u32 i = 0; i < list_size; ++i) {
                void* item = i < list_size ? detail::readPtr(list_buf, static_cast<s32>(i * 4u))
                                           : detail::readPtr(list_buf, 0);
                const char* cstr = botw::abi::call<const char*>(0x031378ecu, item);
                const botw::GuestLocal<sead::SafeString> item_key{sead::SafeString(cstr)};
                if (item_key->isEqual(*target_key))
                    ++match_count;
            }
        }
    }

    if (match_count > 0) {
        void* alloc_heap = resolveHeap(heap);
        void* buf =
            detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34, static_cast<u32>(match_count) << 5u, 4u);
        if (buf != nullptr) {
            const s32 count = match_count > 0 ? match_count : 1;
            for (s32 i = 0; i < count; ++i) {
                void* elem = detail::fieldPtr(buf, i * 0x20);
                detail::writeField<u32>(elem, 0x00, 0u);
                detail::writeField<u8>(elem, 0x08, 0u);
                detail::writeField<u32>(elem, 0x0c, 0x10016a74u);
                detail::writeField<u32>(elem, 0x04, 0x08000040u);
                detail::writeField<u32>(elem, 0x0c, 0x10016a8cu);
                void* sub = detail::fieldPtr(elem, 0x10);
                botw::abi::call<void>(0x0378dca0u, sub);
                detail::writeField<u32>(sub, 0x0c, 0u);
            }
            mEntries.mSize = match_count;
            mEntries.mBuffer = static_cast<SummonEntry*>(buf);
        }

        const s32 count = match_count > 0 ? match_count : 1;
        for (s32 i = 0; i < count; ++i) {
            SummonEntry& entry = mEntries[static_cast<u32>(i)];
#if BOTW_GUEST_LAYOUT
            detail::writeField<u32>(&entry, 0x0, mActor.raw() + 0x3d4u);
#else
            detail::writeField<u32>(&entry, 0x0, 0x3d4u);
#endif
        }

        void* link_heap = resolveHeap(heap);
        void* link_buf =
            detail::vcallAt<void*>(link_heap, 0x0c, 0x34, static_cast<u32>(match_count) << 3u, 4u);
        if (link_buf != nullptr) {
            const s32 link_cnt = match_count > 0 ? match_count : 1;
            for (s32 i = 0; i < link_cnt; ++i)
                botw::abi::call<void>(0x0378c550u, detail::fieldPtr(link_buf, i * 0x08));
            mLinks.mBuffer = static_cast<LinkEntry*>(link_buf);
            mLinks.mSize = match_count;
        }
    }

    return true;
}

void AnchorSummon::enter_(ksys::act::ai::InlineParamPack*) {
    botw::abi::call<void>(0x023fe95cu, this);
    mASName_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u,
                          detail::readGlobal<f32>(0x10016b04u));
    mFlag48 = 0u;
    mFlags.reset(Flag_Changeable);

    void* actor = detail::ptrOf(mActor);
    void* ext = detail::readPtr(actor, 0x4fc);
    void* link_list = ext != nullptr ? detail::readPtr(ext, 0x28) : nullptr;
    if (link_list == nullptr)
        return;

    const u32 list_size = detail::readField<u32>(link_list, 0x8);
    void* list_buf = detail::readPtr(link_list, 0x0c);
    if (static_cast<s32>(list_size) <= 0)
        return;

    s32 summon_idx = 0;
    const botw::GuestLocal<sead::SafeString> target_key{
        sead::SafeString(rodataStr<0x10016b08u>(""))};
    for (u32 i = 0; i < list_size; ++i) {
        void* item = i < list_size ? detail::readPtr(list_buf, static_cast<s32>(i * 4u))
                                   : detail::readPtr(list_buf, 0);
        const char* cstr = botw::abi::call<const char*>(0x031378ecu, item);
        const botw::GuestLocal<sead::SafeString> item_key{sead::SafeString(cstr)};
        if (item_key->isEqual(*target_key)) {
            void* entry = i < list_size ? detail::readPtr(list_buf, static_cast<s32>(i * 4u))
                                        : detail::readPtr(list_buf, 0);
            botw::GuestLocal<detail::LocalStorage<0x0c>> vec;
            detail::copyWords(vec.ptr(), detail::fieldPtr(entry, 0x38), 3u);
            botw::abi::call<void>(0x020bff54u, this, vec.ptr(), summon_idx);
            ++summon_idx;
        }
    }
}

void AnchorSummon::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u)
        return;

    const u32 link_count = static_cast<u32>(static_cast<s32>(mLinks.mSize));
    void* actor = detail::ptrOf(mActor);
    void* ext = detail::readPtr(actor, 0x4fc);
    void* link_list = ext != nullptr ? detail::readPtr(ext, 0x28) : nullptr;

    if (static_cast<s32>(link_count) > 0) {
        for (u32 i = 0; i < link_count; ++i) {
            LinkEntry* link = &mLinks[i];
            if (botw::abi::call<u32>(0x0378c788u, link) == 0u) {
                link = &mLinks[i];
                if (botw::abi::call<u32>(0x0378c7b0u, link) == 0u) {
                    link = &mLinks[i];
                    if (detail::readField<u32>(link, 0x0) != 0u ||
                        detail::readField<u8>(link, 0x4) != 0u) {
                        return;
                    }
                }
            } else {
                link = &mLinks[i];
                void* proc = botw::abi::call<void*>(0x0378c980u, link);
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10016a64u);
                }
                if (proc != nullptr &&
                    detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u &&
                    proc != nullptr) {
                    botw::abi::call<void>(0x0379a7a8u, proc);
                    SummonEntry* entry = &mEntries[i];
                    while (detail::readField<u32>(entry, 0x1c) == 1u) {
                    }
                    while (detail::readField<u32>(entry, 0x1c) != 0u) {
                    }
                    detail::writeField<u32>(entry, 0x1c, 1u);

                    botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(entry, 0x10), proc, 0u);
                    botw::abi::call<void>(0x02022594u);

                    while (detail::readField<u32>(entry, 0x1c) != 1u) {
                    }
                    detail::writeField<u32>(entry, 0x1c, 0u);

                    if (link_list != nullptr) {
                        const u32 list_size = detail::readField<u32>(link_list, 0x8);
                        void* list_buf = detail::readPtr(link_list, 0x0c);
                        if (static_cast<s32>(list_size) > 0) {
                            for (u32 j = 0; j < list_size; ++j) {
                                botw::GuestLocal<detail::LocalStorage<0x0c>> tmp_ref;
                                detail::writeField<u8>(tmp_ref.ptr(), 0x0, 0u);
                                detail::writeField<u32>(tmp_ref.ptr(), 0x4, 0u);
                                detail::writeField<u8>(tmp_ref.ptr(), 0x8, 0u);
                                void* item =
                                    j < list_size
                                        ? detail::readPtr(list_buf, static_cast<s32>(j * 4u))
                                        : detail::readPtr(list_buf, 0);
                                botw::abi::call<void>(0x03138570u, item, tmp_ref.ptr());
                                if (detail::readField<u32>(tmp_ref.ptr(), 0x4) != 0u) {
                                    botw::abi::call<void>(0x02b38a20u, &mEntries[i], tmp_ref.ptr(),
                                                          1u);
                                }
                                botw::abi::call<void>(0x031f9d70u, tmp_ref.ptr(), 2u);
                            }
                        }
                    }
                    mFlag48 = 1u;
                }
            }
        }
    }

    if (static_cast<u8>(mFlag48) != 0u)
        detail::setFinished(this);
    else
        detail::setFailed(this);
}

void AnchorSummon::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

BOTW_EXPORT(0x020bf90c, &AnchorSummon::construct);
BOTW_EXPORT(0x020bfbac, &AnchorSummon::init_);
BOTW_EXPORT(0x020c028c, &AnchorSummon::enter_);
BOTW_EXPORT(0x020c04e0, &AnchorSummon::calc_);
BOTW_EXPORT(0x020c07b0, &AnchorSummon::leave_);
BOTW_EXPORT(0x020c07b4, &AnchorSummon::loadParams_);

BOTW_EXPORT(0x020c0eb0, &AnchorSummon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
