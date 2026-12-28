// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTalk.h"

#include <bit>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct NpcTalkSlotParam {
    be<u32> w0{};
    be<u32> w1{};
};
BOTW_CHECK_SIZE(NpcTalkSlotParam, 0x08);

s32 calcSafeStringLength(const char* s, u8 null_ch) {
    s32 len = 0;
    while (static_cast<u8>(s[len]) != null_ch) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

bool isSafeStringEqualGuest(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 null_ch) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* const pa = lhs.cstr();
    rhs.callAssureTermination();
    const char* const pb = rhs.cstr();
    if (pa == pb)
        return true;
    for (s32 i = 0; i <= 0x80000; ++i) {
        const u8 ca = static_cast<u8>(pa[i]);
        const u8 cb = static_cast<u8>(pb[i]);
        if (ca != cb)
            return false;
        if (ca == null_ch)
            return true;
    }
    return false;
}

bool isTalkActionStateIdle(void* actor_sub, u8 null_ch) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10086640u));
    auto* cur_ss = botw::abi::call<sead::SafeString*>(0x0370e458u, actor_sub, 0u, 0u);
    if (isSafeStringEqualGuest(*cur_ss, *key, null_ch))
        return true;
    return botw::abi::call<u32>(0x0370e3bcu, actor_sub, 0u, 0u) != 0u;
}

bool matchAtOffset(const char* haystack, s32 offset, const sead::SafeString& needle, s32 needle_len,
                   u8 null_ch) {
    botw::GuestLocal<sead::SafeString> sub_ss(haystack + offset);
    sub_ss->callAssureTermination();
    sub_ss->callAssureTermination();
    needle.callAssureTermination();
    const char* const pa = sub_ss->cstr();
    const char* const pb = needle.cstr();
    if (pa == pb || needle_len <= 0)
        return true;
    for (s32 k = 0; k < needle_len; ++k) {
        const u8 ca = static_cast<u8>(pa[k]);
        const u8 cb = static_cast<u8>(pb[k]);
        if (ca != cb)
            return false;
        if (ca == null_ch)
            return true;
    }
    return true;
}

s32 findLastIndexGuest(const sead::SafeString& haystack, const sead::SafeString& needle,
                       u8 null_ch) {
    haystack.callAssureTermination();
    const s32 hay_len = calcSafeStringLength(haystack.cstr(), null_ch);
    needle.callAssureTermination();
    const s32 needle_len = calcSafeStringLength(needle.cstr(), null_ch);
    const s32 max_idx = hay_len - needle_len;
    if (max_idx < 0)
        return -1;
    for (s32 idx = max_idx; idx >= 0; --idx) {
        if (matchAtOffset(haystack.cstr(), idx, needle, needle_len, null_ch))
            return idx;
    }
    return -1;
}

s32 findFirstIndexGuest(const sead::SafeString& haystack, const sead::SafeString& needle,
                        u8 null_ch) {
    haystack.callAssureTermination();
    const s32 hay_len = calcSafeStringLength(haystack.cstr(), null_ch);
    needle.callAssureTermination();
    const s32 needle_len = calcSafeStringLength(needle.cstr(), null_ch);
    const s32 max_idx = hay_len - needle_len;
    if (max_idx < 0)
        return -1;
    for (s32 idx = 0; idx <= max_idx; ++idx) {
        if (matchAtOffset(haystack.cstr(), idx, needle, needle_len, null_ch))
            return idx;
    }
    return -1;
}

bool checkSlot22(void* actor_sub) {
    botw::GuestLocal<NpcTalkSlotParam> slot_param;
    slot_param->w0 = detail::readGlobal<u32>(0x10086638u);
    slot_param->w1 = detail::readGlobal<u32>(0x1008663cu);
    return botw::abi::call<u32>(0x0370f324u, actor_sub, 22u, 0u, 0u, 0u, slot_param.ptr(), 1u) !=
           0u;
}

void resetTalkTimer(NPCTalk* self, f32 step) {
    const u32 min_raw = detail::readField<u32>(detail::readPtr(self, 0x14), 0x0);
    const u64 conv_bits = (0x43300000ull << 32) | static_cast<u64>(min_raw ^ 0x80000000u);
#if BOTW_GUEST_LAYOUT
    const f64 bias = detail::readGlobal<f64>(0x10086838u);
#else
    const f64 bias = 4503601774854144.0;
#endif
    const f32 min_f = static_cast<f32>(std::bit_cast<f64>(conv_bits) - bias);
    detail::writeField<f32>(self, 0x7c, min_f);
    detail::writeField<f32>(self, 0x80, min_f);
    detail::writeField<f32>(self, 0x84, step);
}

void playTalkASIfReady(NPCTalk* self, f32 fade_time, u8 null_ch) {
    if (botw::abi::call<u32>(0x02b3fb24u, detail::ptrOf(self->mActor)) != 0u)
        return;
    if (static_cast<u8>(detail::readPtr<const char>(self, 0x48)[0]) == null_ch)
        return;
    detail::vcallAt<void>(detail::fieldPtr(self, 0x50), 0x4, 0x1c);
    botw::abi::call<void>(0x037946f0u, self, detail::readPtr(self, 0x50), 1u, 1u, 0u, fade_time);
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

void NPCTalk::calc_() {
    void* dlg = detail::readGlobalPtr(0x1047b054u);
    if (!dlg)
        return;

    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    const f32 zero = detail::readGlobal<f32>(0x10086828u);
    if (body != nullptr) {
        void* actor_sub = detail::readPtr(actor, 0x394);
        void* vel_src = botw::abi::call<void*>(0x0370eda4u, actor_sub);
        botw::GuestLocal<sead::Vector3f> vel{};
        detail::writeField<u32>(vel.ptr(), 0x0, detail::readField<u32>(vel_src, 0x0));
        detail::writeField<u32>(vel.ptr(), 0x4, detail::readField<u32>(vel_src, 0x4));
        detail::writeField<u32>(vel.ptr(), 0x8, detail::readField<u32>(vel_src, 0x8));

        void* npc = detail::readPtr(this, 0x88);
        if (npc != nullptr && ((detail::readField<u32>(npc, 0xb34) >> 27) & 1u) != 0u &&
            static_cast<f64>(botw::abi::call<f32>(0x03c6fcf0u, vel.ptr())) <
                static_cast<f64>(zero)) {
            botw::GuestLocal<sead::Vector3f> target_vel{};
            detail::writeField<u32>(target_vel.ptr(), 0x0, detail::readGlobal<u32>(0x10549dd0u));
            detail::writeField<u32>(target_vel.ptr(), 0x4, detail::readGlobal<u32>(0x10549dd4u));
            detail::writeField<u32>(target_vel.ptr(), 0x8, detail::readGlobal<u32>(0x10549dd8u));
            detail::writeField<u32>(target_vel.ptr(), 0x4, detail::readField<u32>(npc, 0xbdc));
            botw::abi::call<void>(0x0344ae90u, body, target_vel.ptr());

            void* pos_src = botw::abi::call<void*>(0x0370edecu, detail::readPtr(actor, 0x394));
            const f32 scale = detail::readGlobal<f32>(0x1008682cu);
            botw::GuestLocal<sead::Vector3f> scaled{};
            detail::writeField<f32>(scaled.ptr(), 0x0,
                                    detail::readField<f32>(pos_src, 0x0) * scale);
            detail::writeField<f32>(scaled.ptr(), 0x4,
                                    detail::readField<f32>(pos_src, 0x4) * scale);
            detail::writeField<f32>(scaled.ptr(), 0x8,
                                    detail::readField<f32>(pos_src, 0x8) * scale);
            botw::abi::call<void>(0x0344afc8u, body, scaled.ptr());
        } else {
            const f32 damp = detail::readGlobal<f32>(0x10086830u);
            botw::abi::call<void>(0x0330970cu, detail::readPtr(actor, 0x394), body, damp);
        }
    }

    if (detail::readField<u8>(this, 0x34) == 0u && botw::abi::call<u32>(0x035fd78cu, dlg) != 0u &&
        botw::abi::call<u32>(0x035fdce8u, dlg) != 0u &&
        botw::abi::call<u32>(0x035fdcacu, dlg) == 0u) {
        return;
    }

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0xc, 0x24) != 0u) {
        if ((detail::readField<u32>(actor, 0x364) & 0x40000u) != 0u &&
            isTalkActionStateIdle(detail::readPtr(actor, 0x394), null_ch)) {
            detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & ~0x40000u);
            botw::abi::call<void>(0x02329290u, this);
        }
        if (detail::readField<u8>(this, 0x38) != 0u) {
            void* sub = detail::readPtr(actor, 0x394);
            if (!checkSlot22(sub) ||
                botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0u) {
                detail::writeField<u8>(this, 0x38, 1u);
                botw::abi::call<void>(0x02329290u, this);
            }
        }
        return;
    }

    if (detail::readField<u8>(this, 0x3a) != 0u) {
        if (botw::abi::call<u32>(0x035fd78cu, dlg) == 0u)
            detail::setFinished(this);
        return;
    }

    if ((detail::readField<u32>(actor, 0x364) & 0x40000u) != 0u &&
        isTalkActionStateIdle(detail::readPtr(actor, 0x394), null_ch)) {
        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & ~0x40000u);
        detail::writeField<u8>(this, 0x37, 0u);
        if (detail::readField<u8>(this, 0x36) != 0u) {
            botw::abi::call<void>(0x02329290u, this);
        } else {
            botw::abi::call<void>(0x02328f00u, this);
            botw::abi::call<void>(0x02329938u, this, 0u);
        }
    }

    if (detail::readField<u8>(this, 0x38) != 0u) {
        void* sub = detail::readPtr(actor, 0x394);
        if (!checkSlot22(sub) ||
            botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(actor, 0x394), 0u, 0u) != 0u) {
            detail::writeField<u8>(this, 0x38, 0u);
            if (detail::readField<u8>(this, 0x36) != 0u) {
                botw::abi::call<void>(0x02329290u, this);
            } else {
                botw::abi::call<void>(0x02328f00u, this);
                botw::abi::call<void>(0x02329938u, this, 0u);
            }
        }
    }

    const f32 step = detail::readGlobal<f32>(0x10086804u);
    if (detail::readField<u8>(this, 0x34) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x7c));
        if (botw::abi::call<u32>(0x035fd78cu, dlg) != 0u &&
            (botw::abi::call<u32>(0x035fdcacu, dlg) != 0u ||
             (detail::readField<s32>(this, 0x3c) == 5 &&
              botw::abi::call<u32>(0x035fdce8u, dlg) != 0u))) {
            playTalkASIfReady(this, step, null_ch);
            if (detail::readBool(*detail::ptrOf(mIsCloseMessageDialog_d))) {
                detail::writeField<u8>(this, 0x3a, 1u);
                botw::abi::call<void>(0x035feca4u, dlg, actor);
                return;
            }
            detail::setFinished(this);
        }

        u32 gflag = detail::readGlobal<u32>(0x10580104u);
        if ((gflag & 2u) != 0u) {
            detail::writeField<u8>(this, 0x35, 1u);
            detail::writeField<u8>(this, 0x36, 0u);
            resetTalkTimer(this, step);
            if (detail::readField<u8>(this, 0x37) == 0u &&
                detail::readField<u8>(this, 0x38) == 0u) {
                u32 flag_arg = 0u;
                if (botw::abi::call<u32>(0x02328f00u, this) == 0u &&
                    checkSlot22(detail::readPtr(actor, 0x394))) {
                    flag_arg = 1u;
                }
                botw::abi::call<void>(0x02329938u, this, flag_arg);
            }
            gflag = detail::readGlobal<u32>(0x10580104u) & ~2u;
            detail::writeGlobal<u32>(0x10580104u, gflag);
        }

        if ((gflag & 4u) != 0u) {
            detail::writeField<u8>(this, 0x35, 0u);
            if (!(static_cast<f64>(detail::readField<f32>(this, 0x7c)) > static_cast<f64>(zero)))
                playTalkASIfReady(this, step, null_ch);
            if (detail::readField<u8>(this, 0x36) != 0u &&
                botw::abi::call<u32>(0x02b40c58u, actor) != 0u) {
                botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10086844u), 1u, 0u, 0u,
                                      step);
            }
            gflag = detail::readGlobal<u32>(0x10580104u) & ~4u;
            detail::writeGlobal<u32>(0x10580104u, gflag);
        }

        if (detail::readField<u8>(this, 0x35) == 0u &&
            !(static_cast<f64>(detail::readField<f32>(this, 0x7c)) > static_cast<f64>(zero))) {
            playTalkASIfReady(this, step, null_ch);
        }
        return;
    }

    if (detail::readField<u8>(this, 0x39) != 0u && botw::abi::call<u32>(0x035fd78cu, dlg) != 0u)
        return;

    botw::GuestLocal<sead::SafeString> sep_ss(sead::SafeString::fromGuestAddr(0x10086840u));
    const s32 sep_pos = findLastIndexGuest(mMessageId_d, *sep_ss, null_ch);
    if (sep_pos < 1) {
        detail::setFailed(this);
        detail::writeField<u8>(this, 0xb, detail::readField<u8>(this, 0xb) | 4u);
        return;
    }

    void* npc = detail::readPtr(this, 0x88);
    bool first_flag = false;
    if (npc != nullptr) {
        const u32 npc_flags = detail::readField<u32>(npc, 0xb34);
        first_flag = ((npc_flags & 0x40u) == 0u);
        detail::writeField<u32>(npc, 0xb34, npc_flags | 0x40u);
    }

    botw::GuestLocal<sead::FixedSafeString<0x80>> msg_file(sead::SafeString::NoInitTag{});
    msg_file->mStringTop = msg_file->mBuffer;
    msg_file->mBufferSize = 0x80;
#if BOTW_GUEST_LAYOUT
    msg_file->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    botw::abi::call<void>(0x030b0fbcu, msg_file.ptr());
    msg_file->mBuffer[0] = static_cast<char>(null_ch);
#if BOTW_GUEST_LAYOUT
    msg_file->mVtable = gptr<const void>::from_raw(0x10086700u);
#endif

    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> src_ss(mMessageId_d.cstr());
    src_ss->callAssureTermination();
    if (msg_file->cstr() != src_ss->cstr()) {
        const s32 cap = static_cast<s32>(msg_file->mBufferSize);
        const s32 copy_len = (sep_pos < cap) ? sep_pos : (cap - 1);
        botw::abi::call<void>(0x0200bfccu, msg_file->mBuffer, src_ss->cstr(),
                              static_cast<u32>(copy_len), 0u);
        msg_file->mBuffer[copy_len] = static_cast<char>(null_ch);
    }

    if (detail::readBool(*detail::ptrOf(mIsOverWriteLabelActorName_d))) {
        botw::GuestLocal<sead::SafeString> needle_ss(sead::SafeString::fromGuestAddr(0x10086842u));
        const s32 found_idx = findFirstIndexGuest(*msg_file, *needle_ss, null_ch);
        msg_file->callAssureTermination();
        const s32 cur_len = calcSafeStringLength(msg_file->cstr(), null_ch);
        const s32 trim_count = cur_len - found_idx - 1;
        msg_file->callAssureTermination();
        const s32 cur_len2 = calcSafeStringLength(msg_file->cstr(), null_ch);
        if (trim_count >= 0) {
            const s32 clamped_trim = (trim_count < cur_len2) ? trim_count : cur_len2;
            msg_file->mBuffer[cur_len2 - clamped_trim] = static_cast<char>(null_ch);
        }

        msg_file->callAssureTermination();
        const s32 dst_len = calcSafeStringLength(msg_file->cstr(), null_ch);
        const s32 dst_pos = (dst_len >= 0) ? dst_len : 0;
        void* actor_name_ss = detail::fieldPtr(actor, 0x4);
        detail::vcallAt<void>(actor_name_ss, 0x4, 0x1c);
        const s32 name_len =
            calcSafeStringLength(detail::readPtr<const char>(actor_name_ss, 0x0), null_ch);
        const s32 avail = static_cast<s32>(msg_file->mBufferSize) - dst_pos;
        const s32 append_len = (name_len < avail) ? name_len : (avail - 1);
        if (append_len > 0) {
            detail::vcallAt<void>(actor_name_ss, 0x4, 0x1c);
            botw::abi::call<void>(0x0200bfccu, msg_file->mBuffer + dst_pos,
                                  detail::readPtr<const char>(actor_name_ss, 0x0),
                                  static_cast<u32>(append_len), 0u);
            if (dst_pos + append_len > dst_len)
                msg_file->mBuffer[dst_pos + append_len] = static_cast<char>(null_ch);
        }
    }

    s32 mode = detail::readBool(*detail::ptrOf(mIsCloseMessageDialog_d)) ? 0 : 5;
    detail::writeField<s32>(this, 0x3c, mode);
    const s32 remain = detail::readField<s32>(detail::ptrOf(mIsRemainOpeningDialog_s), 0x0);
    if (remain == 1)
        detail::writeField<s32>(this, 0x3c, 1);
    else if (remain == 2)
        detail::writeField<s32>(this, 0x3c, 3);

    mMessageId_d.callAssureTermination();
    botw::GuestLocal<sead::SafeString> label_ss(mMessageId_d.cstr() + sep_pos + 1);
    const f32 fade_time = detail::readGlobal<f32>(0x100867a0u);
    const u32 open_res = botw::abi::call<u32>(0x035fdeacu, dlg, msg_file.ptr(), label_ss.ptr(),
                                              actor, detail::readField<s32>(this, 0x3c), 0u,
                                              first_flag ? 1u : 0u, fade_time);
    if (open_res != 1u) {
        detail::setFailed(this);
        return;
    }

    detail::writeField<u8>(this, 0x34, 1u);
    detail::writeField<u8>(this, 0x35, 1u);
    const u32 gflag_open = detail::readGlobal<u32>(0x10580104u);
    detail::writeField<u8>(this, 0x36, static_cast<u8>(((gflag_open >> 1) & 1u) ^ 1u));
    detail::writeGlobal<u32>(0x10580104u, detail::readGlobal<u32>(0x10580104u) & ~2u);

    if (void* g1 = detail::readGlobalPtr(0x1047c390u); g1 != nullptr) {
        if (void* g1_sub = detail::readPtr(g1, 0x48); g1_sub != nullptr)
            botw::abi::call<void>(0x0358765cu, g1_sub);
    }

    if (detail::readField<u8>(this, 0x36) != 0u)
        return;

    if (detail::readField<u8>(this, 0x37) != 0u || detail::readField<u8>(this, 0x38) != 0u) {
        botw::abi::call<void>(0x02329978u, this);
        botw::abi::call<void>(0x02329938u, this, 1u);
        return;
    }

    const u32 helper_res = botw::abi::call<u32>(0x02328f00u, this);
    resetTalkTimer(this, step);
    if (helper_res == 0u && checkSlot22(detail::readPtr(actor, 0x394))) {
        auto* cur_ss =
            botw::abi::call<sead::SafeString*>(0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
        auto* target_ss = detail::fieldPtr<sead::SafeString>(this, 0x40);
        if (isSafeStringEqualGuest(*cur_ss, *target_ss, null_ch)) {
            botw::abi::call<void>(0x02329938u, this, 1u);
            return;
        }
    }
    botw::abi::call<void>(0x02329938u, this, 0u);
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
BOTW_EXPORT(0x02329bec, &NPCTalk::calc_);
BOTW_EXPORT(0x0232af80, &NPCTalk::leave_);
BOTW_EXPORT(0x0232afec, &NPCTalk::loadParams_);

BOTW_EXPORT(0x02328130, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0232beec, &NPCTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
