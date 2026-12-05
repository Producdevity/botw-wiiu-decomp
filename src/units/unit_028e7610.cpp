#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_031cf8d0(void* object, int value);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028e7354_4c {
    unsigned char unknown_0[4];
    unsigned char handle_4[4];
    unsigned char unknown_8[8];
    unsigned char base_10[4];

    void release() {
        fn_031cf8d0(base_10, 2);
        fn_0378da14(handle_4);
    }
};

struct Opaque_028e7354 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[16];
    Opaque_028e7354_4c member_4c;
};

extern "C" void fn_028e7354(Opaque_028e7354* self, unsigned flags) {
    if (self) {
        if (&self->member_4c) {
            self->member_4c.release();
        }
        self->handle_20.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028e73f0(void* p) { return true; }

struct Opaque_028e740c_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_028e740c {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_028e740c_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_028e740c(Opaque_028e740c* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

extern "C" bool fn_028e7d28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e7d34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e7d40(void* p) { return false; }

extern "C" bool fn_028e7d48(void* p) { return false; }

extern "C" bool fn_028e7d50(void* p) { return true; }

extern "C" bool fn_028e7d58(void* p) { return false; }

extern "C" bool fn_028e7d60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028e7d78(const void* object) {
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

extern "C" void* fn_028e7d80(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e7da0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e7da8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_028e7db4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_028e7df8(void* p) { *((unsigned char*)p + 40) = 0; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dbc0, data_1048dbc4, data_1015b9a4, Token,
                            data_10485ed8, data_10486e88, data_1015b994, Token, data_10485ed0,
                            data_10486d38, data_1015b984);

extern "C" bool fn_028e7e04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
