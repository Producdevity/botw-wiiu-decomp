#include "botw/runtime_type_chain.h"

namespace {
struct Handle {
    void* object;
};
struct VirtualDispatcher {
    char unknown_0[0xE8];
    void* const* vtable;
};
struct Target {
    char unknown_0[0x88];
    unsigned char kind;
};
} // namespace

extern "C" int fn_02035bf8(void** holder) {
    void* object = *holder;
    Target* target = static_cast<Target*>((reinterpret_cast<void* (*)(void*)>(
        static_cast<VirtualDispatcher*>(object)->vtable[195]))(object));

    if (target != 0 && target->kind == 2) {
        return 1;
    }
    return 0;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned short value;
};
} // namespace

extern "C" void fn_02035cac(InferredObject* object) { object->value |= 0x4u; }

extern "C" void fn_02035cbc(void* object) {
    unsigned int flags = *(unsigned short*)((char*)object + 4);
    flags &= ~4;
    *(unsigned short*)((char*)object + 4) = flags;
}

extern "C" void fn_02035ddc(InferredObject* object) { object->value |= 0x10u; }

extern "C" void fn_02035dec(void* object) {
    unsigned int flags = *(unsigned short*)((char*)object + 4);
    flags &= ~0x10;
    *(unsigned short*)((char*)object + 4) = flags;
}

extern "C" bool fn_020366cc(void*) { return true; }

extern "C" bool fn_02036708(void*) { return false; }

extern "C" const float data_10006b9c;

extern "C" float fn_02036714(void* p) { return data_10006b9c; }

extern "C" bool fn_02036720(void*) { return false; }

extern "C" bool fn_02036728(void*) { return false; }

extern "C" bool fn_02036738(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486b3c, data_10486b40, data_10006b8c, Pointer,
                            data_10485ce0, data_10485ce4, data_10006b7c, Pointer, data_10485cd8,
                            data_10485cdc, data_10006b6c, Pointer, data_10485cd0, data_10485cd4,
                            data_10006b5c);

extern "C" bool fn_020368e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
