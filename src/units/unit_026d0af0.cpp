#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d0458(void* p) { return true; }

extern "C" unsigned char data_101131a0[];

extern "C" unsigned char data_101131b0[];

extern "C" unsigned char data_10113194[];

extern "C" unsigned char data_10113174[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct IncredibleAction {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_026d0898(IncredibleAction* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101131a0;
    if (true) {
        fn_030e9d18(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101131b0;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10113194;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10113174;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" unsigned data_104de714;

extern "C" float data_104de718;

extern "C" float data_104de71c;

extern "C" unsigned data_104de720;

extern "C" const float data_101131bc;

extern "C" const float data_101131c0;

extern "C" void fn_026d0af0() {
    data_104de714 = 0;
    data_104de718 = data_101131bc;
    data_104de71c = data_101131c0;
    data_104de720 = 0x8004efu;
}

extern "C" bool fn_026d0b30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d0b3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d0b48(void* p) { return false; }

extern "C" bool fn_026d0b50(void* p) { return false; }

extern "C" bool fn_026d0b58(void* p) { return true; }

extern "C" bool fn_026d0b60(void* p) { return false; }

extern "C" bool fn_026d0b68(void* p) { return false; }

extern "C" bool fn_026d0b70(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d0b88(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026d0b90(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d0bb0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d0bb8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6ac, data_1048c6b0, data_10113118, Token,
                            data_10485ed8, data_10486e88, data_101130e0, Token, data_10485ed0,
                            data_10486d38, data_101130d0);

extern "C" bool fn_026d0bc4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
