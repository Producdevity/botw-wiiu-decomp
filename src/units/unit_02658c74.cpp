#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10101964;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char padding_0[0xC];
    int* vtable;
    char padding_10[0x10];
    Triple list;
    unsigned char flag;
};
} // namespace

extern "C" void* fn_02658768(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x30)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_10101964;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026587f8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0265884c(void* p) { return true; }

extern "C" unsigned data_104d9bf4;

extern "C" float data_104d9bf8;

extern "C" float data_104d9bfc;

extern "C" unsigned data_104d9c00;

extern "C" const float data_1010195c;

extern "C" const float data_10101960;

extern "C" void fn_02658c74() {
    data_104d9bf4 = 0;
    data_104d9bf8 = data_1010195c;
    data_104d9bfc = data_10101960;
    data_104d9c00 = 0x8004efu;
}

extern "C" bool fn_02658cb4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02658cf8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_02658e48(void* p) { return false; }

extern "C" bool fn_02658e50(void* p) { return false; }

extern "C" bool fn_02658e58(void* p) { return true; }

extern "C" bool fn_02658e60(void* p) { return false; }

extern "C" bool fn_02658e68(void* p) { return false; }

extern "C" bool fn_02658e70(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026591a8(const void* object) {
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

extern "C" void* fn_026591b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026591d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026591d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c230, data_1048c234, data_101018f0, Token,
                            data_10485ed8, data_10486e88, data_101018e0, Token, data_10485ed0,
                            data_10486d38, data_101018d0);

extern "C" bool fn_026591e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
