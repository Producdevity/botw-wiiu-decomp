extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c64954(void* storage) {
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

extern "C" void fn_03c64a7c(void* p, unsigned char v) { *((unsigned char*)p + 74) = v; }

extern "C" void fn_03c64a84(int);

extern "C" void fn_03c64b10(int value) { fn_03c64a84(value); }

extern "C" void fn_03c6518c(int);

extern "C" void fn_03c65218(int value) { fn_03c6518c(value); }
