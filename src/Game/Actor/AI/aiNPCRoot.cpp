// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3Fill(void* base, u32 offset, u32 val) {
    fieldAt<be<u32>>(base, offset) = val;
    fieldAt<be<u32>>(base, offset + 4u) = val;
    fieldAt<be<u32>>(base, offset + 8u) = val;
}
#endif

void initParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x027bf8d8u);
    fieldAt<be<s32>>(pack, 0x680u) = 0;
}

void finalizeParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027bf974u, 0u, 0u);
}

void copyVec3Raw(void* dst, const void* src) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x0u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x4u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x8u));
}

void initActorHandleStorage(LocalStorage<0xcu>* handle) {
    handle->raw[0] = 0u;
    fieldAt<be<u32>>(handle, 0x4u) = 0u;
    handle->raw[8] = 0u;
}

u32 acquireActorHandleFromLink(const void* link, LocalStorage<0xcu>* handle) {
    initActorHandleStorage(handle);
    if (static_cast<s32>(fieldAt<be<s32>>(link, 0x8u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle, 0u);
        return 0u;
    }
    const u32 lock = botw::abi::call<u32>(0x0378d87cu, fieldAt<be<u32>>(link, 0x4u));
    u8* actor_obj = botw::abi::call<u8*>(0x0378d8dcu, fieldAt<be<u32>>(link, 0x4u),
                                         fieldAt<be<u32>>(link, 0x8u), fieldAt<u8>(link, 0xcu));
    u32 acquired = 0u;
    if (actor_obj != nullptr) {
        if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10130d3cu;
        }
        if (virtualCall<u32>(actor_obj, 0xe8u, 0u, 0x10485cdcu) == 0u)
            actor_obj = nullptr;
        acquired = botw::abi::call<u32>(0x031f9dc0u, handle, actor_obj);
    }
    if (lock != 0u)
        botw::abi::call<void>(0x030bb69cu, lock);
    return acquired;
}

void destroyActorHandleStorage(LocalStorage<0xcu>* handle) {
    botw::abi::call<void>(0x031f9d70u, handle, 2u);
}

bool isCurrentChildByAddr(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

bool isCurrentChildRecursiveByAddr(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr(), 1u) != 0u;
}

void copySafeStringToBuf(char* dst, s32 cap, const sead::SafeString& src) {
    src.callAssureTermination();
    const char* src_cstr = src.cstr();
    if (dst == src_cstr)
        return;
    src.callAssureTermination();
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    const char* cursor = src_cstr;
    while (static_cast<u8>(*cursor) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
        ++cursor;
    }
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(0x04004fd0u, dst, src_cstr, static_cast<u32>(len), 0u);
    dst[len] = static_cast<char>(nul);
}

void clearNpcStatusString(void* npc) {
    botw::GuestLocal<sead::SafeString> empty_str(rodataStr<0x101311b4u>(""));
    copySafeStringToBuf(rawPtr(fieldAt<gptr<char>>(npc, 0x714u)),
                        static_cast<s32>(fieldAt<be<s32>>(npc, 0x71cu)), *empty_str);
}

void updateNpcModelString(void* actor, void* npc) {
    void* info = botw::abi::call<void*>(0x0294c9c8u, actor);
    if (info != nullptr && botw::abi::call<u32>(0x033a5e98u, info) != 0u) {
        const char* src = botw::abi::call<const char*>(0x033aad54u, info, actor);
        botw::GuestLocal<sead::SafeString> src_str(src);
        copySafeStringToBuf(rawPtr(fieldAt<gptr<char>>(npc, 0x688u)),
                            static_cast<s32>(fieldAt<be<s32>>(npc, 0x690u)), *src_str);
    }
}

void callSetDynamicParam(ksys::act::ai::ActionBase* target, u32 entry_addr, void* value,
                         const char* guest_key, const ksys::act::ai::GhsPmf& pmf) {
    botw::GuestLocal<sead::SafeString> key(guest_key);
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
    botw::abi::call<bool>(entry_addr, target, value, key.ptr(), pmf_copy.ptr());
}

void startInterestTimer(void* self) {
    const u32 rand_bits = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const f32 rand_unit = std::bit_cast<f32>((rand_bits >> 9) | 0x3f800000u) -
                          botw::global_at<be<f32>, 0x10131184u>();
    const f32 duration = std::fmaf(rand_unit, botw::global_at<be<f32>, 0x10131188u>(),
                                   botw::global_at<be<f32>, 0x1013118cu>());
    fieldAt<be<f32>>(self, 0x138u) = duration;
    fieldAt<be<f32>>(self, 0x13cu) = duration;
    fieldAt<be<u32>>(self, 0x140u) = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
}

bool matchesPrefix(const char* text, const char* prefix) {
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    s32 idx = 0;
    while (static_cast<u8>(prefix[idx]) != nul) {
        if (static_cast<u8>(text[idx]) != static_cast<u8>(prefix[idx]))
            return false;
        ++idx;
    }
    return true;
}

bool readActorTableFlag2c(const void* actor) {
    const void* table =
        rawPtr(fieldAt<gptr<const u8>>(rawPtr(fieldAt<gptr<const u8>>(actor, 0x39cu)), 0x78u));
    const u32 count = static_cast<u32>(fieldAt<be<u32>>(table, 0x240u));
    const u8* entries = rawPtr(fieldAt<gptr<const u8>>(table, 0x244u));
    if (count > 0x26u)
        entries += 0x26u * 4u;
    const void* entry = rawPtr(fieldAt<gptr<const u8>>(entries, 0x0u));
    return fieldAt<u8>(entry, 0x2cu) != 0u;
}

const char* readActorTableStringEc(const void* actor) {
    const void* table =
        rawPtr(fieldAt<gptr<const u8>>(rawPtr(fieldAt<gptr<const u8>>(actor, 0x39cu)), 0x78u));
    const u32 count = static_cast<u32>(fieldAt<be<u32>>(table, 0x240u));
    const u8* entries = rawPtr(fieldAt<gptr<const u8>>(table, 0x244u));
    if (count > 0x26u)
        entries += 0x26u * 4u;
    const void* entry = rawPtr(fieldAt<gptr<const u8>>(entries, 0x0u));
    return rawPtr(fieldAt<gptr<const char>>(entry, 0xecu));
}

void changeAlertChild(ksys::act::ai::Ai* self, bool use_alt, const ksys::act::BaseProcLink& link,
                      const sead::Vector3f& target_pos) {
    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initParamPack(pack.ptr());
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013125cu>(""));
        pack->addBool(use_alt, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101311d8u>(""));
        pack->addActor(link, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131218u>(""));
        pack->addVec3(target_pos, *key, -1);
    }
    aiChangeChildRaw(self, rodataStr<0x101311b8u>(""), pack.ptr());
    finalizeParamPack(pack.ptr());
}

void changeReactionChild(ksys::act::ai::Ai* self, s32 mode, bool flag, const char* name_cstr,
                         const sead::Vector3f& dir, const char* as_name_cstr) {
    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initParamPack(pack.ptr());
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101312e0u>(""));
        pack->addInt(mode, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101312b0u>(""));
        pack->addBool(flag, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131250u>(""));
        pack->addPointer(const_cast<char*>(name_cstr), *key, ksys::act::ai::AIDefParamType::String,
                         -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101312ecu>(""));
        pack->addVec3(dir, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x101312f8u>(""));
        pack->addPointer(const_cast<char*>(as_name_cstr), *key,
                         ksys::act::ai::AIDefParamType::String, -1);
    }
    aiChangeChildRaw(self, rodataStr<0x101312a4u>(""), pack.ptr());
    finalizeParamPack(pack.ptr());
}

} // namespace

NPCRoot* NPCRoot::construct(NPCRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCRoot*>(kOperatorNew, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101313c8u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    initSafeString(self, 0x28u);
    initSafeString(self, 0x30u);
    fieldAt<be<u32>>(self, 0x38u) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x54u, 3u, 0x48u, 0x027c031cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x12cu);

    const u32 val_0f90 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f90u>());
    const u32 val_0f94 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
    initVec3Fill(self, 0x138u, val_0f90);
    initVec3Fill(self, 0x144u, val_0f90);
    initVec3Fill(self, 0x150u, val_0f94);
    fieldAt<sead::Vector3f>(self, 0x15cu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();

    fieldAt<be<u32>>(self, 0x174u) = 0u;
    fieldAt<u8>(self, 0x178u) = 0u;
    fieldAt<u8>(self, 0x179u) = 0u;
    fieldAt<u8>(self, 0x17au) = 0u;
    fieldAt<u8>(self, 0x17bu) = 0u;
    fieldAt<u8>(self, 0x17cu) = 1u;
    fieldAt<be<u32>>(self, 0x18cu) = 0u;

    fieldAt<be<u32>>(self, 0x190u) = 0x10130d8cu;
    fieldAt<be<u32>>(self, 0x194u) = botw::host_to_guest(self);
    fieldAt<be<u16>>(self, 0x198u) = 0u;
    fieldAt<be<s16>>(self, 0x19au) = -1;
    fieldAt<be<u32>>(self, 0x19cu) = 0x027bdd68u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xfeeebd7fu) != 0u)
        botw::abi::call<void>(0x027b8480u, this);

    if (fieldAt<u8>(rawPtr(mActor), 0x54u) != 1u)
        fieldAt<u8>(this, 0x17cu) = 1u;

    {
        botw::GuestLocal<sead::SafeString> check_name(rodataStr<0x10131020u>(""));
        const auto* actor = rawPtr(mActor);
        const auto* actor_name =
            reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(actor) + 4u);
        if (actor_name->isEqual(*check_name)) {
            if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu))) {
                fieldAt<be<u32>>(sub38c, 0x258u) =
                    static_cast<u32>(fieldAt<be<u32>>(sub38c, 0x25cu));
            }
        }
    }

    void* npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
    if (npc == nullptr || static_cast<s32>(fieldAt<be<s32>>(npc, 0xb7cu)) != 4 ||
        static_cast<s32>(fieldAt<be<s32>>(npc, 0x8e8u)) < 3) {
        fieldAt<be<u32>>(this, 0x174u) = 0u;
        botw::abi::call<void>(0x027b8848u, this);
        virtualCall<void>(this, 0xcu, 33u);
        return;
    }

    if (void* sub404 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x404u))) {
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                              0x37u, reinterpret_cast<u8*>(sub404) + 0x160u, 0u);
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                              0x38u, reinterpret_cast<u8*>(sub404) + 0x160u, 0u);
    }

    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>()))
        botw::abi::call<void>(0x035fed0cu, mgr, rawPtr(mActor), 0u);

    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    initParamPack(pack.ptr());
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013105cu>(""));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x15cu), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131068u>(""));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0x168u), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131030u>(""));
        const f32 val_f = static_cast<f32>(static_cast<s32>(fieldAt<be<s32>>(this, 0x174u)));
        pack->addFloat(val_f, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131084u>(""));
        pack->addBool(true, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131098u>(""));
        pack->addBool(false, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013103cu>(""));
        pack->addBool(fieldAt<u8>(this, 0x17au) != 0u, *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131074u>(""));
        pack->addActor(fieldAt<ksys::act::BaseProcLink>(this, 0x3cu), *key, -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131050u>(""));
        pack->addInt(static_cast<s32>(fieldAt<be<s32>>(this, 0x18cu)), *key, -1);
    }
    aiChangeChildRaw(this, rodataStr<0x10131018u>(""), pack.ptr());
    finalizeParamPack(pack.ptr());
}

void NPCRoot::calc_() {
    void* actor = rawPtr(mActor);
    void* npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
    void* sub404 = rawPtr(fieldAt<gptr<void>>(actor, 0x404u));
    void* sub38c = rawPtr(fieldAt<gptr<void>>(actor, 0x38cu));
    if (npc == nullptr || sub404 == nullptr || sub38c == nullptr)
        return;

    botw::abi::call<void>(0x027b9414u, this);

    if (isCurrentChildByAddr(this, rodataStr<0x10131268u>(""))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
        if (virtualCall<u32>(child, 0xcu, 4u) == 0u && virtualCall<u32>(child, 0xcu, 3u) == 0u)
            return;
        virtualCall<void>(this, 0xcu, 33u);
    }

    npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
    const u32 flags_b34 = static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u));
    if (((flags_b34 >> 23) & 1u) != 0u) {
        botw::abi::call<void>(0x027b9530u, this);
        npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
        fieldAt<be<u32>>(npc, 0xb34u) =
            static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) & 0xff7fffffu;
        return;
    }
    fieldAt<be<u32>>(npc, 0xb34u) = flags_b34 & 0xff7fffffu;

    bool should_change_state = false;
    s32 target_level = 0;
    void* best_node = nullptr;

    copyVec3Raw(reinterpret_cast<u8*>(this) + 0x168u,
                botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>());
    const void* default_link = botw::abi::call<const void*>(0x037b4dd0u);
    botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x3cu, default_link);

    bool eval_interest = false;
    if (void* cur_sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu))) {
        if (void* list_1cc = rawPtr(fieldAt<gptr<void>>(cur_sub38c, 0x1ccu))) {
            void* global_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>());
            if (fieldAt<u8>(list_1cc, 0x34u) != 0u && fieldAt<u8>(this, 0x17cu) == 0u &&
                static_cast<u32>(fieldAt<be<u32>>(global_mgr, 0x175b0u)) == 0u &&
                !isCurrentChildRecursiveByAddr(this, rodataStr<0x101311b8u>(""))) {
                eval_interest = true;
            }
        }
    }

    const f32 k_zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x10130f90u>());
    const f32 k_timer_end = static_cast<f32>(botw::global_at<be<f32>, 0x10131190u>());
    bool check_active_child = false;

    if (eval_interest) {
        botw::abi::call<void>(0x027b9788u, this);
        best_node = botw::abi::call<void*>(0x027b9d28u, this);
        if (best_node == nullptr ||
            !(static_cast<f32>(fieldAt<be<f32>>(best_node, 0x98u)) > k_zero_f)) {
            fieldAt<u8>(this, 0x178u) = 0u;
            botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x48u);
        } else {
            botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x3cu,
                                  reinterpret_cast<u8*>(best_node) + 0x4u);
            fieldAt<be<u32>>(this, 0x18cu) = static_cast<u32>(fieldAt<be<u32>>(best_node, 0x34u));
            target_level = toS32(static_cast<f32>(fieldAt<be<f32>>(best_node, 0x98u)));

            if (target_level == 3) {
                if (void* list_1cc = rawPtr(fieldAt<gptr<void>>(sub38c, 0x1ccu))) {
                    const s32 count = static_cast<s32>(fieldAt<be<s32>>(list_1cc, 0x0u));
                    for (s32 idx = 0; idx < count; ++idx) {
                        void* cur_list = rawPtr(fieldAt<gptr<void>>(sub38c, 0x1ccu));
                        if (cur_list == nullptr)
                            continue;
                        const s32 cur_count = static_cast<s32>(fieldAt<be<s32>>(cur_list, 0x0u));
                        void* item = (idx < cur_count)
                                         ? botw::abi::call<void*>(0x03178318u, cur_list, idx)
                                         : nullptr;
                        if (item == nullptr)
                            continue;
                        if (toS32(static_cast<f32>(fieldAt<be<f32>>(item, 0x98u))) != 3)
                            continue;
                        botw::GuestLocal<LocalStorage<0xcu>> handle;
                        acquireActorHandleFromLink(item, handle.ptr());
                        if (botw::abi::call<u32>(0x02020f6cu, handle.ptr(), rawPtr(mActor)) != 0u)
                            best_node = item;
                        destroyActorHandleStorage(handle.ptr());
                    }
                }
            }

            bool higher_override = false;
            if (isCurrentChildByAddr(this, rodataStr<0x101311c0u>(""))) {
                auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
                if (virtualCall<u32>(child, 0xcu, 5u) != 0u &&
                    static_cast<u32>(target_level) !=
                        static_cast<u32>(fieldAt<be<u32>>(this, 0x174u)) &&
                    target_level >= 3) {
                    higher_override = true;
                }
            }

            const s32 cur_level = static_cast<s32>(fieldAt<be<s32>>(this, 0x174u));
            if (higher_override || (cur_level == 4 && target_level == 3)) {
                should_change_state = true;
            } else {
                bool strict_gt = true;
                if (fieldAt<u8>(this, 0x178u) == 0u &&
                    !isCurrentChildRecursiveByAddr(this, rodataStr<0x101311c0u>(""))) {
                    strict_gt = false;
                }
                const s32 cur_level_now = static_cast<s32>(fieldAt<be<s32>>(this, 0x174u));
                if (strict_gt ? (target_level > cur_level_now) : (target_level >= cur_level_now))
                    should_change_state = true;
            }

            fieldAt<u8>(this, 0x178u) = 1u;
            fieldAt<be<u32>>(this, 0x15cu) = static_cast<u32>(fieldAt<be<u32>>(best_node, 0x58u));
            fieldAt<be<u32>>(this, 0x160u) = static_cast<u32>(fieldAt<be<u32>>(best_node, 0x68u));
            fieldAt<be<u32>>(this, 0x164u) = static_cast<u32>(fieldAt<be<u32>>(best_node, 0x78u));

            if (should_change_state &&
                botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(best_node) + 0x4u) != 0u) {
                botw::GuestLocal<LocalStorage<0xcu>> handle;
                const u32 acquired = acquireActorHandleFromLink(best_node, handle.ptr());
                if (acquired != 0u) {
                    const void* target_pos =
                        botw::abi::call<const void*>(0x030e4334u, handle.ptr());
                    copyVec3Raw(reinterpret_cast<u8*>(this) + 0x168u, target_pos);
                }
                if (botw::abi::call<u32>(0x027b9e48u, this, best_node) == 0u) {
                    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x48u);
                } else {
                    botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x48u,
                                          reinterpret_cast<u8*>(best_node) + 0x4u);
                    startInterestTimer(this);
                }
                destroyActorHandleStorage(handle.ptr());
            }
        }

        bool forced_state = false;
        if (static_cast<s32>(fieldAt<be<s32>>(this, 0x174u)) < 3 && target_level < 3) {
            if (void* list_1cc = rawPtr(fieldAt<gptr<void>>(sub38c, 0x1ccu))) {
                if (fieldAt<u8>(list_1cc, 0x34u) != 0u) {
                    void* sub528 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x528u));
                    if (sub528 != nullptr &&
                        static_cast<s32>(fieldAt<be<s32>>(sub528, 0x240u)) == 5 &&
                        botw::abi::call<u32>(0x027ba038u, this,
                                             reinterpret_cast<u8*>(this) + 0x15cu) != 0u) {
                        fieldAt<be<u32>>(this, 0x18cu) = 0u;
                        should_change_state = true;
                        target_level = 4;
                        fieldAt<u8>(this, 0x178u) = 1u;
                        forced_state = true;
                    } else if (botw::abi::call<u32>(0x027ba144u, this,
                                                    reinterpret_cast<u8*>(this) + 0x15cu,
                                                    reinterpret_cast<u8*>(this) + 0x3cu) != 0u &&
                               static_cast<s32>(fieldAt<be<s32>>(this, 0x174u)) <= 0 &&
                               target_level <= 0) {
                        target_level = 1;
                        fieldAt<be<u32>>(this, 0x18cu) = 0u;
                        should_change_state = true;
                        fieldAt<u8>(this, 0x178u) = 1u;
                        forced_state = true;
                    }
                }
            }
        }
        if (!forced_state && !should_change_state &&
            isCurrentChildRecursiveByAddr(this, rodataStr<0x101311c0u>(""))) {
            check_active_child = true;
        }
    } else {
        fieldAt<u8>(this, 0x178u) = 0u;
        if (isCurrentChildRecursiveByAddr(this, rodataStr<0x101311c0u>("")))
            check_active_child = true;
    }

    bool skip_waypoint_update = false;
    if (check_active_child) {
        if (best_node != nullptr && botw::abi::call<u32>(0x027b9e48u, this, best_node) != 0u) {
            bool restart_timer = false;
            if (botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(this) + 0x48u,
                                     reinterpret_cast<u8*>(best_node) + 0x4u) == 0u) {
                restart_timer = true;
            } else {
                const void* cur_ref = botw::abi::call<const void*>(0x02b62ba8u);
                if (botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(this) + 0x48u,
                                         cur_ref) != 0u &&
                    botw::abi::call<u32>(0x027ba284u, this) == 0u) {
                    restart_timer = true;
                }
            }
            if (restart_timer) {
                botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x48u,
                                      reinterpret_cast<u8*>(best_node) + 0x4u);
                startInterestTimer(this);
            }
            if (botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(this) + 0x48u,
                                     reinterpret_cast<u8*>(best_node) + 0x4u) != 0u) {
                botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x138u);
                if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x138u)) > k_timer_end)) {
                    botw::abi::call<void>(0x027ba598u, this, reinterpret_cast<u8*>(this) + 0x48u);
                    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
                    botw::GuestLocal<u8> flag_true(1u);
                    const ksys::act::ai::GhsPmf pmf_bool{0, -1, 0x027bf884u};
                    callSetDynamicParam(child, 0x027bfe00u, flag_true.ptr(),
                                        rodataStr<0x10131278u>(""), pmf_bool);
                }
            }
        } else {
            void* global_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>());
            if (static_cast<u32>(fieldAt<be<u32>>(global_mgr, 0x175b0u)) == 0u)
                botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x48u);
        }

        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
        if (virtualCall<u32>(child, 0xcu, 4u) != 0u || virtualCall<u32>(child, 0xcu, 3u) != 0u) {
            if (void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u))) {
                botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(cur_npc) + 0xb1cu);
                clearNpcStatusString(cur_npc);
                fieldAt<be<s32>>(cur_npc, 0x8e8u) = 0;
            }
            fieldAt<be<s32>>(this, 0x174u) = 0;
            virtualCall<void>(this, 0xcu, 33u);
            skip_waypoint_update = true;
        } else {
            if (((static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x38u)), 0xb34u)) >>
                  27) &
                 1u) != 0u &&
                target_level > 0) {
                target_level = 4;
            }
            if (botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x3cu) != 0u) {
                botw::abi::call<void>(0x02b41b24u, rawPtr(mActor),
                                      reinterpret_cast<u8*>(this) + 0x3cu);
            } else {
                botw::abi::call<void>(0x02b41a80u, rawPtr(mActor),
                                      reinterpret_cast<u8*>(this) + 0x15cu);
            }
            const ksys::act::ai::GhsPmf pmf_vec3{0, -1, 0x027bf81cu};
            const ksys::act::ai::GhsPmf pmf_float{0, -1, 0x027bf7c8u};
            const ksys::act::ai::GhsPmf pmf_actor{0, -1, 0x030ec3d8u};
            const ksys::act::ai::GhsPmf pmf_int{0, -1, 0x027bf774u};
            callSetDynamicParam(virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u),
                                0x027bfcb4u, reinterpret_cast<u8*>(this) + 0x15cu,
                                rodataStr<0x10131218u>(""), pmf_vec3);
            callSetDynamicParam(virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u),
                                0x027bfcb4u, reinterpret_cast<u8*>(this) + 0x168u,
                                rodataStr<0x10131224u>(""), pmf_vec3);
            botw::GuestLocal<be<f32>> level_f(static_cast<f32>(target_level));
            callSetDynamicParam(virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u),
                                0x027bfb68u, level_f.ptr(), rodataStr<0x101311e0u>(""), pmf_float);
            callSetDynamicParam(virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u),
                                0x027bff4cu, reinterpret_cast<u8*>(this) + 0x3cu,
                                rodataStr<0x10131230u>(""), pmf_actor);
            botw::GuestLocal<be<s32>> extra_id(static_cast<s32>(fieldAt<be<s32>>(this, 0x18cu)));
            callSetDynamicParam(virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u),
                                0x027bfa1cu, extra_id.ptr(), rodataStr<0x101311ecu>(""), pmf_int);
            skip_waypoint_update = true;
        }
    }

    if (!skip_waypoint_update && fieldAt<u8>(this, 0x178u) != 0u) {
        fieldAt<be<s32>>(this, 0x174u) = target_level;
        botw::GuestLocal<sead::FixedSafeString<64>> status_str(0x10130c7cu);
        void* sub390 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
        virtualCall<void>(sub390, 0xcu, 20u, status_str.ptr(), 0u);

        if (void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u))) {
            const u32 cur_flags = static_cast<u32>(fieldAt<be<u32>>(cur_npc, 0xb34u));
            const s32 state = static_cast<s32>(fieldAt<be<s32>>(this, 0x174u));
            if (((cur_flags >> 27) & 1u) != 0u && state > 0) {
                fieldAt<be<s32>>(this, 0x174u) = 4;
                updateNpcModelString(rawPtr(mActor), cur_npc);
            } else if (state == 3 || state == 5) {
                botw::GuestLocal<sead::SafeString> empty_str(rodataStr<0x101311b4u>(""));
                copySafeStringToBuf(rawPtr(fieldAt<gptr<char>>(cur_npc, 0x688u)),
                                    static_cast<s32>(fieldAt<be<s32>>(cur_npc, 0x690u)),
                                    *empty_str);
            } else {
                updateNpcModelString(rawPtr(mActor), cur_npc);
            }

            if (best_node != nullptr &&
                botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(best_node) + 0x4u) != 0u) {
                botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(cur_npc) + 0xb1cu,
                                      reinterpret_cast<u8*>(best_node) + 0x4u);
            }

            {
                botw::GuestLocal<sead::SafeString> key_11c0(rodataStr<0x101311c0u>(""));
                if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_11c0.ptr()) != 1u) {
                    fieldAt<u8>(this, 0x179u) = 1u;
                    if (isCurrentChildByAddr(this, rodataStr<0x10131284u>(""))) {
                        copySafeStringToBuf(rawPtr(fieldAt<gptr<char>>(cur_npc, 0x714u)),
                                            static_cast<s32>(fieldAt<be<s32>>(cur_npc, 0x71cu)),
                                            *status_str);
                    }
                    const void* info = virtualCall<const void*>(cur_npc, 0xe8u, 97u);
                    fieldAt<u8>(this, 0x17au) = fieldAt<u8>(info, 0xcu);
                }
            }

            {
                botw::GuestLocal<sead::SafeString> empty_str(rodataStr<0x101311b4u>(""));
                botw::abi::call<void>(0x030b0cb8u, reinterpret_cast<u8*>(sub404) + 0x60u,
                                      empty_str.ptr());
                botw::abi::call<void>(0x027beba0u, empty_str.ptr(), 2u);
            }
            fieldAt<be<u32>>(cur_npc, 0xb80u) = 0u;
            botw::abi::call<void>(0x027beff0u, reinterpret_cast<u8*>(cur_npc) + 0xb34u, 20u, 0u);
            botw::abi::call<void>(0x027beff0u, reinterpret_cast<u8*>(cur_npc) + 0xb34u, 19u, 0u);
            fieldAt<be<u32>>(cur_npc, 0x8e8u) = static_cast<u32>(fieldAt<be<u32>>(this, 0x174u));
            if (botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x3cu) != 0u) {
                botw::abi::call<void>(0x02b41b24u, rawPtr(mActor),
                                      reinterpret_cast<u8*>(this) + 0x3cu);
            } else {
                botw::abi::call<void>(0x02b41a80u, rawPtr(mActor),
                                      reinterpret_cast<u8*>(this) + 0x15cu);
            }
        }

        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>()))
            botw::abi::call<void>(0x035fed0cu, mgr, rawPtr(mActor), 0u);

        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initParamPack(pack.ptr());
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131218u>(""));
            pack->addVec3(fieldAt<sead::Vector3f>(this, 0x15cu), *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131224u>(""));
            pack->addVec3(fieldAt<sead::Vector3f>(this, 0x168u), *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101311e0u>(""));
            pack->addFloat(static_cast<f32>(static_cast<s32>(fieldAt<be<s32>>(this, 0x174u))), *key,
                           -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131290u>(""));
            pack->addBool(false, *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131278u>(""));
            pack->addBool(false, *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101311f8u>(""));
            pack->addBool(fieldAt<u8>(this, 0x17au) != 0u, *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131230u>(""));
            pack->addActor(fieldAt<ksys::act::BaseProcLink>(this, 0x3cu), *key, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x101311ecu>(""));
            pack->addInt(static_cast<s32>(fieldAt<be<s32>>(this, 0x18cu)), *key, -1);
        }
        aiChangeChildRaw(this, rodataStr<0x101311c0u>(""), pack.ptr());
        finalizeParamPack(pack.ptr());
    }

    bool near_waypoint = false;
    bool has_table_flag = false;
    void* waypoint = botw::abi::call<void*>(0x027c0170u, sub38c, 0u);
    if (waypoint != nullptr) {
        const f32 target_x = static_cast<f32>(fieldAt<be<f32>>(waypoint, 0x58u));
        const f32 target_z = static_cast<f32>(fieldAt<be<f32>>(waypoint, 0x78u));
        if (static_cast<s32>(fieldAt<be<s32>>(waypoint, 0x40u)) > 1) {
            const void* cur_actor = rawPtr(mActor);
            const f32 dx = static_cast<f32>(fieldAt<be<f32>>(cur_actor, 0x204u)) - target_x;
            const f32 dz = static_cast<f32>(fieldAt<be<f32>>(cur_actor, 0x224u)) - target_z;
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            const f32 inv_len = dist_sq > k_zero_f ? invSqrt(dist_sq) : k_zero_f;
            if (inv_len * dist_sq < static_cast<f32>(botw::global_at<be<f32>, 0x10131000u>())) {
                near_waypoint = true;
                botw::GuestLocal<LocalStorage<0xcu>> handle;
                initActorHandleStorage(handle.ptr());
                botw::abi::call<void>(0x027bf4c0u, reinterpret_cast<u8*>(waypoint) + 0x4u,
                                      handle.ptr());
                if (botw::abi::call<u32>(0x02d3e248u, handle.ptr()) != 0u) {
                    if (readActorTableFlag2c(rawPtr(mActor)))
                        has_table_flag = true;
                    else
                        near_waypoint = false;
                }
                destroyActorHandleStorage(handle.ptr());
            }
        }
    }

    botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x150u);
    if (!near_waypoint &&
        botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x12cu) != 0u &&
        !(static_cast<f32>(fieldAt<be<f32>>(this, 0x150u)) > k_timer_end)) {
        botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x12cu);
    }

    if (isCurrentChildByAddr(this, rodataStr<0x101312a4u>(""))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
        if (virtualCall<u32>(child, 0xcu, 4u) != 0u) {
            if (void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u)))
                clearNpcStatusString(cur_npc);
            fieldAt<u8>(this, 0x17bu) = 0u;
            virtualCall<void>(this, 0xcu, 33u);
        } else if (fieldAt<u8>(this, 0x17bu) != 0u) {
            botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x144u);
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x144u)) > k_timer_end)) {
                fieldAt<u8>(this, 0x17bu) = 0u;
                if (void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u)))
                    clearNpcStatusString(cur_npc);
                virtualCall<void>(this, 0xcu, 33u);
            }
        }
        auto* next_child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
        botw::GuestLocal<u8> near_byte(near_waypoint ? 1u : 0u);
        botw::GuestLocal<LocalStorage<0x8u>> pmf_buf;
        fieldAt<be<u32>>(pmf_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10130bb0u>());
        fieldAt<be<u32>>(pmf_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10130bb4u>());
        botw::GuestLocal<sead::SafeString> key_12b0(rodataStr<0x101312b0u>(""));
        botw::abi::call<bool>(0x027bfe00u, next_child, near_byte.ptr(), key_12b0.ptr(),
                              pmf_buf.ptr());
    } else if (!isCurrentChildByAddr(this, rodataStr<0x101311c0u>("")) &&
               isCurrentChildRecursiveByAddr(this, rodataStr<0x101311b8u>("")) &&
               botw::abi::call<u32>(0x0294c68cu, rawPtr(mActor)) != 0u) {
        botw::GuestLocal<LocalStorage<0x24u>> move_info;
        botw::GuestLocal<be<f32>> hit_speed(k_zero_f);
        const u32 move_hit =
            botw::abi::call<u32>(0x027b8f44u, this, move_info.ptr(), hit_speed.ptr());
        botw::GuestLocal<sead::FixedSafeString<64>> status_str(0x10130c7cu);
        void* sub390 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
        virtualCall<void>(sub390, 0xcu, 20u, status_str.ptr(), 0u);

        const u32 npc_flags =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x38u)), 0xb34u));
        const bool skip_hit = ((npc_flags >> 8) & 1u) != 0u;
        if (!skip_hit &&
            (move_hit != 0u || botw::abi::call<u32>(0x027ba7d8u, this, move_info.ptr()) != 0u)) {
            void* cur_actor = rawPtr(mActor);
            const auto* as_slot2 = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, rawPtr(fieldAt<gptr<void>>(cur_actor, 0x394u)), 2u, 0u);
            botw::GuestLocal<sead::SafeString> slot2_copy(as_slot2->cstr());
            botw::GuestLocal<sead::SafeString> pat_1240(rodataStr<0x10131240u>(""));
            bool should_react = false;
            if (botw::abi::call<u32>(0x027bec40u, slot2_copy.ptr(), pat_1240.ptr()) == 0u) {
                const u32 cur_flags = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x38u)), 0xb34u));
                if (((cur_flags >> 27) & 1u) == 0u) {
                    should_react = true;
                } else {
                    const auto* as_slot0 = botw::abi::call<const sead::SafeString*>(
                        0x0370e458u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 0u, 0u);
                    botw::GuestLocal<sead::SafeString> pat_11a0(rodataStr<0x101311a0u>(""));
                    if (botw::abi::call<u32>(0x027bec40u, as_slot0, pat_11a0.ptr()) == 0u)
                        should_react = true;
                }
            }

            if (should_react) {
                cur_actor = rawPtr(mActor);
                botw::GuestLocal<sead::Vector3f> flat_front;
                flat_front->x = fieldAt<be<f32>>(cur_actor, 0x200u);
                flat_front->y = k_zero_f;
                flat_front->z = fieldAt<be<f32>>(cur_actor, 0x220u);

                botw::GuestLocal<sead::Vector3f> flat_delta;
                flat_delta->x = static_cast<f32>(fieldAt<be<f32>>(move_info.ptr(), 0x0u)) -
                                static_cast<f32>(fieldAt<be<f32>>(cur_actor, 0x204u));
                flat_delta->y = k_zero_f;
                flat_delta->z = static_cast<f32>(fieldAt<be<f32>>(move_info.ptr(), 0x8u)) -
                                static_cast<f32>(fieldAt<be<f32>>(cur_actor, 0x224u));

                botw::GuestLocal<sead::Vector3f> axis_out;
                botw::GuestLocal<be<f32>> angle_out;
                botw::abi::call<void>(0x037cd9b8u, axis_out.ptr(), angle_out.ptr(),
                                      flat_front.ptr(), flat_delta.ptr(),
                                      botw::global_ptr_at<sead::Vector3f, 0x10549de8u>());
                const f32 angle_deg = static_cast<f32>(*angle_out) *
                                      static_cast<f32>(botw::global_at<be<f32>, 0x10131194u>());
                botw::abi::call<void>(0x03713060u, rawPtr(fieldAt<gptr<void>>(cur_actor, 0x394u)),
                                      9u, 0u, angle_deg * static_cast<f32>(axis_out->y));

                const f32 slot10_speed =
                    move_hit != 0u ? static_cast<f32>(*hit_speed)
                                   : static_cast<f32>(botw::global_at<be<f32>, 0x10131134u>());
                botw::abi::call<void>(0x03713060u,
                                      rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 10u, 0u,
                                      slot10_speed);
                const auto* as_slot0_ptr = botw::abi::call<const sead::SafeString*>(
                    0x0370e458u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 0u, 0u);
                botw::GuestLocal<sead::SafeString> as_name(as_slot0_ptr->cstr());

                if (move_hit != 0u) {
                    const f32 threshold =
                        static_cast<f32>(fieldAt<be<f32>>(rawPtr(mPlayerHitVelocity_s), 0x0u));
                    bool play_upper = false;
                    if (static_cast<f32>(*hit_speed) < threshold ||
                        ((static_cast<u32>(
                              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x38u)), 0xb34u)) >>
                          27) &
                         1u) != 0u) {
                        botw::GuestLocal<sead::SafeString> pat_11c8(rodataStr<0x101311c8u>(""));
                        botw::GuestLocal<sead::SafeString> pat_11a0(rodataStr<0x101311a0u>(""));
                        if (botw::abi::call<u32>(0x027bec40u, as_name.ptr(), pat_11c8.ptr()) !=
                                0u ||
                            botw::abi::call<u32>(0x027bec40u, as_name.ptr(), pat_11a0.ptr()) !=
                                0u) {
                            play_upper = true;
                        }
                    }

                    if (play_upper) {
                        botw::GuestLocal<sead::SafeString> pat_12c4(rodataStr<0x101312c4u>(""));
                        if (!as_name->isEqual(*pat_12c4)) {
                            if (void* sub330 =
                                    rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u))) {
                                botw::GuestLocal<sead::SafeString> bone_name(
                                    rodataStr<0x10131198u>(""));
                                botw::GuestLocal<be<s32>> bone_idx(
                                    botw::abi::call<s32>(0x03985f28u, sub330, bone_name.ptr()));
                                void* sub394 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
                                botw::abi::call<void>(0x037114d0u, sub394, 0u);
                                void* sub98 = rawPtr(fieldAt<gptr<void>>(sub394, 0x98u));
                                botw::abi::call<void>(0x03718858u, sub98, bone_idx.ptr(), 3u, 1u);
                                botw::abi::call<void>(0x03717e4cu, sub98, 0u);
                            }
                            botw::GuestLocal<sead::SafeString> local_as(
                                rawPtr(mStaggerUpperASName_s.mStringTop));
                            botw::GuestLocal<sead::SafeString> pat_11a0(rodataStr<0x101311a0u>(""));
                            if (botw::abi::call<u32>(0x027bec40u, as_name.ptr(), pat_11a0.ptr()) !=
                                0u) {
                                botw::abi::call<void>(0x030b0cb8u, local_as.ptr(),
                                                      &mStaggerUpperRunASName_s);
                            }
                            const f32 blend =
                                static_cast<f32>(botw::global_at<be<f32>, 0x10130f94u>());
                            botw::abi::call<void>(
                                0x0370dcf8u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                local_as.ptr(), 2u, 0u, 1u, blend, blend);
                        }
                    } else {
                        const f32 threshold_low =
                            static_cast<f32>(fieldAt<be<f32>>(rawPtr(mPlayerHitVelocity_s), 0x0u));
                        bool skip_prefix = false;
                        if (static_cast<f32>(*hit_speed) < threshold_low) {
                            const char* actor_cstr =
                                rawPtr(fieldAt<gptr<const char>>(rawPtr(mActor), 0x4u));
                            skip_prefix = matchesPrefix(actor_cstr, rodataStr<0x101312d0u>(""));
                        }
                        if (!skip_prefix) {
                            if (isCurrentChildByAddr(this, rodataStr<0x10131284u>(""))) {
                                botw::abi::call<void>(0x027beee4u,
                                                      reinterpret_cast<u8*>(rawPtr(
                                                          fieldAt<gptr<void>>(this, 0x38u))) +
                                                          0x714u,
                                                      status_str.ptr(), 0xffffffffu);
                            }
                            const auto* actor_name = reinterpret_cast<const sead::SafeString*>(
                                reinterpret_cast<const u8*>(rawPtr(mActor)) + 0x4u);
                            actor_name->callAssureTermination();
                            botw::GuestLocal<sead::Vector3f> neg_dir;
                            neg_dir->x = -static_cast<f32>(flat_delta->x);
                            neg_dir->y = -static_cast<f32>(flat_delta->y);
                            neg_dir->z = -static_cast<f32>(flat_delta->z);
                            botw::GuestLocal<sead::SafeString> empty_str(
                                rodataStr<0x101311b4u>(""));
                            empty_str->callAssureTermination();
                            changeReactionChild(this, 0, false, actor_name->cstr(), *neg_dir,
                                                empty_str->cstr());
                        }
                    }
                }
            }
        } else if (near_waypoint &&
                   botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(this) + 0x12cu,
                                        reinterpret_cast<u8*>(waypoint) + 0x4u) == 0u) {
            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            const char* str_50 = rawPtr(fieldAt<gptr<const char>>(sub404, 0x50u));
            const char* str_60 = rawPtr(fieldAt<gptr<const char>>(sub404, 0x60u));
            const bool suppress = matchesPrefix(str_50, rodataStr<0x101311a4u>("")) &&
                                  static_cast<u8>(str_60[0]) != nul;
            if (!suppress) {
                fieldAt<u8>(this, 0x17bu) = 1u;
                botw::abi::call<void>(0x0378dc60u, reinterpret_cast<u8*>(this) + 0x12cu,
                                      reinterpret_cast<u8*>(waypoint) + 0x4u);
                const u32 rand_bits = botw::abi::call<u32>(0x030c499cu, globalRandom());
                const f32 rand_unit = std::bit_cast<f32>((rand_bits >> 9) | 0x3f800000u) -
                                      static_cast<f32>(botw::global_at<be<f32>, 0x10131184u>());
                const f32 release_time = static_cast<f32>(
                    static_cast<s32>(fieldAt<be<s32>>(rawPtr(mReleaseInterest2Time_s), 0x0u)));
                const f32 duration =
                    std::fmaf(rand_unit, static_cast<f32>(botw::global_at<be<f32>, 0x10131188u>()),
                              release_time);
                const u32 reset_val = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
                const u32 cooldown_val = static_cast<u32>(botw::global_at<be<u32>, 0x10131004u>());
                fieldAt<be<f32>>(this, 0x144u) = duration;
                fieldAt<be<f32>>(this, 0x148u) = duration;
                fieldAt<be<u32>>(this, 0x14cu) = reset_val;
                fieldAt<be<u32>>(this, 0x150u) = cooldown_val;
                fieldAt<be<u32>>(this, 0x154u) = cooldown_val;
                fieldAt<be<u32>>(this, 0x158u) = reset_val;

                if (has_table_flag) {
                    botw::GuestLocal<LocalStorage<0xcu>> handle;
                    initActorHandleStorage(handle.ptr());
                    const u32 slot_obj = botw::abi::call<u32>(0x02b62ba8u);
                    botw::abi::call<void>(0x027bf4c0u, slot_obj, handle.ptr());
                    botw::GuestLocal<sead::SafeString> key_120c(rodataStr<0x1013120cu>(""));
                    botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), handle.ptr(),
                                          key_120c.ptr());
                    destroyActorHandleStorage(handle.ptr());
                }

                if (isCurrentChildByAddr(this, rodataStr<0x10131284u>(""))) {
                    void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
                    copySafeStringToBuf(rawPtr(fieldAt<gptr<char>>(cur_npc, 0x714u)),
                                        static_cast<s32>(fieldAt<be<s32>>(cur_npc, 0x71cu)),
                                        *status_str);
                }

                botw::GuestLocal<sead::SafeString> react_as(rodataStr<0x101311d0u>(""));
                const char* slot3b = botw::abi::call<const char*>(
                    0x03712fd0u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 0x3bu, 1u);
                botw::GuestLocal<sead::SafeString> slot3b_str(slot3b);
                if (static_cast<u8>(slot3b[0]) != nul) {
                    botw::GuestLocal<sead::SafeString> pat_11acu(rodataStr<0x101311acu>(""));
                    if (botw::abi::call<u32>(0x027bedfcu, slot3b_str.ptr(), pat_11acu.ptr(), 1u) ==
                        0u) {
                        botw::GuestLocal<sead::SafeString> empty_str(rodataStr<0x101311b4u>(""));
                        botw::abi::call<void>(0x030b0cb8u, react_as.ptr(), empty_str.ptr());
                    }
                }
                botw::GuestLocal<sead::SafeString> empty_name(rodataStr<0x101311b4u>(""));
                empty_name->callAssureTermination();
                react_as->callAssureTermination();
                changeReactionChild(this, 1, true, empty_name->cstr(),
                                    *botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(),
                                    react_as->cstr());
            }
        } else {
            void* cur_npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u));
            if (cur_npc != nullptr && static_cast<s32>(fieldAt<be<s32>>(cur_npc, 0x8e4u)) == 2) {
                fieldAt<be<s32>>(cur_npc, 0x8e4u) = 0;
                if (isCurrentChildByAddr(this, rodataStr<0x10131284u>(""))) {
                    botw::abi::call<void>(
                        0x027beee4u,
                        reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(this, 0x38u))) + 0x714u,
                        status_str.ptr(), 0xffffffffu);
                }
                auto* npc_name = reinterpret_cast<sead::SafeString*>(
                    reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(this, 0x38u))) + 0x78cu);
                npc_name->callAssureTermination();
                botw::GuestLocal<sead::SafeString> empty_str(rodataStr<0x101311b4u>(""));
                empty_str->callAssureTermination();
                changeReactionChild(this, 2, false, npc_name->cstr(),
                                    *botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(),
                                    empty_str->cstr());
            }
        }
    }

    if (isCurrentChildByAddr(this, rodataStr<0x101311b8u>(""))) {
        auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0xcu, 25u);
        if (virtualCall<u32>(child, 0xcu, 4u) != 0u)
            virtualCall<void>(this, 0xcu, 33u);
    } else {
        botw::GuestLocal<u8> flag_out(0u);
        botw::GuestLocal<sead::SafeString> flag_name(readActorTableStringEc(rawPtr(mActor)));
        const u8 nul = botw::global_at<u8, 0x10263a00u>();
        if (static_cast<u8>(flag_name->cstr()[0]) != nul) {
            void* flag_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>());
            void* flag_ctx =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(flag_mgr, 0x700u)), 0x0u));
            const u8 flag_mode = fieldAt<u8>(flag_mgr, 0x704u);
            if (botw::abi::call<u32>(0x0320fa14u, flag_ctx, flag_out.ptr(), flag_name.ptr(),
                                     flag_mode, 1u) != 0u &&
                *flag_out != 0u && sub38c != nullptr) {
                bool alert_triggered = false;
                if (void* list_1c4 = rawPtr(fieldAt<gptr<void>>(sub38c, 0x1c4u))) {
                    const s32 count = static_cast<s32>(fieldAt<be<s32>>(list_1c4, 0x0u));
                    for (s32 idx = 0; idx < count; ++idx) {
                        void* item = botw::abi::call<void*>(0x027c00e0u, sub38c, 0u, idx);
                        if (item != nullptr &&
                            static_cast<u32>(fieldAt<be<u32>>(item, 0x94u)) != 0u &&
                            botw::abi::call<u32>(0x03396390u, reinterpret_cast<u8*>(item) + 0x4u) !=
                                0u) {
                            alert_triggered = true;
                            changeAlertChild(this, false,
                                             fieldAt<ksys::act::BaseProcLink>(item, 0x4u),
                                             fieldAt<sead::Vector3f>(item, 0x7cu));
                        }
                    }
                }
                if (!alert_triggered) {
                    void* comp = botw::abi::call<void*>(0x0294f338u, rawPtr(mActor));
                    if (void* list_1c8 = rawPtr(fieldAt<gptr<void>>(sub38c, 0x1c8u))) {
                        void* elem = (static_cast<s32>(fieldAt<be<s32>>(list_1c8, 0x0u)) > 0)
                                         ? botw::abi::call<void*>(0x03178318u, list_1c8, 0u)
                                         : nullptr;
                        if (elem != nullptr) {
                            bool trigger_alt = false;
                            if (botw::abi::call<u32>(0x031766dcu, elem, 1u) != 0u ||
                                botw::abi::call<u32>(0x02498f18u, comp,
                                                     reinterpret_cast<u8*>(elem) + 0x4u, 0x6eu,
                                                     0u) == 0u) {
                                trigger_alt = true;
                            } else if (void* cur_list =
                                           rawPtr(fieldAt<gptr<void>>(sub38c, 0x1c8u))) {
                                elem = (static_cast<s32>(fieldAt<be<s32>>(cur_list, 0x0u)) > 1)
                                           ? botw::abi::call<void*>(0x03178318u, cur_list, 1u)
                                           : nullptr;
                                if (elem != nullptr)
                                    trigger_alt = true;
                            }
                            if (trigger_alt) {
                                botw::abi::call<void>(0x02498cccu, comp,
                                                      reinterpret_cast<u8*>(elem) + 0x4u, 0x6eu);
                                changeAlertChild(this, true,
                                                 fieldAt<ksys::act::BaseProcLink>(elem, 0x4u),
                                                 fieldAt<sead::Vector3f>(elem, 0x7cu));
                            }
                        }
                    }
                }
            }
        }
    }

    botw::GuestLocal<LocalStorage<0xcu>> player_handle;
    initActorHandleStorage(player_handle.ptr());
    botw::abi::call<void>(0x02d41c94u, player_handle.ptr());
    if (static_cast<u32>(fieldAt<be<u32>>(player_handle.ptr(), 0x4u)) != 0u) {
        const void* player_pos = botw::abi::call<const void*>(0x030e4334u, player_handle.ptr());
        copyVec3Raw(reinterpret_cast<u8*>(this) + 0x180u, player_pos);
    }
    fieldAt<u8>(this, 0x17cu) = 0u;
    destroyActorHandleStorage(player_handle.ptr());
}

void NPCRoot::leave_() {
    fieldAt<u8>(this, 0x17bu) = 0u;
    const auto* zero_vec = botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(this, 0x180u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x0u));
    fieldAt<be<u32>>(this, 0x184u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x4u));
    fieldAt<be<u32>>(this, 0x188u) = static_cast<u32>(fieldAt<be<u32>>(zero_vec, 0x8u));

    if (static_cast<u16>(
            fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u)), 0x16u)) != 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(this) + 0x48u) != 0u) {
        const u32 val_f94 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f94u>());
        const u32 val_f90 = static_cast<u32>(botw::global_at<be<u32>, 0x10130f90u>());
        fieldAt<be<u32>>(this, 0x138u) = val_f94;
        fieldAt<be<u32>>(this, 0x13cu) = val_f94;
        fieldAt<be<u32>>(this, 0x140u) = val_f90;
        botw::abi::call<void>(0x027ba598u, this, reinterpret_cast<u8*>(this) + 0x48u);
    }

    {
        botw::GuestLocal<sead::SafeString> pattern(rodataStr<0x10131304u>(""));
        const auto* str_ptr = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 1u, 0u);
        if (str_ptr->findIndex(*pattern) != -1)
            botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1013131cu>(""), 1u, 1u, 0u);
    }

    botw::GuestLocal<sead::SafeString> check_name(rodataStr<0x1013130cu>(""));
    const auto* actor = rawPtr(mActor);
    const auto* actor_name =
        reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(actor) + 4u);
    if (actor_name->isEqual(*check_name)) {
        if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu))) {
            fieldAt<be<u32>>(sub38c, 0x258u) =
                static_cast<u32>(fieldAt<be<u32>>(sub38c, 0x258u)) | 0x00100000u;
        }
    }
}

bool NPCRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x08000034u)
        return false;

    if (void* npc = rawPtr(fieldAt<gptr<void>>(this, 0x38u))) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1013138cu>("")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x10131384u>(""))) {
            botw::GuestLocal<sead::FixedSafeString<64>> str(0x10130c7cu);
            void* sub390 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
            virtualCall<void>(sub390, 0xcu, 20u, str.ptr(), 0u);
            char* dst = rawPtr(fieldAt<gptr<char>>(npc, 0x714u));
            str->callAssureTermination();
            const char* src = str->cstr();
            if (dst != src) {
                s32 len = str->calcLength();
                const s32 cap = static_cast<s32>(fieldAt<be<s32>>(npc, 0x71cu));
                if (len >= cap)
                    len = cap - 1;
                botw::abi::call<void>(0x04004fd0u, dst, src, static_cast<u32>(len), 0u);
                dst[len] = '\0';
            }
        }
        setRootAiFlag(5u);
    }
    aiChangeChildRaw(this, rodataStr<0x10131398u>(""), nullptr);
    return true;
}

void NPCRoot::onPreDelete() { botw::abi::call<void>(0x02b4199cu, rawPtr(mActor)); }

void NPCRoot::loadParams_() {
    getStaticParam(&mReleaseInterest2Time_s, "ReleaseInterest2Time");
    getStaticParam(&mPlayerHitVelocity_s, "PlayerHitVelocity");
    getStaticParam(&mStaggerUpperASName_s, "StaggerUpperASName");
    getStaticParam(&mStaggerUpperRunASName_s, "StaggerUpperRunASName");
}

bool NPCRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10130cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10130cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130bd4u>>(type);
}

bool NPCRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027b80bc, &NPCRoot::construct);
BOTW_EXPORT(0x027b8bcc, &NPCRoot::enter_);
BOTW_EXPORT(0x027ba8d0, &NPCRoot::calc_);
BOTW_EXPORT(0x027bd778, &NPCRoot::leave_);
BOTW_EXPORT(0x027bdaac, &NPCRoot::loadParams_);
BOTW_EXPORT(0x027bdb60, &NPCRoot::handleMessage_);

BOTW_EXPORT(0x027c0098, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c0260, &NPCRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027c04cc, &NPCRoot::hasPreDeleteCb);

BOTW_EXPORT(0x027bdd60, &NPCRoot::onPreDelete);

} // namespace uking::ai
