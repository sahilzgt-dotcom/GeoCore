#pragma once
#include <ostream>
namespace geocore
{
template <typename T>
    struct Point
    {
        T x{};
        T y{};
        /* data */
        constexpr Point() =default;
        constexpr Point(T x_value, T y_value)
        : x(x_value),y(y_value){}
        [[nodiscard]]
        constexpr Point operator+(const Point& other)const{
            return {x+other.x, y+ other.y};
        }
        [[nodiscard]]
        constexpr Point operator-(const Point& other)const{
            return {x- other.x,y- other.y};
        }
        [[nodiscard]]
        constexpr bool operator==(const Point& other)const{
            return x==other.x && y==other.y;
        }
        [[nodiscard]]
        constexpr bool operator!=(const Point& other)const{
            return !(*this==other);
        }
    };
    enum class Orientation{
        CounterClockwise= 1,
        Clockwise= -1,
        Collinear= 0
    };
    template <typename T>
    [[nodiscard]]
    constexpr T dot(const Point<T>& a, const Point<T>& b){
        return a.x*b.x+a.y*b.y;     
    }
    template <typename T>
    [[nodiscard]]
    constexpr T cross(const Point<T>& a,const Point<T>& b){
        return a.x*b.y-a.y*b.x;
    }
    template <typename T>
    [[nodiscard]]
    constexpr Orientation orientation(const Point<T>&a,const Point<T>&b,const Point<T>&c) {
        const T determinant =cross(b-a,c-a);
        if(determinant>0){
            return Orientation::CounterClockwise;
        }
        else if(determinant<0){
            return Orientation::Clockwise;
        }
        return Orientation::Collinear;
    }
    template <typename T>
    std::ostream& operator<<(std::ostream& out, const Point<T>& point){
        return out<<"("<<point.x<<", "<<point.y <<")";

    }
    
    
} // namespace geocore