#ifndef MVM00075_PAG_APLICADORLUZPUNTUAL_H
#define MVM00075_PAG_APLICADORLUZPUNTUAL_H
#include "AplicadorLuz.h"

namespace PAG {
    class AplicadorLuzPuntual: public AplicadorLuz {
    public:
        void aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion);

    };
} // PAG

#endif //MVM00075_PAG_APLICADORLUZPUNTUAL_H