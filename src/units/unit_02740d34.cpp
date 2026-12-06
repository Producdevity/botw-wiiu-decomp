#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02740444(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02740498(void*, void*) { return true; }

extern "C" unsigned char data_10121be4[];

extern "C" unsigned char data_10121bf4[];

extern "C" unsigned char data_10121c00[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_02740adc(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_025964c4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10121be4;
            fn_030e9b44(self, (char*)self + 76, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10121bf4;
        }
        fn_030e9be0(self, (char*)self + 80, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10121be4;
        key.string = (const char*)data_10121c00;
    }
    fn_030ea164(self, (char*)self + 84, &key);
}

extern "C" bool fn_02740d88(void*) { return false; }

extern "C" bool fn_02740d90(void*) { return false; }

extern "C" bool fn_02740d98(void* p) { return true; }

extern "C" bool fn_02740da0(void* p) { return false; }

extern "C" bool fn_02740da8(void* p) { return false; }

extern "C" bool fn_02740db0(void*) { return true; }

extern "C" void fn_02740db8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02740dc8(const void* object) {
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

extern "C" void* fn_02740dd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02740df0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02740df8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02740e04(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02740e40(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_02740e48(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cad0, data_1048cacc, data_10121bb0, Pointer,
                            data_1048b288, data_1048b284, data_10121ba0, Pointer, data_10485ed8,
                            data_10486e88, data_10121b90, Pointer, data_10485ed0, data_10486d38,
                            data_10121b80);

extern "C" bool fn_02740e80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
