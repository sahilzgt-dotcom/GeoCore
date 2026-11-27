#pragma once
#include "geocore/point.hpp"
#include <algorithm>
namespace geocore {
    enum class IntersectionType {
    ProperCrossing,
    Overlap,
    EndpointTouch,
    TwoEndpointTouch,
    None
};
template <typename T>
struct Segment{
Point<T> a;
Point<T> b;
constexpr Segment(
    const Point<T>&start,
    const Point<T>&end
): a(start),b(end){}
};
template <typename T>
[[nodiscard]]
constexpr bool on_segment(const Point<T>&p,const Segment<T>&s){
   if(geocore::orientation(s.a,s.b,p)!=Orientation::Collinear){
   return false;
   }
   return  p.x>=std::min(s.a.x,s.b.x)&&
               p.x<=std::max(s.a.x,s.b.x)&&
               p.y>=std::min(s.a.y,s.b.y)&&
               p.y<=std::max(s.a.y,s.b.y);
}

template <typename T>
[[nodiscard]]
constexpr IntersectionType classify_intersection(
    const Segment<T>& s1,
    const Segment<T>& s2
) {
        // Handle zero-length segments
    const bool s1_is_point = (s1.a == s1.b);
    const bool s2_is_point = (s2.a == s2.b);

    // Both segments are points
    if (s1_is_point && s2_is_point) {
        if (s1.a == s2.a) {
            return IntersectionType::TwoEndpointTouch;
        }

        return IntersectionType::None;
    }

    // First segment is a point
    if (s1_is_point) {
        if (!on_segment(s1.a, s2)) {
            return IntersectionType::None;
        }

        if (s1.a == s2.a || s1.a == s2.b) {
            return IntersectionType::TwoEndpointTouch;
        }

        return IntersectionType::EndpointTouch;
    }

    // Second segment is a point
    if (s2_is_point) {
        if (!on_segment(s2.a, s1)) {
            return IntersectionType::None;
        }

        if (s2.a == s1.a || s2.a == s1.b) {
            return IntersectionType::TwoEndpointTouch;
        }

        return IntersectionType::EndpointTouch;
    }
    // Step 1: Calculate four orientations
    const Orientation o1 = orientation(s1.a, s1.b, s2.a);
    const Orientation o2 = orientation(s1.a, s1.b, s2.b);
    const Orientation o3 = orientation(s2.a, s2.b, s1.a);
    const Orientation o4 = orientation(s2.a, s2.b, s1.b);

    // Step 2: Check proper crossing
    const bool opposite1 =
        (o1 == Orientation::Clockwise &&
         o2 == Orientation::CounterClockwise) ||
        (o1 == Orientation::CounterClockwise &&
         o2 == Orientation::Clockwise);

    const bool opposite2 =
        (o3 == Orientation::Clockwise &&
         o4 == Orientation::CounterClockwise) ||
        (o3 == Orientation::CounterClockwise &&
         o4 == Orientation::Clockwise);

    if (opposite1 && opposite2) {
        return IntersectionType::ProperCrossing;
    }

    // Step 3: Check whether endpoints lie on the other segment
    const bool c_on_s1 = on_segment(s2.a, s1);
    const bool d_on_s1 = on_segment(s2.b, s1);
    const bool a_on_s2 = on_segment(s1.a, s2);
    const bool b_on_s2 = on_segment(s1.b, s2);

    // Step 4: Check collinear overlap
    const bool all_collinear =
        o1 == Orientation::Collinear &&
        o2 == Orientation::Collinear &&
        o3 == Orientation::Collinear &&
        o4 == Orientation::Collinear;

    if (all_collinear) {
        const bool identical =
            (s1.a == s2.a && s1.b == s2.b) ||
            (s1.a == s2.b && s1.b == s2.a);

        const bool positive_overlap =
            (c_on_s1 && s2.a != s1.a && s2.a != s1.b) ||
            (d_on_s1 && s2.b != s1.a && s2.b != s1.b) ||
            (a_on_s2 && s1.a != s2.a && s1.a != s2.b) ||
            (b_on_s2 && s1.b != s2.a && s1.b != s2.b);

        if (identical || positive_overlap) {
            return IntersectionType::Overlap;
        }
    }

    // Step 5: Check whether two endpoints are equal
    if (s1.a == s2.a || s1.a == s2.b ||
        s1.b == s2.a || s1.b == s2.b) {
        return IntersectionType::TwoEndpointTouch;
    }

    // Step 6: Check endpoint touching the interior
    if (c_on_s1 || d_on_s1 || a_on_s2 || b_on_s2) {
        return IntersectionType::EndpointTouch;
    }

    return IntersectionType::None;
}

template <typename T>
[[nodiscard]]
constexpr bool intersects(
    const Segment<T>& s1,
    const Segment<T>& s2
) {
    return classify_intersection(s1, s2)
           != IntersectionType::None;
}
}// namespace geocore