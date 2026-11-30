#ifndef MVM00075_PAG_PROPIEDADESLUZ_H
#define MVM00075_PAG_PROPIEDADESLUZ_H
#include <glm/glm.hpp>

namespace PAG {
    class PropiedadesLuz {
    public:
        glm::vec3 ia = {0,0,0}; // Intensidad de la luz
        glm::vec3 id = {0,0,0}; // Intensidad difusa
        glm::vec3 is = {0,0,0}; // Intensidad especular
        glm::vec3 pos = {0,0,0}; // Posición de la luz
        glm::vec3 dir = {0,0,0}; // Dirección de la luz (direccionales y focales)
        glm::float32 gamma = 0; // Ángulo de apertura en luz focal
    };
} // PAG

#endif //MVM00075_PAG_PROPIEDADESLUZ_H