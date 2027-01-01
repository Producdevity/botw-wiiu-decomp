// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys {

namespace {

enum class FieldOpKind : u8 {
    StoreConst8,
    StoreConst16,
    StoreConst32,
    StoreArg8,
    StoreArg16,
    StoreArg32,
    StoreFloatArg32,
    StoreFloatConst32,
    StoreDoubleConst64,
    BitOr8,
    BitOr16,
    BitOr32,
    BitAnd8,
    BitAnd16,
    BitAnd32,
    Copy8,
    Copy16,
    Copy32,
};

struct FieldOp {
    FieldOpKind kind;
    u8 dst_arg;
    u8 src_arg;
    s32 dst_off;
    s32 src_off;
    u64 imm;
};

[[maybe_unused]] void applyFieldOps(u8* a0, u8* a1, u32 u1, u32 u2, f32 f1, f32 f2,
                                    const FieldOp* ops, s32 count) {
    u8* ptrs[2] = {a0, a1};
    u32 uargs[3] = {0u, u1, u2};
    f32 fargs[2] = {f1, f2};
    for (s32 i = 0; i < count; ++i) {
        const FieldOp& op = ops[i];
        u8* dst = ptrs[op.dst_arg] + op.dst_off;
        switch (op.kind) {
        case FieldOpKind::StoreConst8:
            *dst = static_cast<u8>(op.imm);
            break;
        case FieldOpKind::StoreConst16:
            *reinterpret_cast<be<u16>*>(dst) = static_cast<u16>(op.imm);
            break;
        case FieldOpKind::StoreConst32:
            *reinterpret_cast<be<u32>*>(dst) = static_cast<u32>(op.imm);
            break;
        case FieldOpKind::StoreArg8:
            *dst = static_cast<u8>(uargs[op.src_arg]);
            break;
        case FieldOpKind::StoreArg16:
            *reinterpret_cast<be<u16>*>(dst) = static_cast<u16>(uargs[op.src_arg]);
            break;
        case FieldOpKind::StoreArg32:
            *reinterpret_cast<be<u32>*>(dst) = uargs[op.src_arg];
            break;
        case FieldOpKind::StoreFloatArg32:
            *reinterpret_cast<be<f32>*>(dst) = fargs[op.src_arg];
            break;
        case FieldOpKind::StoreFloatConst32:
            *reinterpret_cast<be<u32>*>(dst) = static_cast<u32>(op.imm);
            break;
        case FieldOpKind::StoreDoubleConst64:
            *reinterpret_cast<be<u64>*>(dst) = op.imm;
            break;
        case FieldOpKind::BitOr8:
            *dst = static_cast<u8>(*dst | static_cast<u8>(op.imm));
            break;
        case FieldOpKind::BitOr16:
            *reinterpret_cast<be<u16>*>(dst) = static_cast<u16>(
                static_cast<u16>(*reinterpret_cast<be<u16>*>(dst)) | static_cast<u16>(op.imm));
            break;
        case FieldOpKind::BitOr32:
            *reinterpret_cast<be<u32>*>(dst) =
                static_cast<u32>(*reinterpret_cast<be<u32>*>(dst)) | static_cast<u32>(op.imm);
            break;
        case FieldOpKind::BitAnd8:
            *dst = static_cast<u8>(*dst & static_cast<u8>(op.imm));
            break;
        case FieldOpKind::BitAnd16:
            *reinterpret_cast<be<u16>*>(dst) = static_cast<u16>(
                static_cast<u16>(*reinterpret_cast<be<u16>*>(dst)) & static_cast<u16>(op.imm));
            break;
        case FieldOpKind::BitAnd32:
            *reinterpret_cast<be<u32>*>(dst) =
                static_cast<u32>(*reinterpret_cast<be<u32>*>(dst)) & static_cast<u32>(op.imm);
            break;
        case FieldOpKind::Copy8:
            *dst = *(ptrs[op.src_arg] + op.src_off);
            break;
        case FieldOpKind::Copy16:
            *reinterpret_cast<be<u16>*>(dst) =
                *reinterpret_cast<const be<u16>*>(ptrs[op.src_arg] + op.src_off);
            break;
        case FieldOpKind::Copy32:
            *reinterpret_cast<be<u32>*>(dst) =
                *reinterpret_cast<const be<u32>*>(ptrs[op.src_arg] + op.src_off);
            break;
        }
    }
}

template <s32 Offset, u32 Size, bool Signed, u32 Bit>
[[maybe_unused]] u32 testFieldBit(const u8* self) {
    u32 val = 0u;
    if constexpr (Size == 1u) {
        val = self[Offset];
    } else if constexpr (Size == 2u) {
        val = static_cast<u16>(*reinterpret_cast<const be<u16>*>(self + Offset));
    } else {
        val = static_cast<u32>(*reinterpret_cast<const be<u32>*>(self + Offset));
    }
    return (val >> Bit) & 1u;
}

template <s32 Offset, u32 Size, u32 Mask> [[maybe_unused]] u32 maskFieldBits(const u8* self) {
    u32 val = 0u;
    if constexpr (Size == 1u) {
        val = self[Offset];
    } else if constexpr (Size == 2u) {
        val = static_cast<u16>(*reinterpret_cast<const be<u16>*>(self + Offset));
    } else {
        val = static_cast<u32>(*reinterpret_cast<const be<u32>*>(self + Offset));
    }
    return val & Mask;
}

template <s32 Offset, u32 Size, bool Signed> [[maybe_unused]] u32 getFieldU32(const u8* self) {
    if constexpr (Size == 1u) {
        return Signed ? static_cast<u32>(static_cast<s32>(static_cast<s8>(self[Offset])))
                      : static_cast<u32>(self[Offset]);
    } else if constexpr (Size == 2u) {
        const u16 v = static_cast<u16>(*reinterpret_cast<const be<u16>*>(self + Offset));
        return Signed ? static_cast<u32>(static_cast<s32>(static_cast<s16>(v)))
                      : static_cast<u32>(v);
    } else {
        return static_cast<u32>(*reinterpret_cast<const be<u32>*>(self + Offset));
    }
}

template <s32 Offset> [[maybe_unused]] f32 getFieldF32(const u8* self) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(self + Offset));
}

template <u32 Value> [[maybe_unused]] u32 returnConstU32() { return Value; }

template <s32 Offset> [[maybe_unused]] void* getFieldPtr(u8* self) { return self + Offset; }

template <s32 Offset, u32 Mask> [[maybe_unused]] void setFieldBits32(u8* self) {
    auto* field = reinterpret_cast<be<u32>*>(self + Offset);
    *field = static_cast<u32>(*field) | Mask;
}

template <s32 Offset, u32 Mask> [[maybe_unused]] void clearFieldBits32(u8* self) {
    auto* field = reinterpret_cast<be<u32>*>(self + Offset);
    *field = static_cast<u32>(*field) & Mask;
}

[[maybe_unused]] void updateFields_02af0808(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst8, 0, 0, 44, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 7);
}
[[maybe_unused]] void updateFields_02af09e0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 636, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 627, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 648, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 626, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 628, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 625, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 640, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 644, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 624, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 632, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 652, 0, 0xbf800000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 13);
}
[[maybe_unused]] void updateFields_02af38e8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst16, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02af9648(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 52, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 64, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 56, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 48, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 7);
}
[[maybe_unused]] void updateFields_02afb238(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_02afd118(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst16, 0, 0, 0, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b0520c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst16, 0, 0, 34, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst16, 0, 0, 36, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst16, 0, 0, 32, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst16, 0, 0, 38, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02b05390(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 72, 0, 0x0u},
                                       {FieldOpKind::StoreConst16, 0, 0, 0, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02b0717c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 2112, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 2116, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 2120, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02b0d858(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 28, 0, 0x0u},
                                       {FieldOpKind::StoreConst16, 0, 0, 0, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02b14ea8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0xc2c80000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02b15418(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3f060a92u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b15528(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x41200000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b24404(u8* self, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 1952, 0, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b27fa0(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 276, 0, 0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 292, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 268, 0, 0x40a00000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 272, 0, 0x0u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02b291d8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 272, 0, 0x2u},
                                       {FieldOpKind::StoreConst32, 0, 0, 268, 0, 0x40a00000u},
                                       {FieldOpKind::StoreConst8, 0, 0, 292, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02b291f8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 272, 0, 0x3u},
                                       {FieldOpKind::StoreConst8, 0, 0, 292, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 276, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 268, 0, 0x40a00000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02b2c854(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 28, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b34640(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 40, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b360d8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 40, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b364e0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 40, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b391c4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {
        {FieldOpKind::Copy32, 0, 1, 16, 0, 0u},  {FieldOpKind::Copy32, 0, 1, 20, 4, 0u},
        {FieldOpKind::Copy32, 0, 1, 24, 8, 0u},  {FieldOpKind::Copy32, 0, 1, 28, 12, 0u},
        {FieldOpKind::Copy32, 0, 1, 32, 16, 0u}, {FieldOpKind::Copy32, 0, 1, 36, 20, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_02b3b7c0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd8, 0, 0, 4, 0, 0xfffffffdu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b3e054(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02b526e8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 29, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0xbf800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 28, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0xbf800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 8);
}
[[maybe_unused]] void updateFields_02b52db8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 0, 12, 8, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02b59960(u8* self, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 568, 0, 0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02b5baf0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x42700000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x43200000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x42a00000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02dcf740(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 56, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 64, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 88, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 52, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 36, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 48, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 11);
}
[[maybe_unused]] void updateFields_02e29650(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 124, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 108, 0, 0x3f000000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 112, 0, 0x3f000000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02e2966c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 210, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 208, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 184, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 200, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 188, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 176, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 180, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 204, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 192, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 173, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 172, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 709, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 209, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 211, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 196, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 15);
}
[[maybe_unused]] void updateFields_02e296b8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 210, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 208, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 184, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 200, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 188, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 176, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 180, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 204, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 192, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 173, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 172, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 709, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 209, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 211, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 196, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 15);
}
[[maybe_unused]] void updateFields_02e2a00c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 709, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 64, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e2a278(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 0, 212, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 4, 216, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 8, 220, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02e2a5a4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 0, 224, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 4, 228, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 8, 232, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02e34cf4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02e57b70(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 8, 4, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 12, 8, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 16, 12, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 20, 16, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_02e5f298(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 313, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02e5f2a8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd8, 0, 0, 313, 0, 0xfffffffeu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02e67808(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 0, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02e687fc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 12, 0, 0x1u},
                                       {FieldOpKind::BitOr32, 0, 0, 8, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e6ab30(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02e6b73c(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 0, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 4, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e715d4(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 12, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 16, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e89c24(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 40, 0, 0xdu},
                                       {FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x7u},
                                       {FieldOpKind::StoreConst32, 0, 0, 48, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 52, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 53, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_02e8e164(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x1u},
                                       {FieldOpKind::StoreConst8, 0, 0, 32, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e8e178(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x1u},
                                       {FieldOpKind::StoreConst8, 0, 0, 32, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e908d0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 1, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02e9d05c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02ea7cf8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 1252, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ea8a90(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 888, 0, 0x1u},
                                       {FieldOpKind::Copy32, 0, 1, 876, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 880, 4, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 884, 8, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02ea9588(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 12592, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12596, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12588, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02ea98c0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst16, 0, 0, 12632, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02eaa5d0(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 1, 0, 0, 12748, 0u},
                                       {FieldOpKind::Copy32, 1, 0, 4, 12752, 0u},
                                       {FieldOpKind::Copy32, 1, 0, 8, 12756, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12748, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 12752, 0, 0x5u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_02eaa5fc(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 12748, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 12752, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02eab064(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 21, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 56, 0, 0x3f800000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02eab344(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 96, 0, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 100, 0, 0x0u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02eab354(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 96, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 100, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02ecb29c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ecdd78(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02eceaa0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd8, 0, 0, 44, 0, 0xf8u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ecf5b4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x42c80000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ed32f8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ed4b54(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ed5328(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ed5f54(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ee7ad4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ef7184(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02ef784c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy8, 0, 0, 25, 24, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f03dac(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 34304, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f0577c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f06fd4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f079d4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f09224(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f09fa8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f0c4f0(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f15d0c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f1a560(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f1b894(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f1c434(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 208, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 212, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 216, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02f1c930(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f1f318(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f21874(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 0, 184, 188, 0u},
                                       {FieldOpKind::Copy32, 0, 0, 180, 188, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f2268c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f245c8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f25998(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f265f4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f2729c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f2ab44(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f2d0cc(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f2ff4c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f30aa4(u8* self, u32 a1, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 244, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 1, 264, 0, 0u},
                                       {FieldOpKind::BitOr8, 0, 0, 268, 0, 0x1u}};
    applyFieldOps(self, nullptr, a1, 0u, f1, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02f30abc(u8* self, f32 f1, f32 f2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 248, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 1, 252, 0, 0u},
                                       {FieldOpKind::BitOr8, 0, 0, 268, 0, 0x2u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, f2, kOps, 3);
}
[[maybe_unused]] void updateFields_02f30cb0(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 256, 0, 0u},
                                       {FieldOpKind::BitOr8, 0, 0, 268, 0, 0x4u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f30cc4(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 260, 0, 0u},
                                       {FieldOpKind::BitOr8, 0, 0, 268, 0, 0x8u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f30cd8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 268, 0, 0x20u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f32320(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x2u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_02f326b0(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f34310(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f37e64(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 252, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 33, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_02f390e0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7020, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7052, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f50abc(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 0, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 4, 4, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f50ad4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 8, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 12, 4, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f53ce8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 37472, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02f7ee58(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 5, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02f8ef64(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7020, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7056, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02f9ba28(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 7016, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7020, 0, 0x7u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fa80a8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7020, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7052, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fc9b68(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 7476, 0, 0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 7480, 0, 0x0u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fc9bfc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7476, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst8, 0, 0, 7480, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fccde4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7016, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7048, 0, 0xffffffffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fd47f8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02fd7130(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst16, 0, 0, 7048, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02fdfb68(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr16, 0, 0, 386, 0, 0x20u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_02fe2b18(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_02fe7174(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 24, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 7);
}
[[maybe_unused]] void updateFields_02fecb68(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x3dcccccdu},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x41f00000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3e8f5c29u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x43a00000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x41700000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x43960000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_02fef4cc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_02ffefe4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7052, 0, 0x4u},
                                       {FieldOpKind::StoreConst32, 0, 0, 7020, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03019fc0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 7104, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0305930c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 264200, 0, 0x8u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03060c60(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_03070ea0(u8* self, f32 f1, f32 f2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 0, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 1, 4, 0, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, f2, kOps, 2);
}
[[maybe_unused]] void updateFields_03188c88(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr32, 0, 0, 180, 0, 0x10u},
                                       {FieldOpKind::BitOr32, 0, 0, 216, 0, 0x10u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03188ca4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd32, 0, 0, 180, 0, 0xffffffefu},
                                       {FieldOpKind::BitAnd32, 0, 0, 216, 0, 0xffffffefu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03198ef4(u8* self, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 332, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 0, 64, 0, 0u},
                                       {FieldOpKind::BitOr32, 0, 0, 8, 0, 0x100u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_031992ec(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 380, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 384, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_031999ac(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 156, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 204, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 240, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 216, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 340, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 220, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 164, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 152, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 192, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 176, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 160, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 180, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 148, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 224, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 208, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 232, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 188, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 196, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 212, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 200, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 228, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 236, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 168, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 144, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 184, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 172, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 26);
}
[[maybe_unused]] void updateFields_031b59cc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst16, 0, 0, 1860, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_031cb61c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 95700, 0, 0x3e7u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_031e444c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x4u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_031e4460(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x3u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03231b70(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 0, 8, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 4, 12, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 8, 16, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_03231f90(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 0, 8, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 4, 12, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 8, 16, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 12, 20, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_0340afac(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 2796, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 2800, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0342fbf0(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 2052, 40, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 2068, 56, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 2084, 72, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 2100, 88, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_0344a37c(u8* self, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 224, 0, 0u},
                                       {FieldOpKind::BitOr16, 0, 0, 228, 0, 0x20u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0344b84c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 100, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 104, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 108, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_0344ba24(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd16, 0, 0, 230, 0, 0xffffffefu},
                                       {FieldOpKind::StoreConst32, 0, 0, 312, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0344ba40(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd16, 0, 0, 230, 0, 0xffffefffu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0344fbf8(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr16, 0, 0, 230, 0, 0x3000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03462d78(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034a2a48(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_034a5150(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_034b3d78(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_034b8d64(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x80000000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034c9d94(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 28, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034c9da8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 140, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034e5dc4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 41, 0, 0x0u},
                                       {FieldOpKind::BitAnd32, 0, 0, 160, 0, 0xfffffffeu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_034f0640(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd8, 0, 0, 8, 0, 0xfffffffeu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034f2700(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_034fbc28(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 12, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_034fc0f8(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 20, 0, 0u},
                                       {FieldOpKind::BitOr8, 0, 0, 8, 0, 0x1u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0354f388(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03558278(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 312, 0, 0x3u},
                                       {FieldOpKind::StoreConst32, 0, 0, 316, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03564aa4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 26223, 0, 0x1u},
                                       {FieldOpKind::StoreConst8, 0, 0, 26220, 0, 0x1u},
                                       {FieldOpKind::StoreConst8, 0, 0, 26225, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_035705a4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy8, 0, 1, 516, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03577440(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 152, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 144, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03587a30(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 364, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 368, 4, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0358a530(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 24, 0, 0xfffffc18u},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x3ca3d70au},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0xfffffc18u},
                                       {FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x42c80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 52, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x42c80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 56, 0, 0x3cf5c28fu},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x3f000000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 60, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0xfffffc18u},
                                       {FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x3d23d70au},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 48, 0, 0x459c4000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 14);
}
[[maybe_unused]] void updateFields_0359137c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 76, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0x2u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03595aa4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 96, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 92, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 80, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 88, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_0359e58c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_035cf514(u8* self, f32 f1, f32 f2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 0, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 1, 4, 0, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, f2, kOps, 2);
}
[[maybe_unused]] void updateFields_035d26e0(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 52, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 56, 0, 0u},
                                       {FieldOpKind::BitOr32, 0, 0, 28, 0, 0x80000000u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_035d3820(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 8);
}
[[maybe_unused]] void updateFields_035f6d70(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 448, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03600450(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 56, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 60, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0360335c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03603988(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 0, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0360891c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03608d20(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 0, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03625c80(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 20, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 24, 4, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 28, 8, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 32, 12, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_03625d78(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_036264ec(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_036265e4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03626c24(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0362978c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_036399dc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 101, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0363b05c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 220, 0, 0x41700000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 240, 0, 0x3f333333u},
                                       {FieldOpKind::StoreConst32, 0, 0, 228, 0, 0x3b03126fu},
                                       {FieldOpKind::StoreConst32, 0, 0, 232, 0, 0x3a83126fu},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x40000000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 204, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 128, 0, 0x42c80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x42c80000u},
                                       {FieldOpKind::StoreConst8, 0, 0, 216, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 244, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 256, 0, 0x41000000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 252, 0, 0x41000000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 236, 0, 0x3b83126fu},
                                       {FieldOpKind::StoreConst32, 0, 0, 208, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 264, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 224, 0, 0x43960000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 217, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 248, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 200, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 260, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 196, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 272, 0, 0x41f00000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 212, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 192, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x41f00000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 268, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 276, 0, 0x3fc00000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 28);
}
[[maybe_unused]] void updateFields_03640bcc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 392, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 396, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 388, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_0365cd68(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 68, 0, 0x3ecccccdu},
                                       {FieldOpKind::StoreConst32, 0, 0, 76, 0, 0xc2480000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 72, 0, 0x42480000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 44, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 112, 0, 0x3e4ccccdu},
                                       {FieldOpKind::StoreConst32, 0, 0, 92, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 40, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 116, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 104, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 108, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 96, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 120, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 52, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 36, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 80, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 88, 0, 0xffffffffu},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 100, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 48, 0, 0x41b80000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 23);
}
[[maybe_unused]] void updateFields_0365df54(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 108, 0, 0x2u},
                                       {FieldOpKind::StoreConst32, 0, 0, 112, 0, 0x3e4ccccdu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0365ec84(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 297, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 152, 0, 0x429d8000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 292, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 156, 0, 0x429d8000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 164, 0, 0x3c088889u},
                                       {FieldOpKind::StoreConst32, 0, 0, 168, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_0365f204(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 168, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03671b08(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 40, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 106, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 80, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 105, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 76, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 84, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_03677560(u8* self, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 1516, 0, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 1432, 0, 0x2u},
                                       {FieldOpKind::StoreConst32, 0, 0, 1584, 0, 0x2u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_036792d4(u8* self, u32 a1, u32 a2, f32 f1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 1536, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 0, 1492, 0, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 1540, 0, 0xau},
                                       {FieldOpKind::StoreArg8, 0, 2, 1611, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, f1, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_0369f3e0(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 20, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_036a02b4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::BitAnd32, 0, 0, 0, 0, 0xfffffff7u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_036a05b4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 20, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03700a38(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 8, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0370be80(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x3f800000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_03712a24(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 9, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03788ec4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0378bdd0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 86, 0, 0x2u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0378c4fc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0378cb88(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03790804(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 272, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 22, 0, 0x8u},
                                       {FieldOpKind::StoreConst8, 0, 0, 276, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 21, 0, 0x7u},
                                       {FieldOpKind::StoreConst8, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 274, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 6);
}
[[maybe_unused]] void updateFields_037934dc(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3f800000u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_037b153c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 2, 1156, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 1152, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_037d3414(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 0, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_037d6bec(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_037d6ee8(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] u8* updateFields_037e5f5c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 4, 0, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
    return dst;
}
[[maybe_unused]] void updateFields_037f61dc(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 8, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_037fba78(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03812c1c(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 120, 0, 0u},
                                       {FieldOpKind::StoreArg8, 0, 2, 131, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0381f9c0(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x10u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x10323164u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_038308e4(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitAnd16, 0, 0, 20, 0, 0xfffffffeu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_03833320(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0384027c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::BitOr8, 0, 0, 24, 0, 0x1u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_0385c02c(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 32, 0, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x0u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_0385c048(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 28, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_0385fc8c(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 12, 12, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 24, 24, 0u},
                                       {FieldOpKind::Copy8, 0, 1, 20, 20, 0u},
                                       {FieldOpKind::Copy8, 0, 1, 21, 21, 0u},
                                       {FieldOpKind::StoreConst8, 1, 0, 20, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 5);
}
[[maybe_unused]] void updateFields_0386022c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_03880664(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 60, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] void updateFields_03890b18(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_0389ff50(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_038a5440(u8* self, f32 f1, f32 f2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreFloatArg32, 0, 0, 12, 0, 0u},
                                       {FieldOpKind::StoreFloatArg32, 0, 1, 0, 0, 0u}};
    applyFieldOps(self, nullptr, 0u, 0u, f1, f2, kOps, 2);
}
[[maybe_unused]] void updateFields_038ba2fc(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 164, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 168, 4, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 172, 8, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 176, 12, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_038caa68(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x1u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 32, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 3);
}
[[maybe_unused]] u8* updateFields_038dbdcc(u8* self, u32 a1) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 4, 0, 0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x10333918u},
                                       {FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x103338b0u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x0u}};
    applyFieldOps(self, nullptr, a1, 0u, 0.0f, 0.0f, kOps, 6);
    return self;
}
[[maybe_unused]] void updateFields_038e0fe4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 20, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 1, 0, 24, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_038e0ff4(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 1, 0, 12, 0, 0x0u},
                                       {FieldOpKind::StoreConst32, 1, 0, 16, 0, 0x0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_038e8718(u8* dst, u8* src) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::Copy32, 0, 1, 24, 0, 0u},
                                       {FieldOpKind::Copy32, 0, 1, 28, 4, 0u}};
    applyFieldOps(dst, src, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_038e9fac(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst8, 0, 0, 0, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 1);
}
[[maybe_unused]] void updateFields_038f5d8c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 0, 0, 0x0u},
                                       {FieldOpKind::StoreConst8, 0, 0, 4, 0, 0x0u}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 2);
}
[[maybe_unused]] void updateFields_038fe69c(u8* self) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreConst32, 0, 0, 16, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 12, 0, 0x3ecccccdu},
                                       {FieldOpKind::StoreConst32, 0, 0, 24, 0, 0x3f800000u},
                                       {FieldOpKind::StoreConst32, 0, 0, 8, 0, 0x3dcccccdu}};
    applyFieldOps(self, nullptr, 0u, 0u, 0.0f, 0.0f, kOps, 4);
}
[[maybe_unused]] void updateFields_03949e4c(u8* self, u32 a1, u32 a2) {
    static constexpr FieldOp kOps[] = {{FieldOpKind::StoreArg32, 0, 1, 12, 0, 0u},
                                       {FieldOpKind::StoreArg32, 0, 2, 16, 0, 0u}};
    applyFieldOps(self, nullptr, a1, a2, 0.0f, 0.0f, kOps, 2);
}

} // namespace

BOTW_EXPORT(0x0200074c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02000858, (&getFieldF32<1356>));
BOTW_EXPORT(0x020008b8, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020008c0, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020008c8, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020008d0, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02001acc, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x020024c4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x020025d0, (&getFieldF32<1356>));
BOTW_EXPORT(0x02002630, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02002638, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02002640, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02002648, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02004248, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0200437c, (&getFieldF32<1356>));
BOTW_EXPORT(0x020043dc, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020043e4, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020043ec, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020043f4, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x020048e0, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x020048e8, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x020048f0, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x020048f8, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x02007530, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02007640, (&getFieldF32<1356>));
BOTW_EXPORT(0x020076a0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020076a8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020076b0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020076b8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0200adc8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0200aec8, (&getFieldF32<1356>));
BOTW_EXPORT(0x0200aef4, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0200aefc, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0200af04, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0200af0c, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0200bcfc, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0200be04, (&getFieldF32<1356>));
BOTW_EXPORT(0x0200be5c, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0200be64, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0200be6c, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0200be74, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02017354, (&getFieldF32<1356>));
BOTW_EXPORT(0x02017378, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02017380, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02017388, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02017390, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02022298, (&getFieldF32<1356>));
BOTW_EXPORT(0x020222bc, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020222c4, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020222cc, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020222d4, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x020236a4, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x020236ac, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x020236b4, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x020236bc, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x02024344, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02024450, (&getFieldF32<1356>));
BOTW_EXPORT(0x020244b0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020244b8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020244c0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020244c8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0202e7a4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0202f848, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x020341cc, (&getFieldF32<1356>));
BOTW_EXPORT(0x020341f0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020341f8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02034200, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02034208, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0203674c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02036858, (&getFieldF32<1356>));
BOTW_EXPORT(0x020368b8, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020368c0, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020368c8, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020368d0, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x020395fc, (&getFieldF32<1356>));
BOTW_EXPORT(0x02039620, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02039628, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02039630, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02039638, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0204e96c, (&getFieldF32<1356>));
BOTW_EXPORT(0x0204e990, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0204e998, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0204e9a0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0204e9a8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02054424, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0205456c, (&getFieldF32<1356>));
BOTW_EXPORT(0x020545cc, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020545d4, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020545dc, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020545e4, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x020771ac, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x020771b8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x020771c4, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x020ae804, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x020aeb38, (&getFieldF32<1356>));
BOTW_EXPORT(0x020aeb98, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x020aeba0, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x020aeba8, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x020aebb0, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x020af090, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x020b0ad0, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0215f804, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0215f810, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x0215f81c, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02173d78, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02173d84, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02173d90, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x021750d4, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x021750e0, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x021750ec, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02177e38, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02177e44, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02177e50, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x0217a088, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0217a094, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x0217a0a0, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x021d63bc, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x021d63c8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x021d63d4, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02418bd0, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02418bdc, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02418be8, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x0241ba68, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02441ddc, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02441de8, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x024425c8, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x024425d4, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02442700, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x0244270c, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02443984, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02443990, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02443fec, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02443ff8, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02444864, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02444870, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02444d10, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02444d1c, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x02474b8c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02474c98, (&getFieldF32<1356>));
BOTW_EXPORT(0x02474cf0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02474cf8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02474d00, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02474d08, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x024791e0, (&getFieldF32<1356>));
BOTW_EXPORT(0x02479204, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0247920c, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02479214, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0247921c, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0247a634, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0247a740, (&getFieldF32<1356>));
BOTW_EXPORT(0x0247a7a0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0247a7a8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0247a7b0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0247a7b8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0247d530, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x0247d538, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x0247d540, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x0247d548, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x0247ee6c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0247ef70, (&getFieldF32<1356>));
BOTW_EXPORT(0x0247efd0, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0247efd8, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0247efe0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0247efe8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02483be8, (&getFieldF32<1356>));
BOTW_EXPORT(0x02483c0c, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02483c14, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02483c1c, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02483c24, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02484c58, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x02484c60, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x02484c68, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x02484c70, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x0248ba00, (&getFieldF32<1356>));
BOTW_EXPORT(0x0248ba24, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x0248ba2c, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0248ba34, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x0248ba3c, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x024913e8, (&getFieldF32<1356>));
BOTW_EXPORT(0x0249140c, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02491414, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x0249141c, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02491424, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02499dbc, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0249a2e4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0249afc8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x024b5da8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x024b73c8, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x024b73d0, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x024b73d8, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x024b73e0, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x024bc86c, (&getFieldF32<1356>));
BOTW_EXPORT(0x024bc890, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x024bc898, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x024bc8a0, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x024bc8a8, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x0255f474, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0255f480, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02653258, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02653264, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02759958, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02759964, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02779ae0, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02779aec, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x0284b250, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0284b25c, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x0285bfcc, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0285bfd8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02a0ec9c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a26080, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02a2bb8c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a2bb94, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a2bb9c, (&returnConstU32<0x7u>));
BOTW_EXPORT(0x02a2bbc8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a2f634, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02a3de1c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02a3de30, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02a93a54, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a93a5c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02a93a64, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02a93a6c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02aa9bdc, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02aa9be8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02aa9bf4, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02aa9c00, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c08, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c10, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02aa9c18, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02aa9c2c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c34, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c3c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02aa9c48, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c50, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c58, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02aa9c60, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c80, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02aa9c8c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02ae5158, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02ae5160, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af0590, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af059c, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x02af05a4, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x02af05ac, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x02af05b4, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x02af05bc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af05c8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af06bc, (&returnConstU32<0x7u>));
BOTW_EXPORT(0x02af06c4, (&returnConstU32<0x28u>));
BOTW_EXPORT(0x02af06cc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af0808, &updateFields_02af0808);
BOTW_EXPORT(0x02af0850, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af09e0, &updateFields_02af09e0);
BOTW_EXPORT(0x02af38c4, (&testFieldBit<8, 2u, false, 1u>));
BOTW_EXPORT(0x02af38d0, (&maskFieldBits<8, 2u, 0x1u>));
BOTW_EXPORT(0x02af38dc, (&testFieldBit<8, 2u, false, 7u>));
BOTW_EXPORT(0x02af38e8, &updateFields_02af38e8);
BOTW_EXPORT(0x02af446c, (&getFieldU32<1796, 4u, false>));
BOTW_EXPORT(0x02af8254, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af8290, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af82a8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af82b0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af82c0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af82c8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af82d4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02af82f0, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af830c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8314, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af831c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af8328, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8344, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af834c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8354, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af835c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af8364, (&returnConstU32<0x8u>));
BOTW_EXPORT(0x02af837c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8388, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8390, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8398, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83a0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83a8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83b0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83b8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83c0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83c8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83d0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af83dc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8660, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8668, (&getFieldF32<1356>));
BOTW_EXPORT(0x02af8678, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8680, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af8694, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af869c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af86ac, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af86c8, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02af86d0, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02af86d8, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02af86e0, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02af86e8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af90f4, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02af915c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02af92f4, (&getFieldU32<56, 4u, false>));
BOTW_EXPORT(0x02af9648, &updateFields_02af9648);
BOTW_EXPORT(0x02afb09c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb0b0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb0b8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb0c4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb0cc, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02afb154, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x02afb15c, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x02afb164, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x02afb16c, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x02afb174, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb17c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb184, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb18c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb194, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb19c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb1a4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb1ac, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02afb238, &updateFields_02afb238);
BOTW_EXPORT(0x02afc950, (&returnConstU32<0x10549fecu>));
BOTW_EXPORT(0x02afc95c, (&returnConstU32<0x10549fecu>));
BOTW_EXPORT(0x02afca48, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02afd110, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02afd118, &updateFields_02afd118);
BOTW_EXPORT(0x02b000a0, (&maskFieldBits<8, 4u, 0x1u>));
BOTW_EXPORT(0x02b000ac, (&testFieldBit<8, 4u, false, 8u>));
BOTW_EXPORT(0x02b04118, (&testFieldBit<8, 4u, false, 1u>));
BOTW_EXPORT(0x02b048d8, (&testFieldBit<8, 4u, false, 9u>));
BOTW_EXPORT(0x02b04cf4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b05204, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0520c, &updateFields_02b0520c);
BOTW_EXPORT(0x02b05388, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b05390, &updateFields_02b05390);
BOTW_EXPORT(0x02b0717c, &updateFields_02b0717c);
BOTW_EXPORT(0x02b080cc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b080d8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b080e0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b080f0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b080fc, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02b08118, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b08134, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0813c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b08144, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b08150, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0816c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b08174, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b0817c, (&returnConstU32<0x8u>));
BOTW_EXPORT(0x02b08188, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b08194, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0819c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081a4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081ac, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081b4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081bc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081c4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081cc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081d4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081dc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081e8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b081f0, (&getFieldF32<1356>));
BOTW_EXPORT(0x02b08200, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0821c, (&getFieldU32<1348, 4u, false>));
BOTW_EXPORT(0x02b08224, (&getFieldU32<1352, 4u, false>));
BOTW_EXPORT(0x02b0822c, (&getFieldU32<1340, 4u, false>));
BOTW_EXPORT(0x02b08234, (&getFieldU32<1788, 4u, false>));
BOTW_EXPORT(0x02b0823c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b08244, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b08258, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b0d1b4, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b0d850, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b0d858, &updateFields_02b0d858);
BOTW_EXPORT(0x02b14b50, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b14b58, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b14ea8, &updateFields_02b14ea8);
BOTW_EXPORT(0x02b15418, &updateFields_02b15418);
BOTW_EXPORT(0x02b15528, &updateFields_02b15528);
BOTW_EXPORT(0x02b173f8, (&testFieldBit<4, 1u, false, 1u>));
BOTW_EXPORT(0x02b1abf0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b24404, &updateFields_02b24404);
BOTW_EXPORT(0x02b27fa0, &updateFields_02b27fa0);
BOTW_EXPORT(0x02b291d8, &updateFields_02b291d8);
BOTW_EXPORT(0x02b291f8, &updateFields_02b291f8);
BOTW_EXPORT(0x02b2c1f8, (&returnConstU32<0x20000u>));
BOTW_EXPORT(0x02b2c854, &updateFields_02b2c854);
BOTW_EXPORT(0x02b34640, &updateFields_02b34640);
BOTW_EXPORT(0x02b360d8, &updateFields_02b360d8);
BOTW_EXPORT(0x02b364e0, &updateFields_02b364e0);
BOTW_EXPORT(0x02b391c4, &updateFields_02b391c4);
BOTW_EXPORT(0x02b3b7c0, &updateFields_02b3b7c0);
BOTW_EXPORT(0x02b3e054, &updateFields_02b3e054);
BOTW_EXPORT(0x02b46d08, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b46f58, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x02b47fe8, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x02b4d89c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x02b526e8, &updateFields_02b526e8);
BOTW_EXPORT(0x02b52db8, &updateFields_02b52db8);
BOTW_EXPORT(0x02b59960, &updateFields_02b59960);
BOTW_EXPORT(0x02b5baf0, &updateFields_02b5baf0);
BOTW_EXPORT(0x02b7cf48, (&returnConstU32<0x101b0094u>));
BOTW_EXPORT(0x02ba5bb4, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02ba5bc0, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02ba5bcc, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02ba7d68, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02ba7d74, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02ba7d80, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02ba7e2c, (&returnConstU32<0x10549fecu>));
BOTW_EXPORT(0x02ba7e38, (&returnConstU32<0x10549fecu>));
BOTW_EXPORT(0x02bae3e0, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02bae3ec, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02bae3f8, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02bbabac, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02bbabb8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02bbabc4, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02bc3578, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02bc3584, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02bc3590, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02bcbe94, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02bcbea0, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02bcbeac, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02bf2a14, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02bf2a20, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x02bf2a2c, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x02bfe638, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x02c02ec8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02c02f88, (&returnConstU32<0x8u>));
BOTW_EXPORT(0x02c0d81c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02c40578, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x02c44dfc, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x02c4542c, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x02d42fac, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02d45f88, (&getFieldU32<44, 4u, false>));
BOTW_EXPORT(0x02d45f90, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x02d45f98, (&getFieldU32<52, 4u, false>));
BOTW_EXPORT(0x02d45fa0, (&getFieldU32<60, 4u, false>));
BOTW_EXPORT(0x02d4a1f0, (&getFieldU32<48, 4u, false>));
BOTW_EXPORT(0x02d79494, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x02dcf740, &updateFields_02dcf740);
BOTW_EXPORT(0x02de6320, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x02e26ccc, (&maskFieldBits<316, 4u, 0x1u>));
BOTW_EXPORT(0x02e26cfc, (&maskFieldBits<320, 4u, 0x1u>));
BOTW_EXPORT(0x02e26d08, (&testFieldBit<320, 4u, false, 1u>));
BOTW_EXPORT(0x02e26d14, (&testFieldBit<320, 4u, false, 2u>));
BOTW_EXPORT(0x02e26d20, (&testFieldBit<320, 4u, false, 3u>));
BOTW_EXPORT(0x02e26d2c, (&testFieldBit<320, 4u, false, 4u>));
BOTW_EXPORT(0x02e26d38, (&testFieldBit<320, 4u, false, 5u>));
BOTW_EXPORT(0x02e26d44, (&testFieldBit<320, 4u, false, 6u>));
BOTW_EXPORT(0x02e26d90, (&testFieldBit<320, 4u, false, 8u>));
BOTW_EXPORT(0x02e29650, &updateFields_02e29650);
BOTW_EXPORT(0x02e2966c, &updateFields_02e2966c);
BOTW_EXPORT(0x02e296b8, &updateFields_02e296b8);
BOTW_EXPORT(0x02e2a00c, &updateFields_02e2a00c);
BOTW_EXPORT(0x02e2a278, &updateFields_02e2a278);
BOTW_EXPORT(0x02e2a5a4, &updateFields_02e2a5a4);
BOTW_EXPORT(0x02e34cf4, &updateFields_02e34cf4);
BOTW_EXPORT(0x02e37ba4, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x02e37c80, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x02e57b70, &updateFields_02e57b70);
BOTW_EXPORT(0x02e5f298, &updateFields_02e5f298);
BOTW_EXPORT(0x02e5f2a8, &updateFields_02e5f2a8);
BOTW_EXPORT(0x02e67808, &updateFields_02e67808);
BOTW_EXPORT(0x02e687fc, &updateFields_02e687fc);
BOTW_EXPORT(0x02e6ab30, &updateFields_02e6ab30);
BOTW_EXPORT(0x02e6b73c, &updateFields_02e6b73c);
BOTW_EXPORT(0x02e715d4, &updateFields_02e715d4);
BOTW_EXPORT(0x02e7f688, (&maskFieldBits<24, 4u, 0x1u>));
BOTW_EXPORT(0x02e89c24, &updateFields_02e89c24);
BOTW_EXPORT(0x02e8e164, &updateFields_02e8e164);
BOTW_EXPORT(0x02e8e178, &updateFields_02e8e178);
BOTW_EXPORT(0x02e908d0, &updateFields_02e908d0);
BOTW_EXPORT(0x02e9d05c, &updateFields_02e9d05c);
BOTW_EXPORT(0x02e9d070, (&clearFieldBits32<4, 0xfffffffdu>));
BOTW_EXPORT(0x02ea7cf8, &updateFields_02ea7cf8);
BOTW_EXPORT(0x02ea8a90, &updateFields_02ea8a90);
BOTW_EXPORT(0x02ea9588, &updateFields_02ea9588);
BOTW_EXPORT(0x02ea98c0, &updateFields_02ea98c0);
BOTW_EXPORT(0x02ea9b5c, (&maskFieldBits<12636, 4u, 0x1u>));
BOTW_EXPORT(0x02eaa5d0, &updateFields_02eaa5d0);
BOTW_EXPORT(0x02eaa5fc, &updateFields_02eaa5fc);
BOTW_EXPORT(0x02eab064, &updateFields_02eab064);
BOTW_EXPORT(0x02eab344, &updateFields_02eab344);
BOTW_EXPORT(0x02eab354, &updateFields_02eab354);
BOTW_EXPORT(0x02ecb29c, &updateFields_02ecb29c);
BOTW_EXPORT(0x02ecdd78, &updateFields_02ecdd78);
BOTW_EXPORT(0x02eceaa0, &updateFields_02eceaa0);
BOTW_EXPORT(0x02ecf5b4, &updateFields_02ecf5b4);
BOTW_EXPORT(0x02ed32f8, &updateFields_02ed32f8);
BOTW_EXPORT(0x02ed4b54, &updateFields_02ed4b54);
BOTW_EXPORT(0x02ed5328, &updateFields_02ed5328);
BOTW_EXPORT(0x02ed5f54, &updateFields_02ed5f54);
BOTW_EXPORT(0x02ee7ad4, &updateFields_02ee7ad4);
BOTW_EXPORT(0x02ef7184, &updateFields_02ef7184);
BOTW_EXPORT(0x02ef784c, &updateFields_02ef784c);
BOTW_EXPORT(0x02f03dac, &updateFields_02f03dac);
BOTW_EXPORT(0x02f0577c, &updateFields_02f0577c);
BOTW_EXPORT(0x02f06fd4, &updateFields_02f06fd4);
BOTW_EXPORT(0x02f079d4, &updateFields_02f079d4);
BOTW_EXPORT(0x02f09224, &updateFields_02f09224);
BOTW_EXPORT(0x02f09fa8, &updateFields_02f09fa8);
BOTW_EXPORT(0x02f0c4f0, &updateFields_02f0c4f0);
BOTW_EXPORT(0x02f0cecc, (&getFieldU32<14, 2u, true>));
BOTW_EXPORT(0x02f15d0c, &updateFields_02f15d0c);
BOTW_EXPORT(0x02f1a560, &updateFields_02f1a560);
BOTW_EXPORT(0x02f1b894, &updateFields_02f1b894);
BOTW_EXPORT(0x02f1c434, &updateFields_02f1c434);
BOTW_EXPORT(0x02f1c930, &updateFields_02f1c930);
BOTW_EXPORT(0x02f1f318, &updateFields_02f1f318);
BOTW_EXPORT(0x02f21874, &updateFields_02f21874);
BOTW_EXPORT(0x02f2268c, &updateFields_02f2268c);
BOTW_EXPORT(0x02f245c8, &updateFields_02f245c8);
BOTW_EXPORT(0x02f25998, &updateFields_02f25998);
BOTW_EXPORT(0x02f265f4, &updateFields_02f265f4);
BOTW_EXPORT(0x02f2729c, &updateFields_02f2729c);
BOTW_EXPORT(0x02f2ab44, &updateFields_02f2ab44);
BOTW_EXPORT(0x02f2d0cc, &updateFields_02f2d0cc);
BOTW_EXPORT(0x02f2ff4c, &updateFields_02f2ff4c);
BOTW_EXPORT(0x02f30aa4, &updateFields_02f30aa4);
BOTW_EXPORT(0x02f30abc, &updateFields_02f30abc);
BOTW_EXPORT(0x02f30cb0, &updateFields_02f30cb0);
BOTW_EXPORT(0x02f30cc4, &updateFields_02f30cc4);
BOTW_EXPORT(0x02f30cd8, &updateFields_02f30cd8);
BOTW_EXPORT(0x02f32320, &updateFields_02f32320);
BOTW_EXPORT(0x02f326b0, &updateFields_02f326b0);
BOTW_EXPORT(0x02f34310, &updateFields_02f34310);
BOTW_EXPORT(0x02f37e64, &updateFields_02f37e64);
BOTW_EXPORT(0x02f390e0, &updateFields_02f390e0);
BOTW_EXPORT(0x02f50abc, &updateFields_02f50abc);
BOTW_EXPORT(0x02f50ad4, &updateFields_02f50ad4);
BOTW_EXPORT(0x02f53ce8, &updateFields_02f53ce8);
BOTW_EXPORT(0x02f7ee58, &updateFields_02f7ee58);
BOTW_EXPORT(0x02f8ef64, &updateFields_02f8ef64);
BOTW_EXPORT(0x02f9ba28, &updateFields_02f9ba28);
BOTW_EXPORT(0x02fa80a8, &updateFields_02fa80a8);
BOTW_EXPORT(0x02fc9b68, &updateFields_02fc9b68);
BOTW_EXPORT(0x02fc9bfc, &updateFields_02fc9bfc);
BOTW_EXPORT(0x02fccde4, &updateFields_02fccde4);
BOTW_EXPORT(0x02fd47f8, &updateFields_02fd47f8);
BOTW_EXPORT(0x02fd7130, &updateFields_02fd7130);
BOTW_EXPORT(0x02fdfb68, &updateFields_02fdfb68);
BOTW_EXPORT(0x02fe2b18, &updateFields_02fe2b18);
BOTW_EXPORT(0x02fe7174, &updateFields_02fe7174);
BOTW_EXPORT(0x02fecb68, &updateFields_02fecb68);
BOTW_EXPORT(0x02fef4cc, &updateFields_02fef4cc);
BOTW_EXPORT(0x02ffefe4, &updateFields_02ffefe4);
BOTW_EXPORT(0x03019fc0, &updateFields_03019fc0);
BOTW_EXPORT(0x0305930c, &updateFields_0305930c);
BOTW_EXPORT(0x03060c60, &updateFields_03060c60);
BOTW_EXPORT(0x03070ea0, &updateFields_03070ea0);
BOTW_EXPORT(0x0310ca3c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03125f08, (&testFieldBit<16, 4u, false, 2u>));
BOTW_EXPORT(0x03125f14, (&testFieldBit<16, 4u, false, 3u>));
BOTW_EXPORT(0x03125f20, (&testFieldBit<16, 4u, false, 4u>));
BOTW_EXPORT(0x03188c88, &updateFields_03188c88);
BOTW_EXPORT(0x03188ca4, &updateFields_03188ca4);
BOTW_EXPORT(0x0318ada0, (&testFieldBit<96, 2u, false, 4u>));
BOTW_EXPORT(0x0318fe70, (&maskFieldBits<92, 4u, 0x1u>));
BOTW_EXPORT(0x031983b0, (&testFieldBit<134, 1u, false, 5u>));
BOTW_EXPORT(0x031983bc, (&testFieldBit<134, 1u, false, 6u>));
BOTW_EXPORT(0x03198ef4, &updateFields_03198ef4);
BOTW_EXPORT(0x031992ec, &updateFields_031992ec);
BOTW_EXPORT(0x031999ac, &updateFields_031999ac);
BOTW_EXPORT(0x031a3cc4, (&setFieldBits32<184, 0x80u>));
BOTW_EXPORT(0x031a78cc, (&testFieldBit<356, 4u, false, 5u>));
BOTW_EXPORT(0x031a78d8, (&testFieldBit<356, 4u, false, 4u>));
BOTW_EXPORT(0x031a7fd0, (&clearFieldBits32<356, 0xfffffffeu>));
BOTW_EXPORT(0x031a7fe0, (&clearFieldBits32<356, 0xfffffffdu>));
BOTW_EXPORT(0x031a81a0, (&clearFieldBits32<356, 0xffffffdfu>));
BOTW_EXPORT(0x031a9590, (&maskFieldBits<32, 4u, 0x1u>));
BOTW_EXPORT(0x031b59cc, &updateFields_031b59cc);
BOTW_EXPORT(0x031cb61c, &updateFields_031cb61c);
BOTW_EXPORT(0x031e444c, &updateFields_031e444c);
BOTW_EXPORT(0x031e4460, &updateFields_031e4460);
BOTW_EXPORT(0x031f5cbc, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03202390, (&setFieldBits32<1840, 0x4u>));
BOTW_EXPORT(0x0322ee34, (&maskFieldBits<8, 1u, 0x1u>));
BOTW_EXPORT(0x03231b70, &updateFields_03231b70);
BOTW_EXPORT(0x03231f90, &updateFields_03231f90);
BOTW_EXPORT(0x0324d1a0, (&maskFieldBits<0, 1u, 0x1u>));
BOTW_EXPORT(0x0324d1d0, (&testFieldBit<0, 1u, false, 1u>));
BOTW_EXPORT(0x0324d200, (&testFieldBit<0, 1u, false, 2u>));
BOTW_EXPORT(0x0324d230, (&testFieldBit<0, 1u, false, 3u>));
BOTW_EXPORT(0x03271260, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0327ec18, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0328216c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03282ae4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0328586c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x032863e8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0328898c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0328d5e4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x032f1b44, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03304414, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03304fd4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03321fd4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0332256c, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03322ab0, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0332ea80, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03369b28, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0338c3a0, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0338fba4, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x033afff8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x033bcaa0, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x033d42a4, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x0340a748, (&setFieldBits32<352, 0x10000u>));
BOTW_EXPORT(0x0340afac, &updateFields_0340afac);
BOTW_EXPORT(0x0342a580, (&returnConstU32<0xa1b0fa00u>));
BOTW_EXPORT(0x0342fbf0, &updateFields_0342fbf0);
BOTW_EXPORT(0x0344a37c, &updateFields_0344a37c);
BOTW_EXPORT(0x0344a50c, (&maskFieldBits<230, 2u, 0x1u>));
BOTW_EXPORT(0x0344b84c, &updateFields_0344b84c);
BOTW_EXPORT(0x0344ba24, &updateFields_0344ba24);
BOTW_EXPORT(0x0344ba40, &updateFields_0344ba40);
BOTW_EXPORT(0x0344fbf8, &updateFields_0344fbf8);
BOTW_EXPORT(0x03458964, (&testFieldBit<38, 2u, false, 1u>));
BOTW_EXPORT(0x03458ca8, (&maskFieldBits<38, 2u, 0x1u>));
BOTW_EXPORT(0x03462d78, &updateFields_03462d78);
BOTW_EXPORT(0x03486c10, (&maskFieldBits<84, 4u, 0x1u>));
BOTW_EXPORT(0x03486c1c, (&testFieldBit<84, 4u, false, 1u>));
BOTW_EXPORT(0x03486e00, (&testFieldBit<84, 4u, false, 5u>));
BOTW_EXPORT(0x034a2a48, &updateFields_034a2a48);
BOTW_EXPORT(0x034a4004, (&testFieldBit<168, 4u, false, 18u>));
BOTW_EXPORT(0x034a5150, &updateFields_034a5150);
BOTW_EXPORT(0x034b3d78, &updateFields_034b3d78);
BOTW_EXPORT(0x034b8d64, &updateFields_034b8d64);
BOTW_EXPORT(0x034bfbd0, (&setFieldBits32<16, 0x2000000u>));
BOTW_EXPORT(0x034bfbe0, (&clearFieldBits32<16, 0xfdffffffu>));
BOTW_EXPORT(0x034c9d94, &updateFields_034c9d94);
BOTW_EXPORT(0x034c9da8, &updateFields_034c9da8);
BOTW_EXPORT(0x034e5dc4, &updateFields_034e5dc4);
BOTW_EXPORT(0x034eee74, (&maskFieldBits<0, 1u, 0x1u>));
BOTW_EXPORT(0x034f0640, &updateFields_034f0640);
BOTW_EXPORT(0x034f1c60, (&maskFieldBits<8, 1u, 0x1u>));
BOTW_EXPORT(0x034f2700, &updateFields_034f2700);
BOTW_EXPORT(0x034f2a94, (&maskFieldBits<0, 1u, 0x1u>));
BOTW_EXPORT(0x034f3144, (&testFieldBit<0, 1u, false, 1u>));
BOTW_EXPORT(0x034f546c, (&testFieldBit<0, 1u, false, 2u>));
BOTW_EXPORT(0x034fb8f8, (&testFieldBit<0, 1u, false, 2u>));
BOTW_EXPORT(0x034fbaa8, (&maskFieldBits<8, 1u, 0x1u>));
BOTW_EXPORT(0x034fbc28, &updateFields_034fbc28);
BOTW_EXPORT(0x034fc0f8, &updateFields_034fc0f8);
BOTW_EXPORT(0x034fcfe4, (&returnConstU32<0x20u>));
BOTW_EXPORT(0x034fcfec, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x034fd188, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x034fd190, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x034fdb5c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0354f388, &updateFields_0354f388);
BOTW_EXPORT(0x03558278, &updateFields_03558278);
BOTW_EXPORT(0x0355b744, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03564aa4, &updateFields_03564aa4);
BOTW_EXPORT(0x035705a4, &updateFields_035705a4);
BOTW_EXPORT(0x03577440, &updateFields_03577440);
BOTW_EXPORT(0x0357df88, (&maskFieldBits<152, 1u, 0x1u>));
BOTW_EXPORT(0x03587a30, &updateFields_03587a30);
BOTW_EXPORT(0x0358a530, &updateFields_0358a530);
BOTW_EXPORT(0x0359137c, &updateFields_0359137c);
BOTW_EXPORT(0x03595858, (&setFieldBits32<100, 0xcu>));
BOTW_EXPORT(0x03595aa4, &updateFields_03595aa4);
BOTW_EXPORT(0x035965b0, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x03596da8, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x0359e58c, &updateFields_0359e58c);
BOTW_EXPORT(0x035cf514, &updateFields_035cf514);
BOTW_EXPORT(0x035d26e0, &updateFields_035d26e0);
BOTW_EXPORT(0x035d3820, &updateFields_035d3820);
BOTW_EXPORT(0x035ee59c, (&clearFieldBits32<28, 0xfffffff9u>));
BOTW_EXPORT(0x035f6d70, &updateFields_035f6d70);
BOTW_EXPORT(0x03600450, &updateFields_03600450);
BOTW_EXPORT(0x0360335c, &updateFields_0360335c);
BOTW_EXPORT(0x03603988, &updateFields_03603988);
BOTW_EXPORT(0x0360891c, &updateFields_0360891c);
BOTW_EXPORT(0x03608d20, &updateFields_03608d20);
BOTW_EXPORT(0x03625c80, &updateFields_03625c80);
BOTW_EXPORT(0x03625d78, &updateFields_03625d78);
BOTW_EXPORT(0x036264ec, &updateFields_036264ec);
BOTW_EXPORT(0x036265e4, &updateFields_036265e4);
BOTW_EXPORT(0x03626c24, &updateFields_03626c24);
BOTW_EXPORT(0x0362978c, &updateFields_0362978c);
BOTW_EXPORT(0x036399dc, &updateFields_036399dc);
BOTW_EXPORT(0x0363b05c, &updateFields_0363b05c);
BOTW_EXPORT(0x03640bcc, &updateFields_03640bcc);
BOTW_EXPORT(0x0365cd68, &updateFields_0365cd68);
BOTW_EXPORT(0x0365df54, &updateFields_0365df54);
BOTW_EXPORT(0x0365ec84, &updateFields_0365ec84);
BOTW_EXPORT(0x0365f204, &updateFields_0365f204);
BOTW_EXPORT(0x03671b08, &updateFields_03671b08);
BOTW_EXPORT(0x03677560, &updateFields_03677560);
BOTW_EXPORT(0x036792d4, &updateFields_036792d4);
BOTW_EXPORT(0x0369f3e0, &updateFields_0369f3e0);
BOTW_EXPORT(0x036a02b4, &updateFields_036a02b4);
BOTW_EXPORT(0x036a05b4, &updateFields_036a05b4);
BOTW_EXPORT(0x03700a38, &updateFields_03700a38);
BOTW_EXPORT(0x0370be80, &updateFields_0370be80);
BOTW_EXPORT(0x03712a24, &updateFields_03712a24);
BOTW_EXPORT(0x03719c1c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719d54, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719d6c, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x03719d74, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03719d7c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03719dc0, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03719dc8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719dd0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719de0, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x03719de8, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x03719df0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719df8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03719e04, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0371b464, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0371b4e0, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0371b4ec, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0371b558, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0371b580, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0371b65c, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x0371b6a4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0371b6bc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0371b6c4, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0371b6d0, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0371b70c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03722c30, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03722c38, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03722c60, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03722c68, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x03722c90, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03722c98, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03722cc0, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03722cc8, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03722cf0, (&returnConstU32<0xcu>));
BOTW_EXPORT(0x03722cf8, (&returnConstU32<0x7u>));
BOTW_EXPORT(0x03722d90, (&returnConstU32<0x20u>));
BOTW_EXPORT(0x03722f68, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x03722fb0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03722fc8, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03722fd0, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03723018, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03723024, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03723494, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x0372349c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x037235a0, (&returnConstU32<0x4a8u>));
BOTW_EXPORT(0x037235a8, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03723768, (&returnConstU32<0x248u>));
BOTW_EXPORT(0x03723770, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03723a7c, (&returnConstU32<0x508u>));
BOTW_EXPORT(0x03723a84, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03723c44, (&returnConstU32<0x2f4u>));
BOTW_EXPORT(0x03723c4c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03723e0c, (&returnConstU32<0x30cu>));
BOTW_EXPORT(0x03723e14, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03724220, (&returnConstU32<0x324u>));
BOTW_EXPORT(0x03724228, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03724510, (&returnConstU32<0x2ccu>));
BOTW_EXPORT(0x03724518, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x037246d8, (&returnConstU32<0x2d0u>));
BOTW_EXPORT(0x037246e0, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03724c64, (&returnConstU32<0x2ecu>));
BOTW_EXPORT(0x03724c6c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03725610, (&returnConstU32<0x344u>));
BOTW_EXPORT(0x03725618, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03725f50, (&returnConstU32<0x244u>));
BOTW_EXPORT(0x03725f58, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372765c, (&returnConstU32<0x9f0u>));
BOTW_EXPORT(0x03727664, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03727a28, (&returnConstU32<0x2d4u>));
BOTW_EXPORT(0x03727a30, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03727df4, (&returnConstU32<0x2accu>));
BOTW_EXPORT(0x03727dfc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03728324, (&returnConstU32<0x248u>));
BOTW_EXPORT(0x0372832c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03729550, (&returnConstU32<0x70cu>));
BOTW_EXPORT(0x03729558, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372a7d4, (&returnConstU32<0x27cu>));
BOTW_EXPORT(0x0372a7dc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372af10, (&returnConstU32<0x27cu>));
BOTW_EXPORT(0x0372af18, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372b64c, (&returnConstU32<0x27cu>));
BOTW_EXPORT(0x0372b654, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372be30, (&returnConstU32<0x2ccu>));
BOTW_EXPORT(0x0372be38, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372c44c, (&returnConstU32<0x564u>));
BOTW_EXPORT(0x0372c454, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372cae0, (&returnConstU32<0x35cu>));
BOTW_EXPORT(0x0372cae8, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372d15c, (&returnConstU32<0x244u>));
BOTW_EXPORT(0x0372d164, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372d528, (&returnConstU32<0x24cu>));
BOTW_EXPORT(0x0372d530, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372d8f4, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x0372d8fc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372de54, (&returnConstU32<0x248u>));
BOTW_EXPORT(0x0372de5c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0372e3b4, (&returnConstU32<0x1d8u>));
BOTW_EXPORT(0x0372e3bc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03771898, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03771ecc, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03771ed8, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03771ef4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03771f1c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03771f38, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x03771f60, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03771f7c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03771fa4, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03771fc0, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03771fe8, (&returnConstU32<0xcu>));
BOTW_EXPORT(0x03772004, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x0377204c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03772064, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x0377206c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037720a0, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037720ac, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037720e8, (&returnConstU32<0x6e88u>));
BOTW_EXPORT(0x037720f0, (&returnConstU32<0x1030e2ecu>));
BOTW_EXPORT(0x037720fc, (&returnConstU32<0x1030e270u>));
BOTW_EXPORT(0x03772108, (&returnConstU32<0x1030e29cu>));
BOTW_EXPORT(0x03772114, (&returnConstU32<0x1030ec38u>));
BOTW_EXPORT(0x03772120, (&returnConstU32<0x1030ebc0u>));
BOTW_EXPORT(0x0377212c, (&returnConstU32<0x1030ec44u>));
BOTW_EXPORT(0x03772138, (&returnConstU32<0x1030ec54u>));
BOTW_EXPORT(0x03772144, (&returnConstU32<0x1030ec60u>));
BOTW_EXPORT(0x03772150, (&returnConstU32<0x1030e2f4u>));
BOTW_EXPORT(0x0377215c, (&returnConstU32<0x1030ec6cu>));
BOTW_EXPORT(0x03772168, (&returnConstU32<0x1030eb6cu>));
BOTW_EXPORT(0x03772174, (&returnConstU32<0x1030ec7cu>));
BOTW_EXPORT(0x03772180, (&returnConstU32<0x1030ec88u>));
BOTW_EXPORT(0x0377218c, (&returnConstU32<0x1030e290u>));
BOTW_EXPORT(0x03772198, (&returnConstU32<0x1030ec94u>));
BOTW_EXPORT(0x037721a4, (&returnConstU32<0x1030e2a4u>));
BOTW_EXPORT(0x037721b0, (&returnConstU32<0x1030e2fcu>));
BOTW_EXPORT(0x037721bc, (&returnConstU32<0x1030e294u>));
BOTW_EXPORT(0x037721c8, (&returnConstU32<0x1030eca0u>));
BOTW_EXPORT(0x037721d4, (&returnConstU32<0x1030eb78u>));
BOTW_EXPORT(0x037721e0, (&returnConstU32<0x1030ecb0u>));
BOTW_EXPORT(0x037721ec, (&returnConstU32<0x1030e304u>));
BOTW_EXPORT(0x037721f8, (&returnConstU32<0x1030e30cu>));
BOTW_EXPORT(0x03772204, (&returnConstU32<0x1030e314u>));
BOTW_EXPORT(0x03772210, (&returnConstU32<0x1030e2acu>));
BOTW_EXPORT(0x0377221c, (&returnConstU32<0x1030eb84u>));
BOTW_EXPORT(0x03772228, (&returnConstU32<0x1030ebccu>));
BOTW_EXPORT(0x03772234, (&returnConstU32<0x1030ecc4u>));
BOTW_EXPORT(0x03772240, (&returnConstU32<0x1030ecd0u>));
BOTW_EXPORT(0x0377224c, (&returnConstU32<0x1030eb90u>));
BOTW_EXPORT(0x03772258, (&returnConstU32<0x1030ece0u>));
BOTW_EXPORT(0x03772264, (&returnConstU32<0x1030e31cu>));
BOTW_EXPORT(0x03772270, (&returnConstU32<0x1030e2b4u>));
BOTW_EXPORT(0x0377227c, (&returnConstU32<0x1030e2bcu>));
BOTW_EXPORT(0x03772288, (&returnConstU32<0x1030e324u>));
BOTW_EXPORT(0x03772294, (&returnConstU32<0x1030ececu>));
BOTW_EXPORT(0x037722a0, (&returnConstU32<0x1030ebd8u>));
BOTW_EXPORT(0x037722ac, (&returnConstU32<0x1030ecf8u>));
BOTW_EXPORT(0x037722b8, (&returnConstU32<0x1030e298u>));
BOTW_EXPORT(0x037722c4, (&returnConstU32<0x1030ed08u>));
BOTW_EXPORT(0x037722d0, (&returnConstU32<0x1030e32cu>));
BOTW_EXPORT(0x037722dc, (&returnConstU32<0x1030ed18u>));
BOTW_EXPORT(0x037722e8, (&returnConstU32<0x1030e334u>));
BOTW_EXPORT(0x037722f4, (&returnConstU32<0x1030ed24u>));
BOTW_EXPORT(0x03772300, (&returnConstU32<0x1030ed38u>));
BOTW_EXPORT(0x0377230c, (&returnConstU32<0x1030ebe4u>));
BOTW_EXPORT(0x03772318, (&returnConstU32<0x1030ebf0u>));
BOTW_EXPORT(0x03772324, (&returnConstU32<0x1030ed48u>));
BOTW_EXPORT(0x03772330, (&returnConstU32<0x1030e33cu>));
BOTW_EXPORT(0x0377233c, (&returnConstU32<0x1030e344u>));
BOTW_EXPORT(0x03772348, (&returnConstU32<0x1030e34cu>));
BOTW_EXPORT(0x03772354, (&returnConstU32<0x1030e2c4u>));
BOTW_EXPORT(0x03772360, (&returnConstU32<0x1030ebfcu>));
BOTW_EXPORT(0x0377236c, (&returnConstU32<0x1030eb9cu>));
BOTW_EXPORT(0x03772378, (&returnConstU32<0x1030ed54u>));
BOTW_EXPORT(0x03772384, (&returnConstU32<0x1030ed60u>));
BOTW_EXPORT(0x03772390, (&returnConstU32<0x1030ed70u>));
BOTW_EXPORT(0x0377239c, (&returnConstU32<0x1030ed80u>));
BOTW_EXPORT(0x037723a8, (&returnConstU32<0x1030ed8cu>));
BOTW_EXPORT(0x037723b4, (&returnConstU32<0x1030eba8u>));
BOTW_EXPORT(0x037723c0, (&returnConstU32<0x1030e2ccu>));
BOTW_EXPORT(0x037723cc, (&returnConstU32<0x1030ed98u>));
BOTW_EXPORT(0x037723d8, (&returnConstU32<0x1030e354u>));
BOTW_EXPORT(0x037723e4, (&returnConstU32<0x1030eda4u>));
BOTW_EXPORT(0x037723f0, (&returnConstU32<0x1030ec08u>));
BOTW_EXPORT(0x037723fc, (&returnConstU32<0x1030edb0u>));
BOTW_EXPORT(0x03772408, (&returnConstU32<0x1030ec14u>));
BOTW_EXPORT(0x03772414, (&returnConstU32<0x1030e35cu>));
BOTW_EXPORT(0x03772420, (&returnConstU32<0x1030e364u>));
BOTW_EXPORT(0x0377242c, (&returnConstU32<0x1030e278u>));
BOTW_EXPORT(0x03772438, (&returnConstU32<0x1030edc0u>));
BOTW_EXPORT(0x03772444, (&returnConstU32<0x1030e2d4u>));
BOTW_EXPORT(0x03772450, (&returnConstU32<0x1030ec24u>));
BOTW_EXPORT(0x0377245c, (&returnConstU32<0x1030edd0u>));
BOTW_EXPORT(0x03772468, (&returnConstU32<0x1030e2dcu>));
BOTW_EXPORT(0x03772474, (&returnConstU32<0x1030e280u>));
BOTW_EXPORT(0x03772480, (&returnConstU32<0x1030ebb4u>));
BOTW_EXPORT(0x0377248c, (&returnConstU32<0x1030e288u>));
BOTW_EXPORT(0x03772498, (&returnConstU32<0x1030eddcu>));
BOTW_EXPORT(0x037752d4, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037752f0, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x037752fc, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03775318, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03775340, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0377535c, (&returnConstU32<0x2u>));
BOTW_EXPORT(0x03775384, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x037753a0, (&returnConstU32<0x11u>));
BOTW_EXPORT(0x037753c8, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x037753e4, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0377540c, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03775428, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03775450, (&returnConstU32<0xcu>));
BOTW_EXPORT(0x03775628, (&returnConstU32<0x14u>));
BOTW_EXPORT(0x03775670, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03775688, (&returnConstU32<0x4u>));
BOTW_EXPORT(0x03775690, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0377569c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037756d8, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03788ec4, &updateFields_03788ec4);
BOTW_EXPORT(0x0378bdd0, &updateFields_0378bdd0);
BOTW_EXPORT(0x0378c22c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c234, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c23c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c254, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c268, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c27c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0378c2a8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0378c4fc, &updateFields_0378c4fc);
BOTW_EXPORT(0x0378c874, (&getFieldU32<8, 4u, false>));
BOTW_EXPORT(0x0378cb88, &updateFields_0378cb88);
BOTW_EXPORT(0x03790804, &updateFields_03790804);
BOTW_EXPORT(0x037934dc, &updateFields_037934dc);
BOTW_EXPORT(0x037948ec, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x037948f8, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x03794904, (&testFieldBit<11, 1u, false, 2u>));
BOTW_EXPORT(0x03794910, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794918, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794920, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03794928, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0379493c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794944, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0379494c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03794958, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794960, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794968, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x03794970, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x03794990, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b153c, &updateFields_037b153c);
BOTW_EXPORT(0x037b4e74, (&testFieldBit<868, 4u, false, 6u>));
BOTW_EXPORT(0x037b50bc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50c4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50cc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50d4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50dc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50e4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50ec, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50f4, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b50fc, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b5104, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b510c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b5114, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b511c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b5124, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b512c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b5134, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b5140, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b9114, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x037b9120, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x037b912c, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b9134, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b913c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037b9144, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037b9158, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b9160, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037b9168, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x037b91fc, (&getFieldU32<24, 4u, false>));
BOTW_EXPORT(0x037b9224, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x037d3414, &updateFields_037d3414);
BOTW_EXPORT(0x037d6bec, &updateFields_037d6bec);
BOTW_EXPORT(0x037d6ee8, &updateFields_037d6ee8);
BOTW_EXPORT(0x037d7204, (&testFieldBit<152, 1u, false, 3u>));
BOTW_EXPORT(0x037d7470, (&testFieldBit<152, 1u, false, 7u>));
BOTW_EXPORT(0x037d747c, (&testFieldBit<152, 1u, false, 6u>));
BOTW_EXPORT(0x037de398, (&maskFieldBits<8, 1u, 0x1u>));
BOTW_EXPORT(0x037de3bc, (&testFieldBit<8, 1u, false, 4u>));
BOTW_EXPORT(0x037de3c8, (&testFieldBit<8, 1u, false, 3u>));
BOTW_EXPORT(0x037e5f50, (&testFieldBit<0, 1u, false, 1u>));
BOTW_EXPORT(0x037e5f5c, &updateFields_037e5f5c);
BOTW_EXPORT(0x037e655c, (&testFieldBit<0, 1u, false, 3u>));
BOTW_EXPORT(0x037ed488, (&testFieldBit<208, 4u, false, 2u>));
BOTW_EXPORT(0x037f1760, (&clearFieldBits32<208, 0xfffdffffu>));
BOTW_EXPORT(0x037f599c, (&testFieldBit<8, 4u, false, 15u>));
BOTW_EXPORT(0x037f5a24, (&maskFieldBits<4, 1u, 0x1u>));
BOTW_EXPORT(0x037f61dc, &updateFields_037f61dc);
BOTW_EXPORT(0x037f61e8, (&setFieldBits32<8, 0x10000u>));
BOTW_EXPORT(0x037f61f8, (&testFieldBit<8, 4u, false, 16u>));
BOTW_EXPORT(0x037fba78, &updateFields_037fba78);
BOTW_EXPORT(0x03812c1c, &updateFields_03812c1c);
BOTW_EXPORT(0x0381f9c0, &updateFields_0381f9c0);
BOTW_EXPORT(0x038308e4, &updateFields_038308e4);
BOTW_EXPORT(0x03833320, &updateFields_03833320);
BOTW_EXPORT(0x038400c4, (&getFieldU32<0, 4u, false>));
BOTW_EXPORT(0x038400cc, (&returnConstU32<0x1bu>));
BOTW_EXPORT(0x0384027c, &updateFields_0384027c);
BOTW_EXPORT(0x0384b24c, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0384b254, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x0384b2c0, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0384b2cc, (&returnConstU32<0x1u>));
BOTW_EXPORT(0x0384b2d8, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x0384b2e0, (&returnConstU32<0xffffffffu>));
BOTW_EXPORT(0x0384b2e8, (&returnConstU32<0x0u>));
BOTW_EXPORT(0x0385ad9c, (&testFieldBit<16, 4u, false, 2u>));
BOTW_EXPORT(0x0385ada8, (&testFieldBit<16, 4u, false, 3u>));
BOTW_EXPORT(0x0385adb4, (&testFieldBit<16, 4u, false, 4u>));
BOTW_EXPORT(0x0385bde8, (&testFieldBit<11, 1u, false, 1u>));
BOTW_EXPORT(0x0385bdf4, (&maskFieldBits<11, 1u, 0x1u>));
BOTW_EXPORT(0x0385c02c, &updateFields_0385c02c);
BOTW_EXPORT(0x0385c048, &updateFields_0385c048);
BOTW_EXPORT(0x0385fc8c, &updateFields_0385fc8c);
BOTW_EXPORT(0x0386022c, &updateFields_0386022c);
BOTW_EXPORT(0x03862884, (&getFieldU32<6, 2u, true>));
BOTW_EXPORT(0x038638fc, (&getFieldU32<6, 2u, true>));
BOTW_EXPORT(0x03865c0c, (&getFieldU32<6, 2u, true>));
BOTW_EXPORT(0x03880664, &updateFields_03880664);
BOTW_EXPORT(0x03890b18, &updateFields_03890b18);
BOTW_EXPORT(0x0389ff50, &updateFields_0389ff50);
BOTW_EXPORT(0x038a5440, &updateFields_038a5440);
BOTW_EXPORT(0x038b6a40, (&testFieldBit<76, 4u, false, 1u>));
BOTW_EXPORT(0x038b7b4c, (&testFieldBit<76, 4u, false, 1u>));
BOTW_EXPORT(0x038b8328, (&maskFieldBits<76, 4u, 0x1u>));
BOTW_EXPORT(0x038b9434, (&testFieldBit<76, 4u, false, 1u>));
BOTW_EXPORT(0x038ba104, (&testFieldBit<76, 4u, false, 1u>));
BOTW_EXPORT(0x038ba2fc, &updateFields_038ba2fc);
BOTW_EXPORT(0x038babfc, (&maskFieldBits<76, 4u, 0x1u>));
BOTW_EXPORT(0x038bc700, (&maskFieldBits<76, 4u, 0x1u>));
BOTW_EXPORT(0x038bdea4, (&maskFieldBits<76, 4u, 0x1u>));
BOTW_EXPORT(0x038caa68, &updateFields_038caa68);
BOTW_EXPORT(0x038dbdcc, &updateFields_038dbdcc);
BOTW_EXPORT(0x038e0fe4, &updateFields_038e0fe4);
BOTW_EXPORT(0x038e0ff4, &updateFields_038e0ff4);
BOTW_EXPORT(0x038e8718, &updateFields_038e8718);
BOTW_EXPORT(0x038e9fac, &updateFields_038e9fac);
BOTW_EXPORT(0x038f5d8c, &updateFields_038f5d8c);
BOTW_EXPORT(0x038fe69c, &updateFields_038fe69c);
BOTW_EXPORT(0x03949e4c, &updateFields_03949e4c);
BOTW_EXPORT(0x03973148, (&testFieldBit<0, 2u, false, 8u>));
BOTW_EXPORT(0x0397a4f8, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x0397adf4, (&testFieldBit<2456, 2u, false, 1u>));
BOTW_EXPORT(0x03f79c34, (&getFieldU32<14, 2u, true>));

} // namespace ksys
