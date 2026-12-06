#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025079bc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025079f8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02507a34(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_02507b20(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" unsigned char data_100d257c[];

extern "C" unsigned char data_100d2594[];

extern "C" unsigned char data_100d25a4[];

extern "C" unsigned char data_100d2588[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025c6c6c(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn02507e5cSelf {
    unsigned char unknown_0[676];
    void* params[4];
};

extern "C" void fn_02507e5c(Fn02507e5cSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_025c6c6c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100d257c;
    if (true) {
        fn_030e9d18(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2594;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d25a4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2588;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" unsigned data_104ce174;

extern "C" float data_104ce178;

extern "C" float data_104ce17c;

extern "C" unsigned data_104ce180;

extern "C" const float data_100d25b4;

extern "C" const float data_100d25b8;

extern "C" void fn_02507f18() {
    data_104ce174 = 0;
    data_104ce178 = data_100d25b4;
    data_104ce17c = data_100d25b8;
    data_104ce180 = 0x8004efu;
}

extern "C" bool fn_02507f58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02507f64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02507f70(void* p) { return false; }

extern "C" bool fn_02507f78(void* p) { return false; }

extern "C" bool fn_02507f80(void* p) { return true; }

extern "C" bool fn_02507f88(void* p) { return false; }

extern "C" bool fn_02507f90(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02507fa8(const void* object) {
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

extern "C" void* fn_02507fb0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02507fd0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02507fd8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02507fe4(void* p) { return true; }

extern "C" int fn_02507fec(void* p) { return 9; }

extern "C" bool fn_02507ff4(void* p) { return false; }

extern "C" bool fn_02508000(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b558, data_1048b55c, data_100d256c, Pointer,
                            data_1048b490, data_1048b494, data_100d255c, Pointer, data_10485ed8,
                            data_10486e88, data_100d254c, Pointer, data_10485ed0, data_10486d38,
                            data_100d253c);

extern "C" bool fn_02508008(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
