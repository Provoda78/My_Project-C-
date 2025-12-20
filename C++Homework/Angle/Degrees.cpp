#include "Radians.h"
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

Radians radians (Degrees degree)
{
  return Radians(degree.value() * M_PI / 180);
}

double deg_sin (Degrees degree) { return rad_sin(radians(degree)); }

double deg_cos (Degrees degree) { return rad_cos(radians(degree)); }

double deg_tan (Degrees degree) { return rad_tan(radians(degree)); }

double deg_ctan (Degrees degree)
{
  float s = deg_sin(degree);
  if (s == 0.0)
  {
    throw std::runtime_error("Invalid Angle");
  };
  return deg_cos(degree) / s;
};

Degrees operator+ (Degrees& d_lth, Degrees& d_rth)
{
  return d_lth += d_rth;
}

Degrees operator- (Degrees& d_lth, Degrees& d_rth)
{
  return d_lth -= d_rth;
}

Degrees operator* (Degrees& d_lth, Degrees& d_rth)
{
  return d_lth *= d_rth;
}

Degrees operator/ (Degrees& d_lth, Degrees& d_rth)
{
  return d_lth /= d_rth;
}

int main ()
{
  Degrees deg1(30.0);
  Degrees deg2(90.0);
  std::cout << deg_sin(deg1) << std::endl;
  std::cout << radians(deg2).value();
  return 0;
}
