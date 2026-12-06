#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0277e850(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0277e8a4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned char data_1012b5a4[];

extern "C" unsigned char data_1012b594[];

extern "C" unsigned char data_1012b5b0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0277eed4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1012b594;
            key.string = (const char*)data_1012b5a4;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012b5b0;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

namespace {
struct Child {
    char unknown_0[4];
    int id;
};

struct Object {
    char unknown_0[0x2C];
    Child* child;
};
} // namespace

extern "C" void fn_0277f008(void* object) {
    Child* child = ((Object*)object)->child;
    if (child != 0) {
        child->id = -1;
    }
}

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_0277f020(void*);

extern "C" bool fn_0277f2f0(void*);

extern "C" u8 fn_0277f32c(void* object) {
    s32 result = 1;
    if ((fn_0277f2f0(object) == 0) && (fn_0277f020(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_0277fdc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0277fdcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0277fdd8(void* p) { return false; }

extern "C" bool fn_0277fde0(void* p) { return false; }

extern "C" bool fn_0277fde8(void* p) { return true; }

extern "C" bool fn_0277fdf0(void* p) { return false; }

extern "C" bool fn_0277fdf8(void* p) { return false; }

extern "C" bool fn_0277fe00(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0277fe18(const void* object) {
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

extern "C" void* fn_0277fe20(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0277fe40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0277fe48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc40, data_1048bc44, data_1012b538, Token,
                            data_10485ed8, data_10486e88, data_1012b528, Token, data_10485ed0,
                            data_10486d38, data_1012b518);

extern "C" bool fn_0277fe54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
