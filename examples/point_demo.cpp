#include <iostream>
#include "geocore/point.hpp"
#include "geocore/segment.hpp"
#include "geocore/circle.hpp"
#include <stdexcept>
int main(void){
    const geocore::Point<long long>A(2,3);
    const geocore::Point<long long>B(5,7);
    std::cout<<"GeoCore - Point OPerations\n\n";
    std::cout<<"A = "<<A<<'\n';
    std::cout<<"A = "<<B<<'\n';
    std::cout<<"\nAddition: "<<A+B<<'\n';
    std::cout << "Subtraction: " << B - A << '\n';
    std::cout << "\nDot Product: "
          << geocore::dot(A, B) << '\n';
          std::cout << "Cross Product: "
          << geocore::cross(A, B) << '\n';
    std::cout << "\n--- Orientation Tests ---\n";

    const geocore::Point<long long> P1{1, 1};
    const geocore::Point<long long> P2{5, 1};
    const geocore::Point<long long> P3{3, 4};

    const auto result = geocore::orientation(P1, P2, P3);

    if (result == geocore::Orientation::CounterClockwise) {
        std::cout << "Counterclockwise\n";
    }
    else if (result == geocore::Orientation::Clockwise) {
        std::cout << "Clockwise\n";
    }
    else {
        std::cout << "Collinear\n";
    }
    // Clockwise
const auto clockwise = geocore::orientation(
    geocore::Point<long long>{1, 1},
    geocore::Point<long long>{5, 1},
    geocore::Point<long long>{3, -2}
);
if (clockwise == geocore::Orientation::CounterClockwise) {
        std::cout << "Counterclockwise\n";
    }
    else if (clockwise == geocore::Orientation::Clockwise) {
        std::cout << "Clockwise\n";
    }
    else {
        std::cout << "Collinear\n";
    }
// Collinear
const auto collinear = geocore::orientation(
    geocore::Point<long long>{1, 1},
    geocore::Point<long long>{3, 3},
    geocore::Point<long long>{5, 5}
);
if (collinear == geocore::Orientation::CounterClockwise) {
        std::cout << "Counterclockwise\n";
    }
    else if (collinear == geocore::Orientation::Clockwise) {
        std::cout << "Clockwise\n";
    }
    else {
        std::cout << "Collinear\n";
    }
    std::cout << "\n--- Point on Segment Tests ---\n";

const geocore::Segment<long long> segment{
    {1, 1},
    {5, 5}
};

const geocore::Point<long long> p1{3, 3};
const geocore::Point<long long> p2{8, 8};
const geocore::Point<long long> p3{1, 1};
const geocore::Point<long long> p4{3, 4};

std::cout << std::boolalpha;

std::cout << "P1 on segment: "
          << geocore::on_segment(p1, segment) << '\n';

std::cout << "P2 on segment: "
          << geocore::on_segment(p2, segment) << '\n';

std::cout << "P3 on segment: "
          << geocore::on_segment(p3, segment) << '\n';

std::cout << "P4 on segment: "
          << geocore::on_segment(p4, segment) << '\n';

    std::cout << "\n--- Intersection Classification Tests ---\n";

    // Test 1: Proper crossing
    const geocore::Segment<long long> c1{{0, 0}, {4, 4}};
    const geocore::Segment<long long> c2{{0, 4}, {4, 0}};

    // Test 2: Collinear overlap
    const geocore::Segment<long long> c3{{0, 0}, {6, 0}};
    const geocore::Segment<long long> c4{{3, 0}, {8, 0}};

    // Test 3: One endpoint touches the interior
    const geocore::Segment<long long> c5{{0, 0}, {6, 0}};
    const geocore::Segment<long long> c6{{3, 0}, {3, 4}};

    // Test 4: Two endpoints touch
    const geocore::Segment<long long> c7{{0, 0}, {4, 0}};
    const geocore::Segment<long long> c8{{4, 0}, {4, 4}};

    // Test 5: No intersection
    const geocore::Segment<long long> c9{{0, 0}, {4, 0}};
    const geocore::Segment<long long> c10{{5, 2}, {8, 2}};

    std::cout << "Proper crossing: "
              << (geocore::classify_intersection(c1, c2) ==
                  geocore::IntersectionType::ProperCrossing) << '\n';

    std::cout << "Overlap: "
              << (geocore::classify_intersection(c3, c4) ==
                  geocore::IntersectionType::Overlap) << '\n';

    std::cout << "Endpoint touch: "
              << (geocore::classify_intersection(c5, c6) ==
                  geocore::IntersectionType::EndpointTouch) << '\n';

    std::cout << "Two endpoint touch: "
              << (geocore::classify_intersection(c7, c8) ==
                  geocore::IntersectionType::TwoEndpointTouch) << '\n';

    std::cout << "No intersection: "
              << (geocore::classify_intersection(c9, c10) ==
                  geocore::IntersectionType::None) << '\n';

    std::cout << "\n--- Intersection Edge Case Tests ---\n";

    // Test 1: Reversed endpoints
    const geocore::Segment<long long> e1{{6, 0}, {0, 0}};
    const geocore::Segment<long long> e2{{8, 0}, {3, 0}};

    std::cout << "Reversed endpoints: "
              << (geocore::classify_intersection(e1, e2) ==
                  geocore::IntersectionType::Overlap) << '\n';


    // Test 2: Identical segments
    const geocore::Segment<long long> e3{{0, 0}, {6, 0}};
    const geocore::Segment<long long> e4{{0, 0}, {6, 0}};

    std::cout << "Identical segments: "
              << (geocore::classify_intersection(e3, e4) ==
                  geocore::IntersectionType::Overlap) << '\n';


    // Test 3: Vertical overlapping segments
    const geocore::Segment<long long> e5{{2, 0}, {2, 6}};
    const geocore::Segment<long long> e6{{2, 3}, {2, 8}};

    std::cout << "Vertical overlap: "
              << (geocore::classify_intersection(e5, e6) ==
                  geocore::IntersectionType::Overlap) << '\n';


    // Test 4: Zero-length segment touching another segment
    const geocore::Segment<long long> e7{{3, 3}, {3, 3}};
    const geocore::Segment<long long> e8{{0, 3}, {6, 3}};

    std::cout << "Zero-length segment: "
              << (geocore::classify_intersection(e7, e8) ==
                  geocore::IntersectionType::EndpointTouch) << '\n';
// Vertical segment: point outside its bounds
const geocore::Segment<long long> v1{{2, 0}, {2, 6}};
const geocore::Point<long long> outside{2, 10};

std::cout << "Vertical outside point: "
          << geocore::on_segment(outside, v1) << '\n';
          std::cout << "\n--- Circle Tests ---\n";

const geocore::Circle<long long> circle{{3, 4}, 5};

const geocore::Point<long long> circle_p1{3, 4};
const geocore::Point<long long> circle_p2{6, 8};
const geocore::Point<long long> circle_p3{3, 10};
const auto result_1=geocore::contains(circle,circle_p1);
const auto result_2=geocore::contains(circle,circle_p2);
const auto result_3=geocore::contains(circle,circle_p3);
if((result_1==geocore::PointCircleRelation::OnBoundary))
std::cout <<"OnBoundary "<<std::endl;
else if((result_1==geocore::PointCircleRelation::Inside))
std::cout <<"Inside"<<std::endl;
else
std::cout << "Outside "<<std::endl;

if((result_2==geocore::PointCircleRelation::OnBoundary))
std::cout <<"OnBoundary "<<std::endl;
else if((result_2==geocore::PointCircleRelation::Inside))
std::cout <<"Inside"<<std::endl;
else
std::cout << "Outside "<<std::endl;

if((result_3==geocore::PointCircleRelation::OnBoundary))
std::cout <<"OnBoundary "<<std::endl;
else if((result_3==geocore::PointCircleRelation::Inside))
std::cout <<"Inside"<<std::endl;
else
std::cout << "Outside "<<std::endl;

std::cout << "\n--- Circle Measurements ---\n";

std::cout << "Area: "
          << geocore::circle_area(circle) << '\n';

std::cout << "Circumference: "
          << geocore::circumference(circle) << '\n';
          //negative radius
          std::cout << "\n--- Negative Radius Test ---\n";

try {
    const geocore::Circle<long long> circle_negative_radius{{6, 3}, -10};

    std::cout << "Area of circle: "
              << geocore::circle_area(circle_negative_radius) << '\n';
}
catch (const std::invalid_argument& e) {
    std::cout << "Error: " << e.what() << '\n';
}
const geocore::Circle<long long> valid_circle{{6, 3}, 10};

std::cout << "Valid circle area: "
          << geocore::circle_area(valid_circle) << '\n';
          return 0;
}