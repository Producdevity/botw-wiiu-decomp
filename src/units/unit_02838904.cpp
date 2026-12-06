#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02838104(void* p) { return false; }

extern "C" void* fn_0283417c(void* storage, const void* source);

extern "C" void fn_02b4d8c8(void*);

extern "C" void fn_02b4eb0c(void*);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10142134;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x40];
    Triple list;
    char unknown_5c[0x3FC];
    unsigned char flag;
};
} // namespace

extern "C" void* fn_0283810c(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x45C)) != 0) {
        fn_0283417c(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_10142134;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        fn_02b4eb0c((char*)self + 0x5C);
        fn_02b4d8c8((char*)self + 0x2F8);
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_02834298(void* object, unsigned flags);

extern "C" void fn_02b4db88(void*, int);

extern "C" void fn_02b4ec78(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_028381ac(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b4db88((char*)object + 760, 2);
        fn_02b4ec78((char*)object + 92, 2U);
        fn_02834298(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02838978(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02838984(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02838990(void* p) { return false; }

extern "C" bool fn_02838998(void* p) { return false; }

extern "C" bool fn_028389a0(void* p) { return true; }

extern "C" bool fn_028389a8(void* p) { return false; }

extern "C" bool fn_028389b0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028389c8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028389d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028389f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028389f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d4e0, data_1048d4e4, data_101420c0, Pointer,
                            data_1048d4c4, data_1048d4c8, data_101420a0, Pointer, data_10486fb0,
                            data_1048d4a0, data_10142090, Token, data_10485ed8, data_10486e88,
                            data_10142080, Token, data_10485ed0, data_10486d38, data_10142070);

extern "C" bool fn_02838a04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
