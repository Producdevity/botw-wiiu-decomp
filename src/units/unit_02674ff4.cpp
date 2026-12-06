#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10106444[];

extern "C" void* fn_026749c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10106444;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02674a24(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02674a78(void* p) { return true; }

extern "C" void fn_02674a80(void* object) {}

extern "C" void fn_02674a84() {}

extern "C" void fn_02674a88() {}

extern "C" void fn_02674a8c(void* self) {}

extern "C" int fn_02674b2c(void*);

extern "C" void* fn_020411fc(void* context, int index);

extern "C" void* fn_02674e00(void* context, int index) {
    void* component = (void*)fn_02674b2c(context);
    if (component)
        return fn_020411fc(component, index);
    return component;
}

extern "C" void* fn_0204136c(void* context, int index);

extern "C" void* fn_02674e3c(void* context, void* index) {
    void* component = (void*)fn_02674b2c(context);
    if (component)
        return fn_0204136c(component, (int)index);
    return component;
}

extern "C" void* fn_02674b30();

namespace {
struct Source {
    char unknown_0[60];
    float x;
    float y;
    float z;
};

struct Vec3 {
    float x;
    float y;
    float z;
};
} // namespace

extern "C" int fn_02674ee8(int, void* out) {
    Source* source = (Source*)fn_02674b30();

    if (source != 0) {
        Vec3* result = (Vec3*)out;
        result->x = source->x;
        result->y = source->y;
        result->z = source->z;
        return 1;
    }
    return 0;
}

extern "C" bool fn_0267521c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02675228(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02675234(void* p) { return false; }

extern "C" bool fn_0267523c(void* p) { return false; }

extern "C" bool fn_02675244(void* p) { return true; }

extern "C" bool fn_0267524c(void* p) { return false; }

extern "C" bool fn_02675254(void* p) { return false; }

extern "C" bool fn_0267525c(void* p) { return true; }

extern "C" int fn_02675274(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0267527c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0267529c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026752a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c33c, data_1048c340, data_101063d0, Token,
                            data_10485ed8, data_10486e88, data_101063c0, Token, data_10485ed0,
                            data_10486d38, data_101063b0);

extern "C" bool fn_026752b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
