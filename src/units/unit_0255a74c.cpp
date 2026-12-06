#include "botw/virtual_child_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0255a364(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_026dc51c(void*, unsigned);

extern "C" void fn_02b3e41c(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b3e41c((char*)object + 0x74, 2);
        fn_026dc51c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0255a49c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned char data_100de7e8[];

extern "C" unsigned char data_100de7c8[];

extern "C" unsigned char data_100de7dc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026dbf40(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_0255a650(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_026dbf40(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100de7e8;
            fn_030e9b44(self, (char*)self + 104, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100de7c8;
        }
        fn_030e9be0(self, (char*)self + 108, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100de7e8;
        key.string = (const char*)data_100de7dc;
    }
    fn_030e9d18(self, (char*)self + 112, &key);
}

typedef signed char s8;

extern "C" void fn_026dc1ec(void*);

extern "C" void fn_02b3f3b8(void*, void*);

extern "C" void fn_02b3f858(void*);

extern "C" void fn_0317be7c(void*);

namespace {
struct Type {
    char unknown_0[0x38C];
    void* resource;
};

struct Object {
    Type* type;
    char unknown_4[0x74 - 4];
    char member[9];
    s8 ready;
};
} // namespace

extern "C" void fn_0255a6ec(void* object) {
    void* resource;

    fn_02b3f858((char*)object + 0x74);
    fn_02b3f3b8((char*)object + 0x74, 0);
    ((Object*)object)->ready = 1;
    resource = ((Object*)object)->type->resource;
    if (resource != 0) {
        fn_0317be7c(resource);
    }
    fn_026dc1ec(object);
}

extern "C" unsigned data_104d08d0;

extern "C" float data_104d08d4;

extern "C" float data_104d08d8;

extern "C" unsigned data_104d08dc;

extern "C" const float data_100de7f4;

extern "C" const float data_100de7f8;

extern "C" void fn_0255a74c() {
    data_104d08d0 = 0;
    data_104d08d4 = data_100de7f4;
    data_104d08d8 = data_100de7f8;
    data_104d08dc = 0x8004efu;
}

extern "C" bool fn_0255a78c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0255a798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0255a7a4(void* p) { return false; }

extern "C" bool fn_0255a7ac(void* p) { return false; }

extern "C" bool fn_0255a7b4(void* p) { return true; }

extern "C" bool fn_0255a7bc(void* p) { return false; }

extern "C" bool fn_0255a7c4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0255a7dc(const void* object) {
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

extern "C" void* fn_0255a7e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255a804(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255a80c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b224, data_1048b228, data_100de7b8, Pointer,
                            data_1048b21c, data_1048b220, data_100de7a8, Pointer, data_1048b214,
                            data_1048b218, data_100de798, Token, data_10485ed8, data_10486e88,
                            data_100de788, Token, data_10485ed0, data_10486d38, data_100de778);

extern "C" bool fn_0255a818(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
