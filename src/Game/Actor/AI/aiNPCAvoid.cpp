// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAvoid.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

NPCAvoid* NPCAvoid::construct(NPCAvoid* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCAvoid*>(kOperatorNew, 0x13cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1012d9f4u);

    for (u32 off = 0x20u; off < 0x48u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 val_d7b4 = static_cast<u32>(botw::global_at<be<u32>, 0x1012d7b4u>());
    for (u32 off = 0x48u; off < 0x78u; off += 4u)
        fieldAt<be<u32>>(self, off) = val_d7b4;

    u8* sub78 = reinterpret_cast<u8*>(self) + 0x78u;
    botw::abi::call<void>(0x030bb49cu, sub78);
    botw::abi::call<void>(0x0378dca0u, sub78 + 0x3cu);
    fieldAt<be<u32>>(sub78, 0x48u) = val_d7b4;

    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0xc4u, 10u, 0xcu, 0x02793830u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCAvoid::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    void* actor = rawPtr(mActor);
    botw::abi::call<void>(0x0294c5ccu, actor, 0u);
    botw::abi::call<void>(0x02b42d9cu, actor, reinterpret_cast<u8*>(this) + 0x78u);

    if (static_cast<u8>(*rawPtr(mIsReturnFromDemo_d)) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x02793878u);
        pack->mCount = 0;

        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012d810u));
            botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, key.ptr(), -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012d82cu));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
        }

        botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x1012d848u>(),
                              pack.ptr());
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02793914u, 0u, 0u);
        return;
    }

    botw::GuestLocal<LocalStorage<0xc>> acc{};
    auto* emitter = reinterpret_cast<be<u32>*>(rawPtr(mTerrorEmitter_d));
    if (emitter != nullptr) {
        if (static_cast<s32>(emitter[1]) == -1) {
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
        } else {
            const u32 holder = static_cast<u32>(emitter[0]);
            const s32 actor_id = static_cast<s32>(emitter[1]);
            const u8 flag_byte = *reinterpret_cast<const u8*>(emitter + 2);
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, holder);
            void* raw_actor = botw::abi::call<void*>(0x0378d8dcu, holder, actor_id, flag_byte);
            if (raw_actor != nullptr) {
                if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012d764u;
                }
                if (virtualCall<u32>(raw_actor, 0xe8u, 0u,
                                     botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                    raw_actor = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, acc.ptr(), raw_actor);
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
        }
    }

    const u32 terror_layer = static_cast<u32>(*rawPtr(mTerrorLayer_d));
    if ((terror_layer & 0x20u) != 0u) {
        if (botw::abi::call<u32>(0x027909d8u, this, rawPtr(mTargetPos_d)) == 0u) {
            botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d858u));
            botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), str.ptr());
        }
    } else if ((terror_layer & 8u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d864u));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), str.ptr());
    } else if ((terror_layer & 0x80u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d820u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    } else if ((terror_layer & 0x10u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d838u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    } else if ((terror_layer & 0x40u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d874u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    }

    botw::abi::call<void>(0x02790ab4u, this);

    if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) == 5) {
        if (void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor)); mgr != nullptr) {
            if (botw::abi::call<u32>(0x033a5e98u, mgr) != 0u) {
                void* cur_actor = rawPtr(mActor);
                botw::GuestLocal<sead::Vector3f> pos;
                pos->x = fieldAt<be<f32>>(cur_actor, 0x204u);
                pos->y = fieldAt<be<f32>>(cur_actor, 0x214u);
                pos->z = fieldAt<be<f32>>(cur_actor, 0x224u);
                const s8 flag52 = fieldAt<s8>(mgr, 0x52u);
                botw::abi::call<void>(0x033aa248u, mgr, pos.ptr(), -static_cast<s32>(flag52));
            }
        }
    }

    if (botw::global_at<be<u32>, 0x104868f4u>() == 0u) {
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012d784u;
    }
    if (void* cur_actor = rawPtr(mActor);
        cur_actor != nullptr &&
        virtualCall<u32>(cur_actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104868f8u>()) != 0u) {
        fieldAt<be<u32>>(cur_actor, 0xb7cu) = 4u;
    }

    void* sub39c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x39cu));
    void* sub78 = rawPtr(fieldAt<gptr<void>>(sub39c, 0x78u));
    const u32 arr_cnt = static_cast<u32>(fieldAt<be<u32>>(sub78, 0x240u));
    auto* entries = reinterpret_cast<gptr<void>*>(rawPtr(fieldAt<gptr<void>>(sub78, 0x244u)));
    void* entry = rawPtr(entries[arr_cnt > 0x26u ? 0x26u : 0u]);
    if (fieldAt<u8>(entry, 0xacu) == 0u && static_cast<u8>(*rawPtr(mIsSitting_d)) == 0u)
        botw::abi::call<void>(0x02790ce8u, this, rawPtr(mTargetPos_d));
    else
        botw::abi::call<void>(0x02790b20u, this);

    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
}

void NPCAvoid::loadParams_() {
    getStaticParam(&mTargetTerrorLevel_s, "TargetTerrorLevel");
    getStaticParam(&mReleaseCrouchTime_s, "ReleaseCrouchTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCAvoid::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce14u, 0x1048ce18u, 0x1012d754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d734u>>(type);
}

BOTW_EXPORT(0x02790794, &NPCAvoid::construct);
BOTW_EXPORT(0x02790f34, &NPCAvoid::enter_);
BOTW_EXPORT(0x02792ce0, &NPCAvoid::loadParams_);

BOTW_EXPORT(0x02794348, &NPCAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
