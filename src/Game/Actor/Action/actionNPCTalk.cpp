// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTalk.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct NpcTalkSlotParam {
    be<u32> w0{};
    be<u32> w1{};
};
BOTW_CHECK_SIZE(NpcTalkSlotParam, 0x08);

[[maybe_unused]] s32 calcSafeStringLength(const char* s, u8 null_ch) {
    s32 len = 0;
    while (static_cast<u8>(s[len]) != null_ch) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

} // namespace

NPCTalk* NPCTalk::construct(NPCTalk* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCTalk*>(detail::allocObject(0x8cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100868dcu);

    for (s32 off = 0x10; off < 0x24; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x24; off < 0x34; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    for (s32 off = 0x34; off < 0x3c; ++off)
        detail::writeField<u8>(self, off, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);

    for (s32 off = 0x40; off < 0x50; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }

    detail::writeGuestPtr(self, 0x50, detail::guestAddrOf(self) + 0x5cu);
    detail::writeGuestPtr(self, 0x54, 0x10263910u);
    detail::writeField<u32>(self, 0x58, 0x20u);
    detail::writeGuestPtr(self, 0x54, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(self, 0x50));
    detail::writeGuestPtr(self, 0x54, 0x10086668u);
    if (auto* buf = detail::readPtr<u8>(self, 0x50))
        *buf = detail::readGlobal<u8>(0x10263a00u);
    detail::writeGuestPtr(self, 0x54, 0x10086698u);

    const u32 val_67a0 = detail::readGlobal<u32>(0x100867a0u);
    detail::writeField<u32>(self, 0x7c, val_67a0);
    detail::writeField<u32>(self, 0x80, val_67a0);
    detail::writeField<u32>(self, 0x84, val_67a0);
    detail::writeField<u32>(self, 0x88, 0u);
    return self;
}

void NPCTalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::readGlobalPtr(0x1047b054u) == nullptr) {
        detail::setFailed(this);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u8>(this, 0x37, 0u);
    detail::writeField<u8>(this, 0x34, 0u);
    detail::writeField<u8>(this, 0x38, 0u);

    if ((detail::readField<u32>(actor, 0x364) & 0x40000u) != 0u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            void* a = detail::ptrOf(mActor);
            detail::writeField<u32>(a, 0x364, detail::readField<u32>(a, 0x364) & ~0x40000u);
        } else {
            detail::writeField<u8>(this, 0x37, 1u);
        }
    } else if (void* npc = detail::readPtr(this, 0x88); npc != nullptr) {
        if ((detail::readField<u32>(npc, 0xb34) & 0x40u) == 0u) {
            botw::GuestLocal<NpcTalkSlotParam> slot_param;
            slot_param->w0 = detail::readGlobal<u32>(0x10086638u);
            slot_param->w1 = detail::readGlobal<u32>(0x1008663cu);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(actor, 0x394), 22u, 0u, 0u, 0u,
                                     slot_param.ptr(), 1u) != 0u) {
                if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                         0u, 0u) == 0u) {
                    detail::writeField<u8>(this, 0x38, 1u);
                }
            }
        }
    }

    detail::writeField<u8>(this, 0x39, 0u);
    detail::writeField<u8>(this, 0x3a, 0u);
    detail::writeField<u8>(this, 0x3b, 0u);
    detail::writeGlobal<u32>(0x10580104u, detail::readGlobal<u32>(0x10580104u) & ~2u);

    if (void* npc = detail::readPtr(this, 0x88); npc != nullptr) {
        const char* cur_state = botw::abi::call<const char*>(
            0x03712fd0u, detail::readPtr(detail::ptrOf(mActor), 0x394), 56u, 1u);
        botw::GuestLocal<sead::SafeString> state_ss(cur_state);
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(npc, 0x588), state_ss.ptr());
        void* npc2 = detail::readPtr(this, 0x88);
        detail::writeField<u32>(npc2, 0xb34, detail::readField<u32>(npc2, 0xb34) | 0x8000u);
    }

    botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x40), detail::fieldPtr(this, 0x2c));
    botw::GuestLocal<sead::SafeString> g_ss1(detail::readGlobalPtr<const char>(0x104630c8u));
    botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x48), g_ss1.ptr());

    u32 dst_raw = detail::readField<u32>(this, 0x50);
    botw::GuestLocal<sead::SafeString> g_ss2(detail::readGlobalPtr<const char>(0x104630c4u));
    g_ss2->callAssureTermination();
    u32 src_raw = detail::readField<u32>(g_ss2.ptr(), 0x0);
    u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (dst_raw != src_raw) {
        g_ss2->callAssureTermination();
        s32 len = calcSafeStringLength(g_ss2->cstr(), null_ch);
        s32 cap = detail::readField<s32>(this, 0x58);
        if (len >= cap)
            len = static_cast<s32>(static_cast<u32>(cap) - 1u);
        botw::abi::call<void>(0x0200bfccu, detail::globalPtr(dst_raw), detail::globalPtr(src_raw),
                              static_cast<u32>(len), 0u);
        detail::writeGlobal<u8>(dst_raw + static_cast<u32>(len), null_ch);
    }

    if (static_cast<u8>(detail::readPtr<const char>(this, 0x40)[0]) == null_ch) {
        botw::GuestLocal<sead::SafeString> out_as(sead::SafeString::fromGuestAddr(0x10263a00u));
        if (botw::abi::call<u32>(0x02328214u, this, out_as.ptr()) != 0u) {
            botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x40), out_as.ptr());
        } else {
            const char* fallback = botw::abi::call<const char*>(0x0232868cu, this);
            botw::GuestLocal<sead::SafeString> fb_ss(fallback);
            botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x40), fb_ss.ptr());
            void* ai_mgr = detail::readPtr(detail::ptrOf(mActor), 0x404);
            if (ai_mgr != nullptr && detail::readPtr(this, 0x88) != nullptr) {
                auto* cur_name = detail::fieldPtr<sead::SafeString>(ai_mgr, 0x60);
                botw::GuestLocal<sead::SafeString> sleep_ss(
                    sead::SafeString::fromGuestAddr(0x100867f4u));
                cur_name->callAssureTermination();
                s32 len1 = calcSafeStringLength(cur_name->cstr(), null_ch);
                sleep_ss->callAssureTermination();
                s32 len2 = calcSafeStringLength(sleep_ss->cstr(), null_ch);
                s32 diff = len1 - len2;
                bool found = false;
                if (diff >= 0) {
                    for (s32 idx = 0; idx <= diff; ++idx) {
                        botw::GuestLocal<sead::SafeString> sub_ss(cur_name->cstr() + idx);
                        sub_ss->callAssureTermination();
                        sub_ss->callAssureTermination();
                        const char* sa = sub_ss->cstr();
                        sleep_ss->callAssureTermination();
                        const char* sb = sleep_ss->cstr();
                        bool match = true;
                        if (sa != sb && len2 > 0) {
                            const char* pa = sub_ss->cstr();
                            const char* pb = sb;
                            for (s32 k = 0; k < len2; ++k) {
                                u8 ca = static_cast<u8>(pa[k]);
                                u8 cb = static_cast<u8>(pb[k]);
                                if (ca != cb) {
                                    match = false;
                                    break;
                                }
                                if (ca == null_ch)
                                    break;
                            }
                        }
                        if (match) {
                            found = true;
                            break;
                        }
                    }
                }
                if (found && static_cast<u8>(cur_name->cstr()[0]) != null_ch) {
                    void* npc3 = detail::readPtr(this, 0x88);
                    if ((detail::readField<u32>(npc3, 0xb34) & 0x100000u) == 0u) {
                        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x40),
                                              detail::globalPtr(0x10549fecu));
                        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(this, 0x48),
                                              detail::globalPtr(0x10549fecu));
                        void* npc4 = detail::readPtr(this, 0x88);
                        detail::writeField<u32>(npc4, 0xb34,
                                                detail::readField<u32>(npc4, 0xb34) | 0x40000000u);
                    }
                }
            }
        }
    }

    void* mgr = detail::readGlobalPtr(0x1046407cu);
    if (botw::abi::call<u32>(0x032bd4dcu, detail::fieldPtr(mgr, 0x74), detail::ptrOf(mActor)) ==
        0u) {
        if (void* dlg = detail::readGlobalPtr(0x1047b054u); dlg != nullptr) {
            if (botw::abi::call<u32>(0x035fd78cu, dlg) != 0u) {
                detail::writeField<u8>(this, 0x39, 1u);
                botw::abi::call<void>(0x035feca4u, dlg, 0u);
            }
        }
    }

    if (detail::readBool(*detail::ptrOf(mIsBecomingSpeaker_d))) {
        botw::abi::call<void>(0x02dc8934u, detail::readGlobalPtr(0x1046407cu),
                              detail::ptrOf(mActor));
    }
    botw::abi::call<void>(0x02b4179cu, detail::ptrOf(mActor));
}

void NPCTalk::loadParams_() {
    getStaticParam(&mIsRemainOpeningDialog_s, "IsRemainOpeningDialog");
    getStaticParam(&mMinTalkTime_s, "MinTalkTime");
    getDynamicParam(&mIsCloseMessageDialog_d, "IsCloseMessageDialog");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCTalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e28u, 0x10489e2cu, 0x10086748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086648u>>(type);
}

bool NPCTalk::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x88, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10086768u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x88, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        }
    }
}

void NPCTalk::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x03713120u, val_1, 0x42u, 14u, 0x0u);
    u32 val_2 = detail::readField<u32>(this, 0x88);
    if (val_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xb34);
    detail::writeField<u32>(detail::globalPtr(val_2), 0xb34,
                            static_cast<u32>((val_3 & 0xffff7fffu)));
    void* ptr_4 = detail::readPtr(this, 0x88);
    u32 val_5 = detail::readField<u32>(ptr_4, 0xb34);
    detail::writeField<u32>(ptr_4, 0xb34, static_cast<u32>((val_5 & 0xbfffffffu)));
}

BOTW_EXPORT(0x02327f14, &NPCTalk::construct);
BOTW_EXPORT(0x02328184, &NPCTalk::init_);
BOTW_EXPORT(0x02328978, &NPCTalk::enter_);
BOTW_EXPORT(0x0232af80, &NPCTalk::leave_);
BOTW_EXPORT(0x0232afec, &NPCTalk::loadParams_);

BOTW_EXPORT(0x02328130, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0232beec, &NPCTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
