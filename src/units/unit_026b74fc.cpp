#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026b64d4(void* p) { return true; }

extern "C" bool fn_026b64dc(void* p) { return true; }

extern "C" unsigned fn_026b64e4(void* p) { return *(unsigned*)((char*)p + 92); }

extern "C" void fn_026b3778(void* object, unsigned flags);

extern "C" void fn_026b6590(void* object, unsigned flags) {
    teardown::destroy<fn_026b3778, 0, 0>(object, flags);
}

extern "C" unsigned char data_1010fb38[];

extern "C" unsigned char data_1010fb58[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026b40f0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026b72f0(void* self) {
    SafeString key;
    if (true) {
        fn_026b40f0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010fb38;
        fn_030e9be0(self, (char*)self + 124, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010fb58;
    }
    fn_030e9be0(self, (char*)self + 128, &key);
}

extern "C" bool fn_026b765c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026b7668(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026b7674(void* p) { return false; }

extern "C" bool fn_026b767c(void* p) { return false; }

extern "C" bool fn_026b7684(void* p) { return true; }

extern "C" bool fn_026b768c(void* p) { return false; }

extern "C" bool fn_026b7694(void* p) { return false; }

extern "C" bool fn_026b769c(void* p) { return true; }

extern "C" unsigned fn_026b76b4(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_026b76bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026b76dc(void* p) { return false; }

extern "C" unsigned fn_026b76f0(void* p) { return *(unsigned*)((char*)p + 92); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c5c4, data_1048c5c0, data_1010fa84, Pointer,
                            data_1048b2b4, data_1048b2b8, data_1010fa74, Pointer, data_10485ed8,
                            data_10486e88, data_1010fa64, Pointer, data_10485ed0, data_10486d38,
                            data_1010fa54);

extern "C" bool fn_026b76f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
