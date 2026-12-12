#include "datastructures/BigIntAux.h"
#include "datastructures/fr_package.h"

namespace datastructures {
java::Array<int8_t> BigIntAux::trailingZeroTable({-25, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 7, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0});

BigIntAux::BigIntAux() {

}

java::math::BigInteger BigIntAux::determinant(java::math::BigInteger p_x_1, java::math::BigInteger p_y_1, java::math::BigInteger p_x_2, java::math::BigInteger p_y_2) {
    java::math::BigInteger tmp1 = p_x_1.multiply(p_y_2);
    java::math::BigInteger tmp2 = p_x_2.multiply(p_y_1);
    return tmp1.subtract(tmp2);
}

java::Array<java::math::BigInteger> BigIntAux::add_rational_coordinates(java::Array<java::math::BigInteger> p_first, java::Array<java::math::BigInteger> p_second) {
    java::Array<java::math::BigInteger> result = java::Array<java::math::BigInteger>(3);
    if (p_first[2].equals(p_second[2])) {
        (java::fr_assign(result[2], p_first[2]));
        (java::fr_assign(result[0], p_first[0].add(p_second[0])));
        (java::fr_assign(result[1], p_first[1].add(p_second[1])));
    } else {
        (java::fr_assign(result[2], p_first[2].multiply(p_second[2])));
        java::math::BigInteger tmp_1 = p_first[0].multiply(p_second[2]);
        java::math::BigInteger tmp_2 = p_second[0].multiply(p_first[2]);
        (java::fr_assign(result[0], tmp_1.add(tmp_2)));
        (java::fr_assign(tmp_1, p_first[1].multiply(p_second[2])));
        (java::fr_assign(tmp_2, p_second[1].multiply(p_first[2])));
        (java::fr_assign(result[1], tmp_1.add(tmp_2)));
    }
    return result;
}

int32_t BigIntAux::binaryGcd(int32_t a, int32_t b) {
    if (java::fr_eq(b, 0))     return java::fr_num(a);
    if (java::fr_eq(a, 0))     return java::fr_num(b);
    int32_t x;
    int32_t aZeros = java::fr_num(0);
    while (java::fr_eq((java::fr_assign(x, (a & 0xff))), 0)) {
            (a = static_cast<int32_t>(static_cast<uint32_t>(a) >> (8)));
            (aZeros += 8);
        }
    int32_t y = java::fr_num(BigIntAux::trailingZeroTable[x]);
    (aZeros += y);
    (a = static_cast<int32_t>(static_cast<uint32_t>(a) >> (y)));
    int32_t bZeros = java::fr_num(0);
    while (java::fr_eq((java::fr_assign(x, (b & 0xff))), 0)) {
            (b = static_cast<int32_t>(static_cast<uint32_t>(b) >> (8)));
            (bZeros += 8);
        }
    (java::fr_assign(y, BigIntAux::trailingZeroTable[x]));
    (bZeros += y);
    (b = static_cast<int32_t>(static_cast<uint32_t>(b) >> (y)));
    int32_t t = java::fr_num((((java::fr_cmp(aZeros, bZeros) < 0)) ? (aZeros) : (bZeros)));
    while ((!java::fr_eq(a, b))) {
            if ((java::fr_cmp((a + 0x80000000), (b + 0x80000000)) > 0)) {
                (a -= b);
                while (java::fr_eq((java::fr_assign(x, (a & 0xff))), 0))                     (a = static_cast<int32_t>(static_cast<uint32_t>(a) >> (8)));
                (a = static_cast<int32_t>(static_cast<uint32_t>(a) >> (BigIntAux::trailingZeroTable[x])));
            } else {
                (b -= a);
                while (java::fr_eq((java::fr_assign(x, (b & 0xff))), 0))                     (b = static_cast<int32_t>(static_cast<uint32_t>(b) >> (8)));
                (b = static_cast<int32_t>(static_cast<uint32_t>(b) >> (BigIntAux::trailingZeroTable[x])));
            }
        }
    return java::fr_num((a << t));
}
}
