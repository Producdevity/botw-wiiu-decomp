#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0290bafc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0290bb50(void* p) { return true; }

extern "C" void fn_0290c340(int a0) {}

extern "C" unsigned char data_10161910[];

extern "C" unsigned char data_10161918[];

extern "C" unsigned char data_10161924[];

extern "C" unsigned char data_10161908[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct SwarmEscapeDie {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0290c344(SwarmEscapeDie* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10161910;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161918;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161924;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10161908;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_0290c558(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0290c564(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0290c570(void* p) { return false; }

extern "C" bool fn_0290c578(void* p) { return false; }

extern "C" bool fn_0290c580(void* p) { return true; }

extern "C" bool fn_0290c588(void* p) { return false; }

extern "C" bool fn_0290c590(void* p) { return false; }

extern "C" bool fn_0290c598(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0290c5b0(const void* object) {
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

extern "C" void* fn_0290c5b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0290c5d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290c5e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd40, data_1048dd3c, data_10161888, Token,
                            data_10485ed8, data_10486e88, data_10161878, Token, data_10485ed0,
                            data_10486d38, data_10161868);

extern "C" bool fn_0290c5ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
