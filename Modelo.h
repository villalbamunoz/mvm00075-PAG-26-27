#ifndef MVM00075_PAG_MODELO_H
#define MVM00075_PAG_MODELO_H
#include <string>
#include <vector>

#include "ProgramShader.h"
#include <glm/glm.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h> // Esta es necesaria aunque Clion indique lo contrario
#include "enumerados.h"
#include "Material.h"
#include "Luz.h"
#include "lodepng.h"

namespace PAG {

    class Modelo {
    private:
        std::string rutaOBJ;
        ProgramShader* programShader = nullptr;
        std::string nombreShaders;
        glm::mat4 matrizTransformacionModelado = glm::mat4(1); // Este constructor crea la identity matrix
        glm::vec3 puntoPosModelo = {0.0f,0.0f,0.0f}; // Posicion del modelo
        Material material;

        // EEDD para guardar los datos del modelo en sí
        std::vector<glm::vec3> vertices;
        std::vector<GLuint> indices;
        std::vector<glm::vec3> normales;
        std::vector<glm::vec2> coordenadasDeTextura;



        // Identificadores de objetos de OpenGL
        GLuint idVAO = 0; // Identificador del vertex array object
        GLuint idVBOcoordenadasGeometricas = 0; // Identificador del vertex buffer object de coordenadas geométricas (posiciones de vértices, no coordenadas de textura)
        GLuint idVBOnormales = 0; // Identificador del vertex buffer object de normales
        GLuint idVBOcoordenadasTextura = 0; // Identificador del vertex buffer object de coordenadas de textura
        GLuint idIBO = 0; // Identificador del index buffer object
        GLuint idTextura = 0; // Identificador de la ED de textura de este modelo


    public:
        // Constructores y destructores
        Modelo(std::string nuevaRuta, std::string nuevoNombre="") : rutaOBJ(nuevaRuta), nombreShaders(nuevoNombre) {}
        ~Modelo();

        void liberarRecursos();

        // Méto_dos para añadir transformaciones de modelado
        void escalar(bool agrandar, glm::float32 proporcion);
        void rotarSobreEjeX(bool sentido, glm::float32 grados);
        void rotarSobreEjeY(bool sentido, glm::float32 grados);
        void rotarSobreEjeZ(bool sentido, glm::float32 grados);
        void trasladarEnEjeX(bool sentido, glm::float32 distancia);
        void trasladarEnEjeY(bool sentido, glm::float32 distancia);
        void trasladarEnEjeZ(bool sentido, glm::float32 distancia);

        // Modelado básico
        void creaShaderProgram();
        void cargarModelo();
        void refrescarModelo(glm::mat4  matrizCompuestaVyP, Luz luz, ModoVisualizacion modoVisualizacion);

        // Función auxiliar para carga de modelos .obj
        void procesarNodo(aiNode *nodo, const aiScene *escena);

        // Getters y setters
        std::string getRuta() {return rutaOBJ;};
        Material* getReferenciaMaterial() {return &material;};

        // Gestión de textura
        void cargarTextura(std::string rutaImagenTextura);

    };
} // PAG

#endif //MVM00075_PAG_MODELO_H