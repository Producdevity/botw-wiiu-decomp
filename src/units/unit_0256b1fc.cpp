#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0256a520(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0256a574(void* p) { return true; }

extern "C" unsigned char data_100e1f3c[];

extern "C" unsigned char data_100e1f48[];

extern "C" unsigned char data_100e1f08[];

extern "C" unsigned char data_100e1f10[];

extern "C" unsigned char data_100e1f54[];

extern "C" unsigned char data_100e1f2c[];

extern "C" unsigned char data_100e1f20[];

extern "C" unsigned char data_100e1f60[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

struct DominoRoot {
    unsigned char unknown_0[32];
    void* params[8];
};

extern "C" void fn_0256b0c8(DominoRoot* self) {
    SafeString key;
    SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100e1f3c;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f48;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f08;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f10;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f54;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f2c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[5], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f20;
    }
    if (true) {
        fn_030ea0cc(self, &self->params[6], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e1f60;
    }
    fn_030ea0cc(self, &self->params[7], k);
}

extern "C" bool fn_0256b550(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256b55c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256b568(void* p) { return false; }

extern "C" bool fn_0256b570(void* p) { return false; }

extern "C" bool fn_0256b578(void* p) { return true; }

extern "C" bool fn_0256b580(void* p) { return false; }

extern "C" bool fn_0256b588(void* p) { return false; }

extern "C" bool fn_0256b590(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0256b5a8(const void* object) {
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

extern "C" void* fn_0256b5b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256b5d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0256b5d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba84, data_1048ba80, data_100e1e50, Token,
                            data_10485ed8, data_10486e88, data_100e1e40, Token, data_10485ed0,
                            data_10486d38, data_100e1e30);

extern "C" bool fn_0256b5e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
