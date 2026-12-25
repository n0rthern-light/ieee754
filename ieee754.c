#include <stdio.h>
#include <math.h>
#include <assert.h>

/*
 * big endian bitwise preview:
 * [s][   exp   ][      mantis     ]
 *
 * the machine stores using little endian order (byte-wise).
 */
#pragma pack(1)
struct ieee754
{
    unsigned mantis : 23;
    unsigned exp    : 8;
    unsigned sign   : 1;
};
#pragma pack()

_Static_assert(sizeof(struct ieee754) == sizeof(float),
               "Invalid struct size, should be of float length");

/* used for convertion purposes */
union ieee754_float
{
    float value;
    struct ieee754 data;
};

float decode(struct ieee754 data)
{
    float result;
    int exponent = (int)data.exp - 127;

    /*
     * M = 1 + sum(i=1;23;bi*2^(-i))
     */
    float significant = 1.f; /* implicit 1 */
    for (unsigned bit_off = 0; bit_off < 23; ++bit_off)
    {
        unsigned bit = data.mantis >> (22 - bit_off) & 1;
        significant += bit * pow(2, -(int)(bit_off + 1));
    }

    result = significant * pow(2, exponent);

    return data.sign ? -result : result;
}

int main(void)
{
    union ieee754_float number = { M_PI };

    printf("original: %f\n", number.value);

    printf("sign: %u, exp: %u, mant: %u\n",
           number.data.sign, number.data.exp, number.data.mantis);

    printf("decoded: %f\n", decode(number.data));

    /*
     * WARNING:
     * this may fail due to the floating point rounding behavior,
     * but eventually works for the PI case.
     */
    assert(number.value == decode(number.data));

    return 0;
}
