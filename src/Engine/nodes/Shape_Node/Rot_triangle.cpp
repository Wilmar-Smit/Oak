#include "Rot_triangle.hpp"
#include "Engine/Engine.hpp"
namespace oak {

Rotating_Triangle::Rotating_Triangle() : XYZ(3), RGB(3) {}
Rotating_Triangle::~Rotating_Triangle() {}

void Rotating_Triangle::pre_run(const Engine_Context& ctx) {}
void Rotating_Triangle::run(const Engine_Context& ctx) {};
} // namespace oak
