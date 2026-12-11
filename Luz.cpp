#include "Luz.h"


namespace PAG {
    /**
     * Constructor parametrizado de la clase Luz. Instancia el aplicador al tipo indicado
     * @param tipo Tipo de luz que se va a crear
     * @param nuevasPropiedades Propiedades de la luz a crear
     */
    Luz::Luz(TipoLuz tipo, PropiedadesLuz nuevasPropiedades): tipoLuz(tipo), propiedades(nuevasPropiedades) {
        switch (tipoLuz) {
            case Ambiental:
                pAplicador = new AplicadorLuzAmbiental();
                break;
            case Puntual:
                pAplicador = new AplicadorLuzPuntual();
                break;
            case Direccional:
                pAplicador = new AplicadorLuzDireccional();
                break;
            case Focal:
                pAplicador = new AplicadorLuzFocal();
                break;
        }
    }

    /**
     * Aplica esta luz a la escena usando el shader indicado
     * @param programShader Puntero al objeto ProgramShader que contiene la información a usar en el renderizado
     */
    void Luz::aplicarLuz(ProgramShader *programShader, ModoVisualizacion modoVisualizacion) {
        pAplicador->aplicarLuz(propiedades, programShader, modoVisualizacion);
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