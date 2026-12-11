#ifndef MVM00075_PAG_APLICADORLUZAMBIENTAL_H
#define MVM00075_PAG_APLICADORLUZAMBIENTAL_H
#include "AplicadorLuz.h"

namespace PAG {
    class AplicadorLuzAmbiental: public AplicadorLuz {
    public:
        void aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion);

    };
} // PAG

#endif //MVM00075_PAG_APLICADORLUZAMBIENTAL_H