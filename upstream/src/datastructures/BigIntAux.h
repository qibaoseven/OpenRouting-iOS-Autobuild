#pragma once
#include "jcompat/jcompat.h"
#include "fr_fwd.h"

namespace datastructures {
class BigIntAux : public virtual java::lang::Object {
public:
    static java::math::BigInteger determinant(java::math::BigInteger p_x_1, java::math::BigInteger p_y_1, java::math::BigInteger p_x_2, java::math::BigInteger p_y_2);
    static java::Array<java::math::BigInteger> add_rational_coordinates(java::Array<java::math::BigInteger> p_first, java::Array<java::math::BigInteger> p_second);
    static java::Array<int8_t> trailingZeroTable;
    static int32_t binaryGcd(int32_t a, int32_t b);
    BigIntAux();
    virtual ~BigIntAux() = default;
};
}
