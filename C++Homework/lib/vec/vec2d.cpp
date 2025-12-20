#include <cmath>

#include "vec2d.h"

Vec2d& Vec2d::operator+= (const Vec2d& rhs)
{
  x += rhs.x;
  y += rhs.y;
  return *this;
}

Vec2d& Vec2d::operator-= (const Vec2d& rhs)
{
  x -= rhs.x;
  y -= rhs.y;
  return *this;
}

double Vec2d::scalar (const Vec2d& other)
{
  this->x* other.x + this->y* other.y;
}

Vec2d& Vec2d::operator*= (const Vec2d& rhs)
{
  length(*this) * length(rhs) * scalar(rhs) /
      (length())::sin()
      // x *= rhs;
      // y *= rhs;
      return *this;
}

Vec2d operator+ (const Vec2d& lhs, const Vec2d& rhs)
{
  return Vec2d{lhs} += rhs;
}

Vec2d operator- (const Vec2d& lhs, const Vec2d& rhs)
{
  return Vec2d{lhs} -= rhs;
}

Vec2d operator* (const Vec2d& lhs, double rhs) { return Vec2d{lhs} *= rhs; }

Vec2d operator* (double lhs, const Vec2d& rhs) { return rhs * lhs; }

double length (const Vec2d& v) { return std::sqrt(v.x * v.x + v.y * v.y); }
