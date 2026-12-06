#include "botw/runtime_tag_query.h"

extern "C" bool fn_03519484(void* p) { return true; }

extern "C" bool fn_0351948c(void* p) { return false; }

extern "C" bool fn_03519498(void* p) { return false; }

extern "C" bool fn_035194a4(void* p) { return false; }

namespace {
struct State {
    unsigned char unknown_0[24];
    char* value;
};
} // namespace

extern "C" void* data_1047c390;

extern "C" char* fn_035194bc() {
    State* state = static_cast<State*>(data_1047c390);
    if (state && state->value)
        return state->value;
    return 0;
}

extern "C" char* fn_035194bc();

extern "C" unsigned fn_03519520() { return *reinterpret_cast<unsigned*>(fn_035194bc() + 4); }

extern "C" unsigned fn_03519544() { return *reinterpret_cast<unsigned*>(fn_035194bc() + 8); }

extern "C" unsigned fn_03519568() { return *reinterpret_cast<unsigned*>(fn_035194bc() + 12); }

extern "C" unsigned fn_0351958c() { return *reinterpret_cast<unsigned*>(fn_035194bc() + 72); }

struct Opaque_029505d0;

extern "C" void* fn_0351a11c(const Opaque_029505d0* object);

extern "C" void fn_0351c690(void* object);

extern "C" void fn_0351a71c(int handle) {
    void* object = fn_0351a11c((const Opaque_029505d0*)handle);
    if (object != 0) {
        fn_0351c690(object);
    }
}

extern "C" void fn_0351ca18(void* object);

extern "C" void fn_0351a748(int handle) {
    void* object = fn_0351a11c((const Opaque_029505d0*)handle);
    if (object != 0) {
        fn_0351ca18(object);
    }
}

extern "C" void fn_0351a7d4() {}

typedef int s32;

extern "C" void fn_035487d8(void*, void*);

extern "C" void fn_0351abe4(void** object, void* value) {
    if (object != 0) {
        fn_035487d8((char*)object + 4, value);
        ((s32 (*)(void**, s32))((void* const*)*object)[3])(object, 3);
    }
}

extern "C" unsigned fn_0351ac30() { return *reinterpret_cast<unsigned*>(fn_035194bc() + 300); }

extern "C" unsigned data_1048b75c;

extern "C" RuntimeTag data_104912b8;

extern "C" const RuntimeVTable data_102d56d8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d56d8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b8;
    if (data_1048b75c == 0) {
        data_1048b75c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0351acc4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035486b0(void*, unsigned);

extern "C" unsigned char data_102d57a0[];

extern "C" void fn_0351ad00(void* self, int flags) {
    unsigned char* vtable = data_102d57a0;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_035486b0((char*)self + 4, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}
