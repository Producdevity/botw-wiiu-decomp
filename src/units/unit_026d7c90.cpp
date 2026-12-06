#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d7a14(void* p) { return false; }

extern "C" bool fn_026d7a1c(void* p) { return false; }

extern "C" void fn_026ee320(void* object, unsigned flags);

extern "C" void fn_026d7ab4(void* object, unsigned flags) {
    teardown::destroy<fn_026ee320, 0, 0>(object, flags);
}

extern "C" void fn_026ee3ec(void*);

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" int data_10114880;

extern "C" void fn_026d7b0c(void** object) {
    fn_026ee3ec(object);
    fn_0383e968(*object, (int)&data_10114880, 2, (int)((char*)object + 0x7C));
}

extern "C" bool fn_026d7cd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d7cdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d7ce8(void* p) { return false; }

extern "C" bool fn_026d7cf0(void* p) { return false; }

extern "C" bool fn_026d7cf8(void* p) { return true; }

extern "C" bool fn_026d7d00(void* p) { return false; }

extern "C" bool fn_026d7d08(void* p) { return false; }

extern "C" bool fn_026d7d10(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d7d28(const void* object) {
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

extern "C" void* fn_026d7d30(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d7d50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d7d58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c718, data_1048c71c, data_10114870, Pointer,
                            data_1048c710, data_1048c714, data_10114860, Pointer, data_10485ed8,
                            data_10486e88, data_10114850, Pointer, data_10485ed0, data_10486d38,
                            data_10114840);

extern "C" bool fn_026d7d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
