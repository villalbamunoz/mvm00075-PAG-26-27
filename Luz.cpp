#include "Luz.h"

#include <iostream>

namespace PAG {
    /**
     * Aplica esta luz a la escena usando el shader indicado
     * @param programShader Puntero al objeto ProgramShader que contiene la información a usar en el renderizado
     */
    void Luz::aplicarLuz(ProgramShader *programShader) {
        switch (tipoLuz) {
            case Ambiental:
                aplicadorAmbiental.aplicarLuz(propiedades, programShader);
                break;
            case Puntual:
                aplicadorPuntual.aplicarLuz(propiedades, programShader);
                break;
            case Direccional:
                aplicadorDireccional.aplicarLuz(propiedades, programShader);
                break;
            case Focal:
                aplicadorFocal.aplicarLuz(propiedades, programShader);
                break;
        }
    }

    /**
     * @return Un string que indica el tipo de luz.
     */
    std::string Luz::getTipoLuzString() {
        switch (tipoLuz) {
            case Ambiental:
                return "Ambiental";
                break;
            case Puntual:
                return "Puntual";
                break;
            case Direccional:
                return "Direccional";
                break;
            case Focal:
                return "Focal";
                break;
        }
    }

    /**
     *
     * @return Un enumerado que indica el tipo de esta luz
     */
    TipoLuz Luz::getTipoLuzEnum() {
        return tipoLuz;
    }
} // PAG