#include "AplicadorLuzFocal.h"

namespace PAG {
    void AplicadorLuzFocal::aplicarLuz(PropiedadesLuz propiedadesLuz, ProgramShader* programShader, ModoVisualizacion modoVisualizacion) {

        // --- SUBRUTINA ---
        if (modoVisualizacion == RellenoConTextura) {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                GL_FRAGMENT_SHADER, "usarLuzFocalConTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        } else {
            GLuint indiceImplementacionSubrutina = glGetSubroutineIndex ( programShader->getIdOpenGL(),
                GL_FRAGMENT_SHADER, "usarLuzFocalSinTextura");
            glUniformSubroutinesuiv ( GL_FRAGMENT_SHADER, 1, &indiceImplementacionSubrutina );
        }

        // --- UNIFORMS ---
        GLint posicionUniformPosLuz = glGetUniformLocation ( programShader->getIdOpenGL(), "posLuz" );
        if ( posicionUniformPosLuz != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform3fv ( posicionUniformPosLuz, 1, &(propiedadesLuz.pos)[0] );
        }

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

        GLint posicionUniformGamma = glGetUniformLocation ( programShader->getIdOpenGL(), "gamma" );
        if ( posicionUniformGamma != -1 )
        {  // El uniform existe y se ha podido localizar correctamente
            glUniform1fv ( posicionUniformGamma, 1, &(propiedadesLuz.gamma) );
        }
    }
} // PAG