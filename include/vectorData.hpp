#ifndef VECTOR2D_H
#define VECTOR2D_H
// Class that stores various information on vectors. Can be directly managed, however, functions are provided for
    // automated modification of the data
class Vector2D{
    private:
        //Coordinates of its present position
        struct coordinate{
                double x = 0;
                double y = 0;
            }coordinate;

        //Components of velocity
        struct velocity{
            double velX = 0;
            double velY = 0;
            double velTotal = 0;
            double velAngle = 0; //Radians
        }velocity;

        //Components of acceleration
        struct acceleration{
            double accX = 0;
            double accY = 0;
            double accTotal = 0;
            double accAngle = 0; //Radians
        }acceleration;

        //Private updaters
        void updateVelocityComponents(); //Calculate the relevant x and y coordinates of velocity
        void updateAccelerationComponents(); //Calculate the relevant x and y coordinates of acceleration
        void updateVelocityAngle(); //Updates current angle of velocity
        void updateAccelerationAngle(); //Updates current angle of acceleration

    public:
        //No constructor is needed as all values are defaulted to zero

        //Update coordinates of objects location
        void updatePos();

        //Getters
        double getCoordinateX() const;
        double getCoordinateY() const;
        double getFutureCoordinateX() const; //For collision detection
        double getFutureCoordinateY() const;
        double getVerticalVelocity() const;
        double getHorizontalVelocity() const;
        double getTotalVelocity() const;
        double getAngleVelocity() const;
        double getAngleAcceleration() const;
        double getTotalAcceleration() const;

        //Setters
        void resetVelocity(); //Resets velocity to zero
        void resetAcceleration(); //Resets Acceleration to zero
        void setVelocity(const double & val, const double & angle); //Sets a value for velocity
        void setAcceleration(const double & val, const double & angle); //Sets a value for acceleration.
        void setPosition(const double & coordinateX, const double & coordinateY); //Sets a value for position
};
#endif