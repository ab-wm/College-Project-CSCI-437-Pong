#ifndef PONGRECT_HPP
#define PONGRECT_HPP
//Note: Class is designed for the transfer of data.
class PongRect{
    public:
        double x = 0;
        double y = 0;
        double w = 0;
        double h = 0;

        static PongRect rectCreator(const double &x, const double &y, const double &w, const double &h) {
            PongRect rect;
            rect.x = x;
            rect.y = y;
            rect.w = w;
            rect.h = h;
            return rect;
        }
};
#endif