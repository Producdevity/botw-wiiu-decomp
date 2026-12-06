#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028a572c_50 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_028a572c {
    unsigned char unknown_0[36];
    RangedHandle handle_24;
    unsigned char unknown_40[16];
    Opaque_028a572c_50 member_50;
};

extern "C" void fn_028a572c(Opaque_028a572c* self, unsigned flags) {
    if (self) {
        if (&self->member_50) {
            self->member_50.release();
        }
        self->handle_24.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

struct Opaque_028a586c_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_028a586c {
    unsigned char unknown_00[80];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_6d[3];
    Opaque_028a586c_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_028a586c(Opaque_028a586c* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

extern "C" unsigned char data_10153dec[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_028a5d14(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153dec;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_028a5f94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a5fa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a5fac(void* p) { return false; }

extern "C" bool fn_028a5fb4(void* p) { return false; }

extern "C" bool fn_028a5fbc(void* p) { return true; }

extern "C" bool fn_028a5fc4(void* p) { return false; }

extern "C" bool fn_028a5fcc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028a5fe4(const void* object) {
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

extern "C" void* fn_028a5fec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a600c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a6014(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da80, data_1048da84, data_10153d54, Token,
                            data_10485ed8, data_10486e88, data_10153d44, Token, data_10485ed0,
                            data_10486d38, data_10153d34);

extern "C" bool fn_028a6024(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
