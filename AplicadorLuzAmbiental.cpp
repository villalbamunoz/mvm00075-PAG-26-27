#include "AplicadorLuzAmbiental.h"

namespace PAG {
    void AplicadorLuzAmbiental::aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion) {

        // --- SUBRUTINA ---
        // Seleccionamos la subrutina de luz ambiental en el fragment shader
        if (modoVisualizacion == RellenoConTextura) {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                           GL_FRAGMENT_SHADER, "usarLuzAmbientalConTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        } else {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                           GL_FRAGMENT_SHADER, "usarLuzAmbientalSinTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        }

        // --- UNIFORMS ---
        GLint posicionUniformIa = glGetUniformLocation ( programShader->getIdOpenGL(), "Ia" );

        if ( posicionUniformIa != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformIa, 1, &(propiedadesLuz.ia)[0] );
        }

    }
} // PAG