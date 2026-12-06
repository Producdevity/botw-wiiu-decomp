#include "botw/runtime_type_chain.h"

namespace {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct ContextStateOwner {
    unsigned char unknown_0[8];
    void* context;
    unsigned char unknown_c[0x34];
    int state;
};
} // namespace

extern "C" void* fn_02c19904(void* context, int index);

extern "C" int fn_024b66cc(void* object, void* result) {
    Vec3* position;
    Vec3* output = static_cast<Vec3*>(result);
    ContextStateOwner* self = static_cast<ContextStateOwner*>(object);

    if (self->state == 1) {
        position = static_cast<Vec3*>(fn_02c19904(self->context, 0));
        if (position != 0) {
            output->x = position->x;
            output->y = position->y;
            output->z = position->z;
            return 1;
        }
    }
    return 0;
}

extern "C" bool fn_024b7394(void* p) { return false; }

extern "C" const float data_100c5d28;

extern "C" float fn_024b739c(void* p) { return data_100c5d28; }

extern "C" bool fn_024b73a8(void* p) { return false; }

extern "C" bool fn_024b73b0(void* p) { return false; }

extern "C" bool fn_024b73bc(void* p) { return true; }

extern "C" unsigned fn_024b73c8(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_024b73d0(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_024b73d8(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_024b73e0(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_024b73e8(void* p) { return false; }

extern "C" bool fn_024b73f0(void* p) { return false; }

extern "C" bool fn_024b73f8(void* p) { return false; }

extern "C" bool fn_024b7400(void* p) { return false; }

extern "C" bool fn_024b7408(void* p) { return false; }

extern "C" bool fn_024b7418(void* p) { return true; }

extern "C" bool fn_024b7420(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104864b4, data_104864b8, data_100c5ce8, Pointer,
                            data_1048643c, data_104864b0, data_100c5cd8, Pointer, data_1048624c,
                            data_104864ac, data_100c5cb8, Pointer, data_1048623c, data_104864a8,
                            data_100c5c98);

extern "C" bool fn_024b7428(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
