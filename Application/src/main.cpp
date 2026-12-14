#include <iostream>
#include <GeometryKernel/Mathematics/vector.h>

#include "GeometryKernel/Mathematics/point.h"

using namespace geometrykernel::mathematics;

int main() {
    vector<double, 2> a{2.0, 4.0};
    vector<double, 2> b{1.0, 2.0};

    std::cout << a.is_parallel(b) << std::endl; // true

    vector<double, 4> c{2.0, 4.0, 6.0, 8.0};
    vector<double, 4> d{1.0, 2.0, 3.0, 4.0};

    std::cout << c.is_parallel(d) << std::endl; // true

    vector<double, 4> e{1.0, 2.0, 3.0, 5.0};

    std::cout << c.is_parallel(e) << std::endl; // false

    return 0;
}
