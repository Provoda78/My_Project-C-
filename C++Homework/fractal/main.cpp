#include <Graph_lib/GUI.h>
#include <Graph_lib/Graph.h>
#include <Graph_lib/Simple_window.h>
#include <exception>
#include <iostream>
#include <list>
#include <poly/poly.h>
#include <vec/vec2d.h>
#include <vector>
using namespace Graph_lib;

class Serpinski_window : public Simple_window
{
private:
  int depth;
  std::vector<Shape*> shapes;

public:
  //  Serpinski_window () = default;
  Serpinski_window (Point xy, int W, int H,
                    const char* title = "Треугольник")
      : Simple_window(xy, W, H, title), depth(5)
  {
    if (depth > 10)
    {
      throw std::runtime_error("Invalid depth");
    }
    draw_triangle();
    color(Color::white);
  }

  Point middle (Point& A, Point& B)
  {
    return Point((A.x + B.x) / 2, (A.y + B.y) / 2);
  }

  int get () { return depth; }

  void draw_Serpinski (Point& A, Point& B, Point& C, int depth)
  {
    if (depth == 0)
    {
      Polygon* tri = new Polygon;
      tri->add(A);
      tri->add(B);
      tri->add(C);
      tri->set_fill_color(Color::blue);
      attach(*tri);
      shapes.push_back(tri);
    }
    else
    {
      Point M1 = middle(A, B);
      Point M2 = middle(B, C);
      Point M3 = middle(C, A);

      draw_Serpinski(A, M1, M3, depth - 1);
      draw_Serpinski(B, M1, M2, depth - 1);
      draw_Serpinski(C, M2, M3, depth - 1);
    }
  }

  ~Serpinski_window ()
  {
    for (auto shape : shapes)
      delete shape;
  }

  void clear_shapes ()
  {
    for (auto shape : shapes)
    {
      detach(*shape);
      delete shape;
    }
    shapes.clear();
  }

  void draw_triangle ()
  {
    int w = x_max();
    int h = y_max();
    int margin = 50;

    Point A(w / 2, margin);
    Point B(margin, h - margin);
    Point C(w - margin, h - margin);

    draw_Serpinski(A, B, C, depth);
  }

  void next ()
  {
    if (depth < 10)
    {
      depth++;
      clear_shapes();
      draw_triangle();
    }
  }
};

int main ()
try
{
  Serpinski_window win(Point{100, 100}, 800, 600, "Triangle");
  for (int i; i < win.get(); i++)
  {
    win.wait_for_button();
    win.next();
  }
  return 0;
}
catch (std::exception& e)
{
  std::cerr << e.what() << std::endl;
  return 1;
}
catch (...)
{
  std::cerr << "Oops, something went wrong..." << std::endl;
  return 2;
}