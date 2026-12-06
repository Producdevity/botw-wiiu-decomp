#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0259df4c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0259dfa0(void*, void*) { return true; }

extern "C" void fn_0259e1bc(void*) {}

extern "C" unsigned char data_100e9408[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0259e1c0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e9408;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_0259e34c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0259e358(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0259e364(void*) { return false; }

extern "C" bool fn_0259e36c(void*) { return false; }

extern "C" bool fn_0259e374(void* p) { return true; }

extern "C" bool fn_0259e37c(void* p) { return false; }

extern "C" bool fn_0259e384(void* p) { return false; }

extern "C" bool fn_0259e38c(void*) { return true; }

extern "C" void fn_0259e394(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0259e3a4(const void* object) {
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

extern "C" void* fn_0259e3ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0259e3cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0259e3d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc78, data_1048bc7c, data_100e93d0, Token,
                            data_10485ed8, data_10486e88, data_100e93c0, Token, data_10485ed0,
                            data_10486d38, data_100e93b0);

extern "C" bool fn_0259e3e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
