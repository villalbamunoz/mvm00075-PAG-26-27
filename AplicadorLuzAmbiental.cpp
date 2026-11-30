#include "AplicadorLuzAmbiental.h"

#include <iostream> // TODO Borrar

namespace PAG {
    void AplicadorLuzAmbiental::aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader) {

        // --- SUBRUTINA ---
        // Seleccionamos la subrutina de luz ambiental en el fragment shader
        GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                GL_FRAGMENT_SHADER, "usarLuzAmbiental");
        glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );

        // --- UNIFORMS ---
        GLint posicionUniformIa = glGetUniformLocation ( programShader->getIdOpenGL(), "Ia" );

        if ( posicionUniformIa != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformIa, 1, &(propiedadesLuz.ia)[0] );
        }

    }
} // PAG