#ifndef BOTW_ZEROED_PAIR_H
#define BOTW_ZEROED_PAIR_H

extern "C" void* fn_0308e578(unsigned size);

namespace zeroed_pair {

struct Pair {
    unsigned first;
    unsigned second;
};

// GHS constructor convention: a null this allocates; a failed allocation skips the stores.
inline Pair* construct(void* storage) {
    Pair* result = static_cast<Pair*>(storage);
    if (result || (result = static_cast<Pair*>(fn_0308e578(sizeof(Pair))))) {
        result->second = 0;
        result->first = 0;
    }
    return result;
}

} // namespace zeroed_pair

#endif
