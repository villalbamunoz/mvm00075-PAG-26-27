#ifndef MVM00075_PAG_APLICADORLUZFOCAL_H
#define MVM00075_PAG_APLICADORLUZFOCAL_H
#include "AplicadorLuz.h"

namespace PAG {
    class AplicadorLuzFocal: public AplicadorLuz {
    public:
        void aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion);

    };
} // PAG

#endif //MVM00075_PAG_APLICADORLUZFOCAL_H