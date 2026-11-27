#pragma once 
#include "geocore/point.hpp"
#include<cmath>
namespace geocore{
    enum class PointCircleRelation{
        Inside,
        OnBoundary,
        Outside
    };
    template <typename T>
    struct Circle{
        Point<T> center;
        T radius;
         Circle(const Point<T>center_value, 
            const T radius_value):center(center_value),
        radius(radius_value){
             if (radius_value < T{}) {
        throw std::invalid_argument(
            "Circle radius cannot be negative"
        );
    }
        }
    };
    template <typename T>
    [[nodiscard]]
    constexpr PointCircleRelation contains(const Circle<T>&circle,const Point<T>&point){
        const T dx=point.x-circle.center.x;
        const T dy=point.y-circle.center.y;
        const T distance_from_center=dx*dx+dy*dy;
        if(distance_from_center<circle.radius*circle.radius)
        return PointCircleRelation::Inside;
        else if(distance_from_center==circle.radius*circle.radius)
        return PointCircleRelation::OnBoundary;
        return PointCircleRelation::Outside;
    }
        inline constexpr double PI=3.14159265358979323846;
        template<typename T>
        [[nodiscard]]
        constexpr double circle_area(const Circle<T>&circle){
            return PI*circle.radius*circle.radius; 
        }
        template<typename T>
        [[nodiscard]]
        constexpr double circumference(const Circle<T>&circle){
            return 2*PI*circle.radius;
    }
}// namespace geocore