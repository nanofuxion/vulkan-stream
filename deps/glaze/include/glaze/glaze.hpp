// Dummy glaze/glaze.hpp
#ifndef GLAZE_GLAZE_HPP
#define GLAZE_GLAZE_HPP

#include <string>

namespace glz {
    struct opts {
        static constexpr bool error_on_unknown_keys = true;
    };
    template <class T, class B>
    void read(T&, const B&) {}
    template <class T, class B>
    void write_json(T&, B&) {}
}
#endif
