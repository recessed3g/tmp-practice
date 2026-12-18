#pragma once

#ifdef GEOMETRY_EXPORTS
#define GEOMETRY_API __declspec(dllexport)
#else
#define GEOMETRY_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

GEOMETRY_API double rectangle_area(double width, double height);
GEOMETRY_API double circle_area(double radius);

#ifdef __cplusplus
}
#endif
