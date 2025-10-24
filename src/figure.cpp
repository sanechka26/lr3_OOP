#include "../include/figure.h"


std::istream& operator>>(std::istream& in, Figure& fig){
    fig.read(in);
    return in;
}
std::ostream& operator<<(std::ostream& out, const Figure& fig){
    fig.print(out);
    return out;
}