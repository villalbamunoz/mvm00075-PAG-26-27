#ifndef MVM00075_PAG_PROPIEDADESLUZ_H
#define MVM00075_PAG_PROPIEDADESLUZ_H
#include <glm/glm.hpp>

namespace PAG {
    class PropiedadesLuz {
    public:
        glm::vec3 ia; // Intensidad de la luz
        glm::vec3 id; // Intensidad difusa
        glm::vec3 is; // Intensidad especular
        glm::vec3 pos; // Posición de la luz
        glm::vec3 dir; // Dirección de la luz (direccionales y focales)
        glm::float32 gamma; // Ángulo de apertura en luz focal
    };
} // PAG

#endif //MVM00075_PAG_PROPIEDADESLUZ_H