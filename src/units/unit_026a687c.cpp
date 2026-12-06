#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026a64d4(void* p) { return true; }

extern "C" void fn_026a64dc(void* object);

extern "C" void fn_0294f720(void* owner, int mode, void* data);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x1C];
    char field_20;
    char unknown_21[0x13];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_026a64ec(void* object) {
    Object* self = (Object*)object;
    if (*self->flag != 0) {
        fn_0294f720(self->owner, 2, &self->field_20);
    }
    fn_026a64dc(object);
}

extern "C" unsigned char data_1010d6c4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_026a661c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010d6c4;
    }
    fn_030e9d18(self, (char*)self + 52, &key);
}

extern "C" bool fn_026a68d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a68dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a68e8(void* p) { return false; }

extern "C" bool fn_026a68f0(void* p) { return false; }

extern "C" bool fn_026a68f8(void* p) { return true; }

extern "C" bool fn_026a6900(void* p) { return false; }

extern "C" bool fn_026a6908(void* p) { return false; }

extern "C" bool fn_026a6910(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026a6928(const void* object) {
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

extern "C" void* fn_026a6930(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a6950(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a6958(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c54c, data_1048c550, data_1010d660, Token,
                            data_10485ed8, data_10486e88, data_1010d628, Token, data_10485ed0,
                            data_10486d38, data_1010d618);

extern "C" bool fn_026a6964(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
