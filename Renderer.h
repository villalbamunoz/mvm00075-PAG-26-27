#ifndef MVM00075_PAG_RENDERER_H
#define MVM00075_PAG_RENDERER_H
#include <list>
#include <string>
#include "glad/glad.h"
#include <glm/glm.hpp>
#include "enumerados.h"
#include "Luz.h"


#include "Modelo.h"
#include "ProgramShader.h"

namespace PAG {

    class Renderer {
    private:
        // Necesidades del singleton
        Renderer();
        static  Renderer* instancia;

        // Color del frame buffer, el del fondo de la pantalla
        float colorBorradoFrameBuffer[3] = {0.5f, 0.5f, 0.5f};

        // Gestión de modelos
        std::vector<Modelo> modelosEnEscena;

        // Gestión de luces
        std::vector<Luz> lucesEnEscena;

        // Parámetros para indicar la cantidad de las transformaciones de modelado
        glm::float32 cantidadEscalarPos = 1.5f;
        glm::float32 cantidadEscalarNeg = 0.75f;
        glm::float32 gradosRotacion = 8.0f;
        glm::float32 distTraslacion = 0.01f;

        // Shaders que se usarán al añadir los modelos predeterminados
        std::string shaderPredeterminados = "pag09";

        // Modo de visualización de la aplicación. GL_FILL = true, GL_LINE = false
        bool modoVisualizacion = true;

    public:
        // Necesidades del singleton
        static Renderer& getInstancia();
        virtual ~Renderer();

        // Generales
        void refrescar_escena(glm::vec3 puntoPosCamara, glm::vec3 puntoLA, glm::vec3 upVector, glm::float32 fovYGrados,
            glm::float32 aspectRatio, glm::float32 distZNear, glm::float32 distZFar);
        void callback_resize(int width, int height);
        void habilitar_profundidad();
        void inicializaOpenGL();
        void cambiarModoVisualizacion();

        // Getters y setters
        void set_color_borrado_frame_buffer(float r, float g, float b, float a);
        float* get_color_borrado_frame_buffer();
        std::string get_propiedades_del_contexto();
        std::vector<std::string> getRutasModelos();
        std::string getRutaShadersPredeterminados() {return shaderPredeterminados;}

        // Gestión de modelos en escena
        void anadirModelo(std::string rutaModelo, std::string nombreShaders);
        void anadirModelosPredeterminados();
        void aplicarTransformacion(std::string rutaModelo, TransformacionModelado transformacion, bool sentido);
        void borrarModelo(std::string ruta);
        Modelo* getReferenciaModelo(std::string ruta);
        std::string getRutaPrimerModelo();
        void cargarTexturaEnModelo(std::string rutaImgTextura, std::string rutaModelo);

        // Gestión de luces
        void anadirLuzAmbiental(glm::vec3 ia);
        void anadirLuzPuntual(glm::vec3 pos, glm::vec3 id, glm::vec3 is);
        void anadirLuzDireccional(glm::vec3 dir, glm::vec3 id, glm::vec3 is);
        void anadirLuzFocal(glm::vec3 pos, glm::vec3 dir, glm::float32 gamma, glm::vec3 id, glm::vec3 is);
        void anadirLucesPredeterminadas();
        void borrarTodasLasLuces();
        std::vector<std::string> getNombresLuces();
        void borrarLuz(int indice);
        PropiedadesLuz getPropiedadesLuz(int indice);
        TipoLuz getTipoLuz(int indice);
        Luz* getPunteroLuz(int indice);
        void setPropiedadesLuz(int indice, PropiedadesLuz propiedades);

    };
} // PAG

#endif //MVM00075_PAG_RENDERER_H