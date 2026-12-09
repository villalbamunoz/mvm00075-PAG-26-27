#include "Luz.h"

#include <iostream>

namespace PAG {
    /**
     * TODO Documentar
     * @param programShader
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
    std::string Luz::getTipoLuz() {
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
} // PAG