#ifndef BOTW_SENTINEL_RECORD_H
#define BOTW_SENTINEL_RECORD_H

// Static initializer of four adjacent globals: a zero count, two float bounds
// copied from constants and the init constant 0x8004ef, which
// ksys::util::InitConstants also stores. The globals are separate symbols
// because the original addresses each one on its own.
namespace sentinel_record {

template <unsigned* Count, float* FirstBound, float* SecondBound, unsigned* InitConstant,
          const float* FirstValue, const float* SecondValue>
inline void initialize() {
    *Count = 0;
    *FirstBound = *FirstValue;
    *SecondBound = *SecondValue;
    *InitConstant = 0x8004efu;
}

} // namespace sentinel_record

#endif
