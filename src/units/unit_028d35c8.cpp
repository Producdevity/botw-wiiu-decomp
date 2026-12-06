#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028d2d1c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_028d2d70(void* object) {
    *(int*)((char*)object + 40) = 0;
    return 1;
}

extern "C" void fn_028d3550(void*) {}

extern "C" unsigned char data_1015983c[];

extern "C" unsigned char data_10159850[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_028d3554(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015983c;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10159850;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_028d38fc(void*) { return false; }

extern "C" bool fn_028d3904(void*) { return false; }

extern "C" bool fn_028d390c(void* p) { return true; }

extern "C" bool fn_028d3914(void* p) { return false; }

extern "C" bool fn_028d391c(void* p) { return false; }

extern "C" bool fn_028d3924(void*) { return true; }

extern "C" void fn_028d392c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028d393c(const void* object) {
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

extern "C" void* fn_028d3944(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028d3964(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028d396c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048db68, data_1048db6c, data_1015973c, Token,
                            data_10485ed8, data_10486e88, data_1015972c, Token, data_10485ed0,
                            data_10486d38, data_1015971c);

extern "C" bool fn_028d3978(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
