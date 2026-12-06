namespace {
struct InferredObject {
    unsigned char unknown_0[312];
    unsigned char value;
};
} // namespace

extern "C" void fn_02e5f278(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02e5f288(void* p, unsigned char mask) { *((unsigned char*)p + 312) &= ~mask; }

extern "C" void fn_02e5f2a8(void* object) {
    unsigned int flags = *(unsigned char*)((char*)object + 313);
    flags &= ~1;
    *(unsigned char*)((char*)object + 313) = flags;
}

extern "C" bool fn_02e5ff08(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" void fn_02e6258c(void* p) { *(int*)((char*)p + 56) = 1; }

extern "C" void fn_02e62f58(void* p) { *(int*)((char*)p + 56) = 0; }

extern "C" bool fn_02e64478(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

typedef unsigned char u8;

typedef int s32;

extern "C" unsigned char fn_02e55060(void);

namespace {
struct FlagsBitGate {
    char unknown_0[0x138];
    u8 flags;
};
} // namespace

extern "C" s32 fn_02e64490(void* object) {
    if (fn_02e55060() != 0 || (static_cast<FlagsBitGate*>(object)->flags >> 2 & 1)) {
        return 1;
    }
    return 0;
}
