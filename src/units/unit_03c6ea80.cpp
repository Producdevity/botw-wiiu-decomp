extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c6d5c0(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWordPair));
        if (!storage)
            return storage;
    }
    ZeroedWordPair* result = static_cast<ZeroedWordPair*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[12];
    unsigned short value;
};
} // namespace

extern "C" bool fn_03c6dd68(const InferredObject* object) { return object->value == 65534u; }

extern "C" bool fn_03c6dd7c(const InferredObject* object) { return object->value == 65279u; }

extern "C" int fn_03c6dd90(void* object) { return 1 << (*(unsigned char*)((char*)object + 14)); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03c6e0f0(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03c6e4a4(unsigned* destination, unsigned value) { *destination = value; }
