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
} // PAG