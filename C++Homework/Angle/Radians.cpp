#include "Degrees.h"
#include <cmath>
#include <iostream>

class Radians
{
private:
  double rad;

public:
  constexpr Radians (double radian = 0.0) : rad(radian) {}

  constexpr double value () const { return rad; };

  constexpr Radians& operator+= (const Radians& r)
  {
    rad += r.value();
    return *this;
  }

  constexpr Radians& operator-= (const Radians& r)
  {
    rad -= r.value();
    return *this;
  }

  constexpr Radians& operator*= (const Radians& r)
  {
    rad *= r.value();
    return *this;
  }

  Radians& operator/= (const Radians& r)
  {
    try
    {
      rad /= r.value();
      return *this;
    }
    catch (const std::exception& e)
    {
      std::cerr << e.what() << '\n';
    }
  }
};

Degrees degrees (Radians r) { return Degrees(r.value() * 180.0 / M_PI); };

Radians operator+ (Radians r_lth, Radians r_rth)
{
  return Radians(r_lth.value() + r_rth.value());
};

Radians operator- (Radians r_lth, Radians r_rth)
{
  return Radians(r_lth.value() - r_rth.value());
};

Radians operator* (Radians r_lth, Radians r_rth)
{
  return Radians(r_lth.value() * r_rth.value());
};

Radians operator/ (Radians r_lth, Radians r_rth)
{
  return Radians(r_lth.value() / r_rth.value());
};

double rad_sin (Radians r) { return std::sin(r.value()); };

double rad_cos (Radians r) { return std::cos(r.value()); };

double rad_tan (Radians r) { return std::tan(r.value()); };

double rad_ctan (Radians r)
{
  float s = rad_sin(r.value());
  if (s == 0.0)
  {
    throw std::runtime_error("Invalid Angle");
  };
  return rad_cos(r.value()) / s;
};

int main ()
{
  using namespace std;
  Radians r(M_PI / 6.0);
  cout << rad_sin(r);
  return 0;
}