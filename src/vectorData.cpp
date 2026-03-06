#include "vectorData.hpp"
#include <cmath>
#include <string>
#include <iostream>

         /****************************************************/
/*************************** PRIVATE UPDATERS ***************************/
         /****************************************************/

/// Math calculations
// Calculate the components of velocity from the stored magnitude and angle
void Vector2D::updateVelocityComponents()
{
    velocity.velX = velocity.velTotal*cos(velocity.velAngle);
    velocity.velY = velocity.velTotal*sin(velocity.velAngle);
}
// Calculate the components of acceleration from the stored magnitude and angle
void Vector2D::updateAccelerationComponents()
{
    acceleration.accX = acceleration.accTotal*cos(acceleration.accAngle);
    acceleration.accY = acceleration.accTotal*sin(acceleration.accAngle);
}
// Calculate the angle of Velocity from the components
void Vector2D::updateVelocityAngle()
{
    velocity.velAngle = atan2(velocity.velY, velocity.velX); //AI suggested angle, instead of acos
}
// Calculate the angle of Acceleration from the components
void Vector2D::updateAccelerationAngle()
{
    acceleration.accAngle = atan2(acceleration.accY, acceleration.accX); //AI suggested angle, instead of acos
}


          /****************************************************/
/*************************** PUBLIC UPDATERS ***************************/
          /****************************************************/

// Calculate the new position of object from STORED acceleration and velocity
// Assumption: Units of time will be uniform, thus assumed to be 1 unit/1 Frame of time
void Vector2D::updatePos()
{
    //Update pos
    coordinate.x = coordinate.x + velocity.velX + (0.5)*acceleration.accX;
    coordinate.y = coordinate.y + velocity.velY + (0.5)*acceleration.accY;
    //Update vel
    setVelocity(velocity.velTotal + acceleration.accTotal, acceleration.accAngle);
}

     /****************************************************/
/*************************** GETTERS ***************************/
     /****************************************************/

// Return x coordinate
double Vector2D::getCoordinateX() const
{ return coordinate.x; }

// Return y coordinate
double Vector2D::getCoordinateY() const
{ return coordinate.y; }

// Return x coordinate with velocity and acceleration updates, WITHOUT UPDATING THEM
// Assumption: Units of time will be uniform, thus assumed to be 1 unit/1 Frame of time
double Vector2D::getFutureCoordinateX() const
{ return coordinate.x + velocity.velX + (1.0/2.0)*acceleration.accX; }

// Return y coordinate with velocity and acceleration updates, WITHOUT UPDATING THEM
// Assumption: Units of time will be uniform, thus assumed to be 1 unit/1 Frame of time
double Vector2D::getFutureCoordinateY() const
{ return coordinate.y + velocity.velY + (1.0/2.0)*acceleration.accY; }

// Returns vertical velocity
double Vector2D::getVerticalVelocity() const
{ return velocity.velY; }

// Returns horizontal velocity
double Vector2D::getHorizontalVelocity() const
{ return velocity.velX; }

// Returns total (magnitude) velocity
double Vector2D::getTotalVelocity() const
{ return velocity.velTotal; }

// Returns angle of velocity
double Vector2D::getAngleVelocity() const
{ return velocity.velAngle; }

// Returns angle of acceleration
double Vector2D::getAngleAcceleration() const
{ return acceleration.accAngle; }

// Returns total (magnitude) acceleration
double Vector2D::getTotalAcceleration() const
{ return acceleration.accTotal; }


    /****************************************************/
/*************************** SETTERS ***************************/
    /****************************************************/

// Reset velocity to 0
void Vector2D::resetVelocity()
{
    velocity.velX = 0;
    velocity.velY = 0;
    velocity.velTotal = 0;
    velocity.velAngle = 0;
}
// Reset acceleration to 0
void Vector2D::resetAcceleration()
{
    acceleration.accX = 0;
    acceleration.accY = 0;
    acceleration.accTotal = 0;
    acceleration.accAngle = 0;
}
// Manually set a new velocity with angle
void Vector2D::setVelocity(const double & val, const double & angle)
{
    //Store new values
    velocity.velTotal = val;
    velocity.velAngle = angle;
    //Update all other values of velocity
    updateVelocityComponents();
}
// Manually set a new acceleration with angle
void Vector2D::setAcceleration(const double & val, const double & angle)
{
    //Store new values
    acceleration.accTotal = val;
    acceleration.accAngle = angle;
    //Update all other values of acceleration
    updateAccelerationComponents();
}
// Manually set position of object
void Vector2D::setPosition(const double & coordinateX, const double & coordinateY)
{
    coordinate.x = coordinateX;
    coordinate.y = coordinateY;
}
