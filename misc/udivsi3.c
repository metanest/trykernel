unsigned __attribute__((used))
__udivsi3(unsigned a, unsigned b)
{
  unsigned m = 1U;  // mask
  unsigned x = 0U;

  if (b == 0U) {
    return (unsigned)-1;
  }

  if (a == 0U) {
    return 0U;
  }

  if (b == a) {
    return 1;
  } else if (b > a) {
    return 0;
  }

  while (((int)b > 0) && (a >= (b << 1))) {
    m <<= 1;
    b <<= 1;
  }

  while (m > 0U) {
    if (a >= b) {
      a -= b;
      x += m;
    }
    b >>= 1;
    m >>= 1;
  };

  return x;
}
