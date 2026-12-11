#ifndef MVM00075_PAG_LUZ_H
#define MVM00075_PAG_LUZ_H

#include <vector>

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
        TipoLuz tipoLuz = PAG::Puntual; // Indicamos la luz predeterminada
        PropiedadesLuz propiedades = {
            {1,0,0},
            {1,0,0},
            {1,0,0},
            {0,2,0},
            {1,0,0},
            45
        };
        AplicadorLuz* pAplicador;

    public:
        void setTipoLuz(TipoLuz nuevoTipo) {tipoLuz = nuevoTipo;}
        void aplicarLuz(ProgramShader* programShader, ModoVisualizacion modoVisualizacion);
        Luz(TipoLuz tipo, PropiedadesLuz nuevasPropiedades);
        std::string getTipoLuzString();
        TipoLuz getTipoLuzEnum();
        PropiedadesLuz getPropiedades() {return propiedades;};
        void setPropiedades(PropiedadesLuz nuevaPropiedades) {propiedades = nuevaPropiedades;}

    };
} // PAG

#endif //MVM00075_PAG_LUZ_H