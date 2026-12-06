#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02915598(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029155ec(void*, void*) { return true; }

extern "C" float data_101638f0;

extern "C" void fn_029155f4(void* object) { *(float*)((char*)object + 36) = data_101638f0; }

extern "C" void fn_029157a4(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_10163914[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029157a8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163914;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f0f18;

extern "C" float data_104f0f1c;

extern "C" float data_104f0f20;

extern "C" unsigned data_104f0f24;

extern "C" const float data_10163920;

extern "C" const float data_10163924;

extern "C" void fn_029157e8() {
    data_104f0f18 = 0;
    data_104f0f1c = data_10163920;
    data_104f0f20 = data_10163924;
    data_104f0f24 = 0x8004efu;
}

extern "C" bool fn_02915828(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02915834(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02915840(void*) { return false; }

extern "C" bool fn_02915848(void*) { return false; }

extern "C" bool fn_02915850(void* p) { return true; }

extern "C" bool fn_02915858(void* p) { return false; }

extern "C" bool fn_02915860(void* p) { return false; }

extern "C" bool fn_02915868(void*) { return true; }

extern "C" void fn_02915870(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02915880(const void* object) {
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

extern "C" void* fn_02915888(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029158a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029158b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ddb4, data_1048ddb8, data_101638e0, Token,
                            data_10485ed8, data_10486e88, data_101638d0, Token, data_10485ed0,
                            data_10486d38, data_101638c0);

extern "C" bool fn_029158bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
