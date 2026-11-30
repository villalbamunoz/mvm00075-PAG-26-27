#ifndef MVM00075_PAG_APLICADORLUZDIRECCIONAL_H
#define MVM00075_PAG_APLICADORLUZDIRECCIONAL_H
#include "AplicadorLuz.h"

namespace PAG {
    class AplicadorLuzDireccional: public AplicadorLuz {
    public:
        void aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader) override;

    };
} // PAG

#endif //MVM00075_PAG_APLICADORLUZDIRECCIONAL_H