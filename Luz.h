#ifndef MVM00075_PAG_LUZ_H
#define MVM00075_PAG_LUZ_H

#include "AplicadorLuz.h"
#include "AplicadorLuzAmbiental.h"
#include "AplicadorLuzDireccional.h"
#include "AplicadorLuzFocal.h"
#include "AplicadorLuzPuntual.h"
#include "enumerados.h"
#include "ProgramShader.h"
#include "PropiedadesLuz.h"

namespace PAG {
    class Luz {
    private:
        TipoLuz tipoLuz = PAG::Ambiental; // Indicamos la luz predeterminada
        PropiedadesLuz propiedades = {
            {255,0,0},
            {255,0,0},
            {255,0,0},
            {0,2,0},
            {255,0,0},
            45
        };
        AplicadorLuzAmbiental aplicadorAmbiental;
        AplicadorLuzPuntual aplicadorPuntual;
        AplicadorLuzDireccional aplicadorDireccional;
        AplicadorLuzFocal aplicadorFocal;

    public:
        void setTipoLuz(TipoLuz nuevoTipo) {tipoLuz = nuevoTipo;}
        void aplicarLuz(ProgramShader* programShader);
        Luz(PropiedadesLuz nuevasPropiedades): propiedades(nuevasPropiedades) {};

    };
} // PAG

#endif //MVM00075_PAG_LUZ_H