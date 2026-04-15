unsigned __attribute__((used))
__umodsi3(unsigned a, unsigned b)
{
  unsigned m = 1U;  // mask

  if ((a == 0U) || (b == 1U)) {
    return 0U;
  }

  if (b > a) {
    return a;
  }

  while (((int)b > 0) && (a >= (b << 1))) {
    m <<= 1;
    b <<= 1;
  }

  while (m > 0U) {
    if (a >= b) {
      a -= b;
    }
    b >>= 1;
    m >>= 1;
  };

  return a;
}
