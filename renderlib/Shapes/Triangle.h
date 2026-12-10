#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Hittable.h"
#include "../color.h"
#include "../vec3.h"
#include "../AABB.h"

#include <algorithm>
#include <array>
#include <vector>




class Triangle : public Shape {
    public: 
    Triangle(const point3 alpha, const point3 beta, const point3 gamma, color col, std::shared_ptr<Shader> shade) 
    : alpha(alpha), beta(beta), gamma(gamma), Triangle_color(col), shader(shade){}
    
    AABB bounding_box() const override {
    point3 minimum(
        std::min({alpha.x(), beta.x(), gamma.x()}),
        std::min({alpha.y(), beta.y(), gamma.y()}),
        std::min({alpha.z(), beta.z(), gamma.z()})
    );
    point3 maximum(
        std::max({alpha.x(), beta.x(), gamma.x()}),
        std::max({alpha.y(), beta.y(), gamma.y()}),
        std::max({alpha.z(), beta.z(), gamma.z()})
    );
    return AABB(minimum, maximum);
}

    bool hit(double t_min, double t_max, const ray& r, HitRecord& rec) const override{
        double a = alpha.x() - beta.x();
        double b = alpha.y() - beta.y();
        double c = alpha.z() - beta.z();

        double d = alpha.x() - gamma.x();
        double e = alpha.y() - gamma.y();
        double f = alpha.z() - gamma.z();

        double g = r.direction().x();
        double h = r.direction().y();
        double i = r.direction().z();

        double j = alpha.x() - r.origin().x();
        double k = alpha.y() - r.origin().y();
        double l = alpha.z() - r.origin().z();


        double M = a * (e*i - h*f) + b* (g*f - d*i) + c * (d*h - e*g);
        // deviding by 0 is undefined and this case can be thrown out
         if (M == 0) {            
            return false;
         }

        double t = -(f * (a*k - j*b) + e * (j*c - a*l)+ d * (b*l - k*c)) / M;


         if (t < t_min || t> t_max) {
            return false;
         }

         double gamma_val = (i * (a*k - j*b) + h * (j*c - a*l) + g*(b*l - k*c))/ M;

         if (gamma_val < 0 || gamma_val > 1 ) {
            return false;
         }

         double beta_val = (j * (e*i - h*f) + k * (g*f - d*i) + l * (d*h - e*g))/ M;

         if (beta_val < 0 || beta_val > 1 - gamma_val) {
            return false;
         }
         
         //Sending all information to the hit rec
         rec.normal = unit_vector(cross(beta - alpha, gamma - alpha));
         rec.hit_color = Triangle_color;
         rec.p = r.at(t);
         rec.t = t;
         rec.shader = shader;
        //needed for any bariacentric math look up
        rec.u = beta_val + gamma_val;
        rec.v = gamma_val;
         return true;

    }


    //CODE mainly for OpenGL convertion
    std::vector<float> getOpenGLVertices(int subdivisions = 3) const override{
        point3 n = unit_vector(cross(beta - alpha, gamma - alpha));

        std::vector<float> buffer;

        for (const point3& p : {alpha, beta, gamma}){
            buffer.insert(buffer.end(), {
                static_cast<float>(p.x()),
                static_cast<float>(p.y()),
                static_cast<float>(p.z()),

                static_cast<float>(n.x()),
                static_cast<float>(n.y()),
                static_cast<float>(n.z()),
            });
        }
        return buffer;
    }

    private:
    point3 alpha, beta, gamma;
    color Triangle_color;
    std::shared_ptr<Shader> shader;
// a d g alpha
//b e h beta
//c f i. gamma



};

#endif 