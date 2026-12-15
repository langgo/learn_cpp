#ifndef CPP_INTERACTIVE_PACKED_HEADER_HPP
#define CPP_INTERACTIVE_PACKED_HEADER_HPP

#include <cstdint>

#pragma pack(push, 1)
struct WireHeader {
    char kind;
    std::uint32_t id;
};
#ifndef COURSE_OMIT_PACK_POP
#pragma pack(pop)
#endif

#endif
