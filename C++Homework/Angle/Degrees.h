#include <cmath>
#include <iostream>

class Degrees
{
  float deg;
  float min;
  float sec;

public:
  Degrees (float d = 0.0)
  {
    deg = d;
    min = 0.0;
    sec = 0.0;
  };

  Degrees (int d, int m, int s)
  {  // 1'60'3600
    m += s / 60;
    s %= 60;

    if (s < 0)
    {
      m -= 1;
      s += 60;
    }

    d += m / 60;
    m %= 60;

    if (m < 0)
    {
      d -= 1;
      m += 60;
    }

    deg = d;
    min = m;
    sec = s;
  }

  float value () const { return deg; };

  float get_min () const { return min; };

  float get_sec () const { return sec; };

  Degrees& operator+= (const Degrees& other)
  {
    deg += other.value();
    return *this;
  }

  Degrees& operator-= (const Degrees& other)
  {
    deg -= other.value();
    return *this;
  }

  Degrees& operator*= (const Degrees& other)
  {
    deg *= other.value();
    return *this;
  }

  Degrees& operator/= (const Degrees& other)
  {
    float deg_other = other.value();
    if (deg_other == 0.0)
    {
      throw std::runtime_error("Invalid argument");
    }
    deg /= deg_other;
    return *this;
  }
};