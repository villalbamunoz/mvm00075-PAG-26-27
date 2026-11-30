#ifndef MVM00075_PAG_APLICADORLUZ_H
#define MVM00075_PAG_APLICADORLUZ_H
#include "ProgramShader.h"
#include "PropiedadesLuz.h"
#include "glad/glad.h"

namespace PAG {
    class AplicadorLuz {
    public:
        virtual ~AplicadorLuz() = default;

        // Función virtual pura
        virtual void aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader) = 0;
    };
} // PAG

#endif //MVM00075_PAG_APLICADORLUZ_H