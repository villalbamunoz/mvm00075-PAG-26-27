#include "AplicadorLuzDireccional.h"

#include <iostream>

namespace PAG {
    void AplicadorLuzDireccional::aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion) {

        // --- SUBRUTINA ---

        if (modoVisualizacion == RellenoConTextura) {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                    GL_FRAGMENT_SHADER, "usarLuzDireccionalConTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        } else {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                               GL_FRAGMENT_SHADER, "usarLuzDireccionalSinTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        }

        // --- UNIFORMS ---
        GLint posicionUniformDirLuz = glGetUniformLocation ( programShader->getIdOpenGL(), "dirLuz" );
        if ( posicionUniformDirLuz != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformDirLuz, 1, &(propiedadesLuz.dir)[0] );
        }

        GLint posicionUniformId = glGetUniformLocation ( programShader->getIdOpenGL(), "Id" );
        if ( posicionUniformId != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformId, 1, &(propiedadesLuz.id)[0] );
        }

        GLint posicionUniformIs = glGetUniformLocation ( programShader->getIdOpenGL(), "Is" );
        if ( posicionUniformIs != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformIs, 1, &(propiedadesLuz.is)[0] );
        }



    }
} // PAG