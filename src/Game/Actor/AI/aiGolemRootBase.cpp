// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemRootBase.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initGolemChemEntry(void* elem, u32 init_vec_bits, u32 init_val_bits) {
    detail::writeField<u32>(elem, 0x00, 0u);
    detail::writeField<u32>(elem, 0x04, 0u);

    void* vec = detail::fieldPtr(elem, 0x08);
    if (vec == nullptr) {
        vec = botw::abi::call<void*>(0x0308e578u, 0x0cu);
    }
    if (vec != nullptr) {
        detail::writeField<u32>(vec, 0x04, init_vec_bits);
        detail::writeField<u32>(vec, 0x00, init_vec_bits);
        detail::writeField<u32>(vec, 0x08, init_vec_bits);
    }

    detail::writeField<u32>(elem, 0x14, init_val_bits);
    detail::writeField<u32>(elem, 0x18, 0u);

    void* str_group = detail::fieldPtr(elem, 0x1c);
    if (str_group == nullptr) {
        str_group = botw::abi::call<void*>(0x0308e578u, 0x20u);
    }
    if (str_group != nullptr) {
        detail::writeField<u32>(str_group, 0x00, 0u);
        detail::writeField<u32>(str_group, 0x04, 0u);
        const std::array<s32, 3> str_offsets{0x08, 0x10, 0x18};
        for (const s32 off : str_offsets) {
            void* str = detail::fieldPtr(str_group, off);
            if (str == nullptr) {
                str = botw::abi::call<void*>(0x0308e578u, 0x08u);
            }
            if (str != nullptr) {
                detail::writeField<u32>(str, 0x00, 0x10263a00u);
                detail::writeField<u32>(str, 0x04, sead::SafeString::kWiiUVtable);
            }
        }
    }

    void* mtx_group = detail::fieldPtr(elem, 0x3c);
    if (mtx_group == nullptr) {
        mtx_group = botw::abi::call<void*>(0x0308e578u, 0x28u);
    }
    if (mtx_group != nullptr) {
        detail::writeField<u8>(mtx_group, 0x00, 0u);
        const std::array<s32, 2> quad_offsets{0x04, 0x14};
        for (const s32 off : quad_offsets) {
            botw::abi::call<void>(0x04211384u, detail::fieldPtr(mtx_group, off), 0x10u);
            void* quad = detail::fieldPtr(mtx_group, off);
            if (quad == nullptr) {
                quad = botw::abi::call<void*>(0x0308e578u, 0x10u);
            }
            if (quad != nullptr) {
                detail::writeField<u32>(quad, 0x04, 0u);
                detail::writeField<u32>(quad, 0x08, 0u);
                detail::writeField<u32>(quad, 0x00, 0u);
                detail::writeField<u32>(quad, 0x0c, 0u);
            }
        }
        detail::writeField<u32>(mtx_group, 0x24, 0u);
    }

    detail::writeField<u32>(elem, 0x64, 1u);
    void* flag_ptr = detail::fieldPtr(elem, 0x68);
    if (flag_ptr == nullptr) {
        flag_ptr = botw::abi::call<void*>(0x0308e578u, 1u);
    }
    if (flag_ptr != nullptr) {
        detail::writeField<u8>(flag_ptr, 0x00, 0u);
    }
    detail::writeField<u8>(elem, 0x69, 0u);
}

s32 safeStringLenWithTerm(const u8* str, u8 null_ch) {
    if (str == nullptr) {
        return 0;
    }
    s32 len = 0;
    while (str[len] != null_ch) {
        ++len;
        if (len > sead::SafeString::kMaxLength) {
            return 0;
        }
    }
    return len;
}

s32 safeStringFindIndex(void* hay_str, u32 needle_cstr_addr, u8 null_ch) {
    botw::GuestLocal<sead::SafeString> needle(detail::globalPtr<const char>(needle_cstr_addr));
    detail::vcallAt<void>(hay_str, 0x04, 0x1c);
    const s32 hay_len = safeStringLenWithTerm(detail::readPtr<const u8>(hay_str, 0x0), null_ch);
    detail::vcallAt<void>(needle.ptr(), 0x04, 0x1c);
    const s32 needle_len =
        safeStringLenWithTerm(detail::readPtr<const u8>(needle.ptr(), 0x0), null_ch);

    const s32 max_idx = hay_len - needle_len;
    if (max_idx < 0) {
        return -1;
    }

    for (s32 idx = 0; idx <= max_idx; ++idx) {
        const char* hay_cstr = detail::readPtr<const char>(hay_str, 0x0);
        botw::GuestLocal<sead::SafeString> sub(detail::fieldPtr<const char>(hay_cstr, idx));
        botw::abi::call<void>(detail::readGlobal<u32>(sead::SafeString::kWiiUVtable + 0x1cu),
                              sub.ptr());
        detail::vcallAt<void>(sub.ptr(), 0x04, 0x1c);
        detail::vcallAt<void>(needle.ptr(), 0x04, 0x1c);

        const u8* lhs = detail::readPtr<const u8>(sub.ptr(), 0x0);
        const u8* rhs = detail::readPtr<const u8>(needle.ptr(), 0x0);
        bool matched = false;
        if (lhs == rhs || needle_len <= 0) {
            matched = true;
        } else if (lhs != nullptr && rhs != nullptr) {
            s32 rem = needle_len;
            while (true) {
                const u8 ca = *lhs;
                const u8 cb = *rhs;
                if (ca != cb) {
                    matched = false;
                    break;
                }
                if (ca == null_ch || --rem == 0) {
                    matched = true;
                    break;
                }
                ++lhs;
                ++rhs;
            }
        }
        if (matched) {
            return idx;
        }
    }
    return -1;
}

} // namespace

bool GolemRootBase::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x025e7548u, this, heap) == 0u) {
        return false;
    }

    void* chemical_res = botw::abi::call<void*>(0x02b17090u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x026627b4u, this, heap) == 0u &&
        botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        return false;
    }
    if (botw::abi::call<u32>(0x02662a70u, this, heap) == 0u &&
        botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        return false;
    }

    void* actor = detail::ptrOf(mActor);
    void* res_chem = detail::readPtr(actor, 0x448);
    if (res_chem == nullptr || chemical_res == nullptr) {
        return true;
    }

    const s32 count_a = detail::readField<s32>(res_chem, 0x48);
    const s32 count_b = detail::readField<s32>(res_chem, 0x60);
    const s32 total_count = static_cast<s32>(static_cast<u32>(count_a) + static_cast<u32>(count_b));

    void* elems = nullptr;
    if (total_count >= 1) {
        void* alloc_heap = heap;
        if (alloc_heap == nullptr) {
            alloc_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
        }
        elems = detail::vcallAt<void*>(alloc_heap, 0x0c, 0x34,
                                       static_cast<u32>(total_count) * 0x6cu, 4u);
        if (elems != nullptr) {
            const u32 init_vec_bits = detail::readGlobal<u32>(0x101036fcu);
            const u32 init_val_bits = detail::readGlobal<u32>(0x10103700u);
            for (s32 idx = 0; idx < total_count; ++idx) {
                void* elem =
                    detail::fieldPtr(elems, static_cast<s32>(static_cast<u32>(idx) * 0x6cu));
                if (elem != nullptr) {
                    initGolemChemEntry(elem, init_vec_bits, init_val_bits);
                }
            }
            detail::writeField<s32>(this, 0x1c0, total_count);
            detail::writePtr(this, 0x1c4, elems);
        }
    }

    if (elems == nullptr) {
        elems = detail::readPtr(this, 0x1c4);
    }
    if (elems == nullptr) {
        return false;
    }

    botw::GuestLocal<std::array<u8, 4>> chem_arg{};
    detail::writePtr(chem_arg.ptr(), 0x0, chemical_res);
    botw::abi::call<void>(0x02b17830u, chem_arg.ptr(), detail::ptrOf(mActor));

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    const u32 default_f_bits = detail::readGlobal<u32>(0x10103704u);
    for (s32 idx = 0; idx < detail::readField<s32>(this, 0x1c0); ++idx) {
        void* entry = botw::abi::call<void*>(0x032a12a0u, res_chem, static_cast<u32>(idx));
        if (entry == nullptr) {
            continue;
        }

        botw::GuestLocal<sead::SafeString> active_as(detail::readPtr<const char>(this, 0x180));
        botw::GuestLocal<sead::SafeString> deactive_as(detail::readPtr<const char>(this, 0x168));
        botw::GuestLocal<sead::SafeString> mimic_as(detail::readPtr<const char>(this, 0x198));
        s32 seq_bank = static_cast<s32>(*detail::ptrOf(mBodyShaderSeqBank_s));
        u32 part_kind = 0u;

        void* name_str_obj = detail::vcallAt<void*>(detail::readPtr(entry, 0x18), 0x0, 0x14);
        if (safeStringFindIndex(name_str_obj, 0x10103708u, null_ch) != -1) {
            part_kind = 1u;
            botw::abi::call<void>(0x030b0cb8u, active_as.ptr(), detail::fieldPtr(this, 0x188));
            botw::abi::call<void>(0x030b0cb8u, deactive_as.ptr(), detail::fieldPtr(this, 0x170));
            seq_bank = static_cast<s32>(*detail::ptrOf(mArmRShaderSeqBank_s));
            botw::abi::call<void>(0x030b0cb8u, mimic_as.ptr(), detail::fieldPtr(this, 0x1a0));
        } else if (safeStringFindIndex(name_str_obj, 0x10103710u, null_ch) != -1) {
            part_kind = 2u;
            botw::abi::call<void>(0x030b0cb8u, active_as.ptr(), detail::fieldPtr(this, 0x190));
            botw::abi::call<void>(0x030b0cb8u, deactive_as.ptr(), detail::fieldPtr(this, 0x178));
            seq_bank = static_cast<s32>(*detail::ptrOf(mArmLShaderSeqBank_s));
            botw::abi::call<void>(0x030b0cb8u, mimic_as.ptr(), detail::fieldPtr(this, 0x1a8));
        }

        void* cur_actor = detail::ptrOf(mActor);
        void* as_list = detail::readPtr(cur_actor, 0x39c);
        void* as_data = detail::readPtr(as_list, 0x78);

        const u32 elem_count = detail::readField<u32>(this, 0x1c0);
        void* elem_arr = detail::readPtr(this, 0x1c4);
        const s32 elem_off = static_cast<s32>(static_cast<u32>(idx) * 0x6cu);
        void* dst_elem =
            (static_cast<u32>(idx) < elem_count) ? detail::fieldPtr(elem_arr, elem_off) : elem_arr;

        const u32 slot_count = detail::readField<u32>(as_data, 0x240);
        void* slot_arr = detail::readPtr(as_data, 0x244);
        void* slot_ptr = (slot_count > 0x47u) ? detail::fieldPtr(slot_arr, 0x11c) : slot_arr;
        void* slot_obj = detail::readPtr(slot_ptr, 0x0);

        void* entry_again = botw::abi::call<void*>(0x032a12a0u, res_chem, static_cast<u32>(idx));
        const u8 slot_flag = detail::readField<u8>(slot_obj, 0x90);
        const s32 target_bone = static_cast<s32>(*detail::ptrOf(mShaderASTargetBone_s));

        detail::writePtr(dst_elem, 0x00, cur_actor);
        detail::writePtr(dst_elem, 0x04, entry_again);
        detail::writeField<u32>(dst_elem, 0x60, part_kind);
        detail::writePtr(dst_elem, 0x18, chemical_res);
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(dst_elem, 0x24), active_as.ptr());
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(dst_elem, 0x2c), deactive_as.ptr());
        botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(dst_elem, 0x34), mimic_as.ptr());
        detail::writeField<s32>(dst_elem, 0x1c, target_bone);
        detail::writeField<s32>(dst_elem, 0x20, seq_bank);
        detail::writeField<u8>(dst_elem, 0x69, slot_flag);
        botw::abi::call<void>(0x02b3223cu, dst_elem);

        const u32 elem_count_after = detail::readField<u32>(this, 0x1c0);
        void* elem_arr_after = detail::readPtr(this, 0x1c4);
        void* dst_elem_after = (static_cast<u32>(idx) < elem_count_after)
                                   ? detail::fieldPtr(elem_arr_after, elem_off)
                                   : elem_arr_after;
        detail::writeField<u32>(dst_elem_after, 0x14, default_f_bits);
    }

    detail::writePtr(detail::ptrOf(mGolemChemicalController_a), 0x0, detail::fieldPtr(this, 0x1bc));
    return true;
}

void GolemRootBase::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mShaderASTargetBone_s, "ShaderASTargetBone");
    getStaticParam(&mBodyShaderSeqBank_s, "BodyShaderSeqBank");
    getStaticParam(&mArmRShaderSeqBank_s, "ArmRShaderSeqBank");
    getStaticParam(&mArmLShaderSeqBank_s, "ArmLShaderSeqBank");
    getStaticParam(&mUpperArmL_PartsKey_s, "UpperArmL_PartsKey");
    getStaticParam(&mLowerArmL_PartsKey_s, "LowerArmL_PartsKey");
    getStaticParam(&mUpperArmR_PartsKey_s, "UpperArmR_PartsKey");
    getStaticParam(&mLowerArmR_PartsKey_s, "LowerArmR_PartsKey");
    getStaticParam(&mChemicalFieldKey_s, "ChemicalFieldKey");
    getStaticParam(&mBodyDeactiveAS_s, "BodyDeactiveAS");
    getStaticParam(&mArmRDeactiveAS_s, "ArmRDeactiveAS");
    getStaticParam(&mArmLDeactiveAS_s, "ArmLDeactiveAS");
    getStaticParam(&mBodyActiveAS_s, "BodyActiveAS");
    getStaticParam(&mArmRActiveAS_s, "ArmRActiveAS");
    getStaticParam(&mArmLActiveAS_s, "ArmLActiveAS");
    getStaticParam(&mBodyMimicAS_s, "BodyMimicAS");
    getStaticParam(&mArmRMimicAS_s, "ArmRMimicAS");
    getStaticParam(&mArmLMimicAS_s, "ArmLMimicAS");
    getMapUnitParam(&mGolemTextureName_m, "GolemTextureName");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

bool GolemRootBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c298u, 0x1048c29cu, 0x10103668u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x10103648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10103638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103628u>>(type);
}

BOTW_EXPORT(0x02662d40, &GolemRootBase::init_);
BOTW_EXPORT(0x02663b64, &GolemRootBase::loadParams_);

BOTW_EXPORT(0x026642b8, &GolemRootBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
