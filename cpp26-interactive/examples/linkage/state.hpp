#ifndef CPP26_LINKAGE_STATE_HPP
#define CPP26_LINKAGE_STATE_HPP

namespace linkage_example {
extern int external_limit;
inline int inline_limit{12};

const int *external_address_from_other();
const int *inline_address_from_other();
const int *internal_address_from_other();
}

#endif
