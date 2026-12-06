#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_024fa328_28 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];
    unsigned char unknown_28[8];
    unsigned char handle_30[4];

    void release() {
        fn_0378da14(handle_30);
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_024fa328 {
    unsigned char unknown_0[40];
    Opaque_024fa328_28 member_28;
};

extern "C" void fn_024fa328(Opaque_024fa328* self, unsigned flags) {
    if (self) {
        if (&self->member_28) {
            self->member_28.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_024fa3c8(void* p) { return true; }

extern "C" unsigned char data_100cffac[];

extern "C" unsigned char data_100cffbc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_024fa9d8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cffac;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cffbc;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" bool fn_024fae10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024fae1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024fae28(void* p) { return false; }

extern "C" bool fn_024fae30(void* p) { return false; }

extern "C" bool fn_024fae38(void* p) { return true; }

extern "C" bool fn_024fae40(void* p) { return false; }

extern "C" bool fn_024fae48(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024fae60(const void* object) {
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

extern "C" void* fn_024fae68(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024fae88(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024fae90(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b4b8, data_1048b4bc, data_100cff20, Token,
                            data_10485ed8, data_10486e88, data_100cff10, Token, data_10485ed0,
                            data_10486d38, data_100cff00);

extern "C" bool fn_024faea0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
