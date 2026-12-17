#ifndef PERSPECTIVE_CAMERA_H
#define PERSPECTIVE_CAMERA_H

#include "camera.h"

class Perspective : public Camera {
    public:

    Perspective();

    Perspective(
        const point3& orig,
        const vec3& viewDirec,
        double imagePWidth,
        double imagePHeight,
        int imageW,
        int imageH,
        double focal,
        double exposure = 0.0
    ){
        origin = orig;
        viewDirection = viewDirec;
        imagePlaneWidth = imagePWidth;
        imagePlaneHeight = imagePHeight;
        imageWidth = imageW;
        imageHeight = imageH;
        focalLength = focal;
        exposureStops = exposure;
    };

    ray generateRay(double i, double j) override;

    point3 getposition();


    void setDepthOfField(double distance, double fStop) {
        focusDistance = distance;
        fNumber = fStop;
    }

    double getExposureMultiplier() const {
        return std::exp2(exposureStops);
    }

    private:
    point3 origin;

    vec3 viewDirection;

    double imagePlaneWidth;
    double imagePlaneHeight;

    int imageWidth;
    int imageHeight;

    double focalLength;
    double exposureStops = 0.0;
    double focusDistance = 1.0;
    double fNumber = 0.0; 
};

#endif
