#include "AplicadorLuzPuntual.h"

namespace PAG {
    void AplicadorLuzPuntual::aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion) {
        // --- SUBRUTINA ---
        if (modoVisualizacion == RellenoConTextura) {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                GL_FRAGMENT_SHADER, "usarLuzPuntualConTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        } else {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                GL_FRAGMENT_SHADER, "usarLuzPuntualSinTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        }

        // --- UNIFORMS ---
        GLint posicionUniformPosLuz = glGetUniformLocation ( programShader->getIdOpenGL(), "posLuz" );
        if ( posicionUniformPosLuz != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformPosLuz, 1, &(propiedadesLuz.pos)[0] );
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