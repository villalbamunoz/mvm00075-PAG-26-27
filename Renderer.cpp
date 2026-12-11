#include "Renderer.h"

#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>


#include "glad/glad.h"
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp> // Para poder usar glm::lookAt
#include <glm/ext/matrix_clip_space.hpp> // Para poder usar glm::perspective

#include "Camara.h"

namespace PAG {
    // Inicialización perezosa del singleton (la colocamos al principio por convención).
    Renderer* Renderer::instancia = nullptr;

    /**
    * Constructor por defecto
    */
    Renderer::Renderer() {}

    /**
    * Destructor
    */
    Renderer::~Renderer() {
        for (int i = 0; i < modelosEnEscena.size(); ++i) {
            modelosEnEscena[i].liberarRecursos();
        }
    }

    /**
    * Consulta del objeto único de la clase
    * @return La dirección de memoria del objeto
    */
    Renderer& Renderer::getInstancia() {
        // Lazy initialization: si aún no existe, lo crea
        if ( !instancia ) {
            instancia = new Renderer();
        }
        return *instancia;
    }

    /**
    * Méto_do para hacer el refresco de la escena.
    * Toma como parámetros los necesarios para calcular las matrices de visión y proyección en perspectiva, la cual
    * proporciona a cada modelo para que las aplique.
    */
    void Renderer::refrescar_escena (glm::vec3 puntoPosCamara, glm::vec3 puntoLA, glm::vec3 upVector, glm::float32 fovYGrados,
            glm::float32 aspectRatio, glm::float32 distZNear, glm::float32 distZFar)
    {
        // Limpiamos los buffers
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Calculamos las matrices de visión y proyección
        glm::mat4 matrizVision = glm::lookAt(puntoPosCamara, puntoLA, {0,1,0});
        glm::mat4 matrizProyeccion = glm::perspective(glm::radians(fovYGrados), aspectRatio, distZNear, distZFar);

        // Creamos la matriz compuesta por la de visión y proyección
        glm::mat4 matrizCompuestaVyP = matrizProyeccion * matrizVision;

        // --- RENDERIZADO DE MODELOS CON CADA UNA DE LAS LUCES ---
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // Renderizamos con la primera luz
        // Recorremos los modelos y refrescamos cada uno, pasando la matriz compuesta y la luz como parámetro
        if (lucesEnEscena.size() > 0) {
            for (int i = 0; i < modelosEnEscena.size(); ++i) {
                modelosEnEscena[i].refrescarModelo(matrizCompuestaVyP, lucesEnEscena[0], modoVisualizacion);
            }
        }

        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        // Renderizamos resto de luces

        for (int i = 1; i < lucesEnEscena.size(); ++i) {
            for (int j = 0; j < modelosEnEscena.size(); ++j) {
                modelosEnEscena[j].refrescarModelo(matrizCompuestaVyP, lucesEnEscena[i], modoVisualizacion);
            }
        }
    }

    /**
    * Función para introducir en el callback de resize cada vez que se cambie el tamaño del área de dibujo OpenGL.
     * @param width Nuevo ancho tras el resize
     * @param height Nuevo alto tras el resize
     */
    void Renderer::callback_resize(int width, int height) {
        glViewport ( 0, 0, width, height );

        // Actualizamos el aspect ratio de la cámara
        PAG::Camara::getInstancia().set_aspect_ratio((static_cast<float>(width)/static_cast<float>(height)));
    }


    /**
     * Función para cambiar el color de borrado del frame buffer. Guarda los datos en Renderer
     * @param r Nuevo R para el color de borrado del frame buffer
     * @param g Nuevo G para el color de borrado del frame buffer
     * @param b Nuevo B para el color de borrado del frame buffer
     * @param a Nuevo A (alfa) para el color de borrado del frame buffer. Normalmente será 1.
     */
    void Renderer::set_color_borrado_frame_buffer(float r, float g, float b, float a) {
        colorBorradoFrameBuffer[0] = r;
        colorBorradoFrameBuffer[1] = g;
        colorBorradoFrameBuffer[2] = b;

        glClearColor (r,g,b,a);
    }

    /**
     * @return Un vector de 3 flotantes: las RGB del color con el que estamos limpiando el frame buffer
     */
    float *Renderer::get_color_borrado_frame_buffer() {
        return colorBorradoFrameBuffer;
    }

    /**
     *
     * @return Un string conteniendo un resumen de las propiedades del contexto de OpenGL
     */
    std::string Renderer::get_propiedades_del_contexto() {
        std::string resultado; // (const char*)
        resultado.append((const char*)(glGetString ( GL_RENDERER )));
        resultado.append("\n");

        resultado.append((const char*)(glGetString ( GL_VENDOR )));
        resultado.append("\n");

        resultado.append((const char*)(glGetString ( GL_VERSION )));
        resultado.append("\n");

        resultado.append((const char*)(glGetString ( GL_SHADING_LANGUAGE_VERSION )));
        resultado.append("\n");

        return resultado;
    }


    void Renderer::habilitar_profundidad() {
        glEnable ( GL_DEPTH_TEST );

    }


    /**
     * Añade modelos predeterminados a la escena. Permite hacer pruebas más rápido al tener ya modelos en pantalla
     * como punto de partida.
     */
    void Renderer::anadirModelosPredeterminados() {
        // Añadimos manualmente el dado en el centro, para probar las luces fácilmente
        modelosEnEscena.push_back(Modelo("../modelos/dado.obj", shaderPredeterminados));
        modelosEnEscena.back().creaShaderProgram();
        modelosEnEscena.back().cargarModelo();

        // modelosEnEscena.back().trasladarEnEjeX(false, 1);

        // anadirModelo("../modelos/dado.obj", shaderPredeterminados);
        //anadirModelo("../modelos/Panther.obj", shaderPredeterminados);
    }

    /**
     * Añade a la escena luces por defecto, para ver el funcionamiento de estas directamente al abrir la aplicación,
     * sin tener que pasar por la ventana de adición
     */
    void Renderer::anadirLucesPredeterminadas() {
        anadirLuzAmbiental({0.1,0.1,0.1});

        // Podemos descomentar estas líneas para añadir otras luces
        // anadirLuzFocal({0,1,0}, {0,-1,0}, 45, {1,0,0}, {1,0,0});
        // anadirLuzDireccional({-1,0,0},{1,1,1}, {1,1,1});
        // anadirLuzPuntual({0,0,2},{1,1,1}, {1,1,1});
    }

    /**
    * Méto_do para inicializar los parámetros globales de OpenGL
    */
    void Renderer::inicializaOpenGL ( )
    {
        // Habilitamos por primera vez en color de borrado del frame buffer
        glClearColor ( colorBorradoFrameBuffer[0],
        colorBorradoFrameBuffer[1],
        colorBorradoFrameBuffer[2],
        1 );

        glEnable(GL_BLEND); // Activación del modo mezcla
        glEnable(GL_DEPTH_TEST); // Activación del Z-Buffer
        glDepthFunc(GL_LEQUAL); // Uso de la función “menor o igual”


        glEnable ( GL_MULTISAMPLE );
    }


    /**
     * Añade un modelo a la escena a partir de la ruta a su fichero .obj.
     */
    void Renderer::anadirModelo(std::string rutaModelo, std::string nombreShaders) {
        // Insertamos el modelo
        modelosEnEscena.push_back(Modelo(rutaModelo, nombreShaders));
        modelosEnEscena.back().creaShaderProgram();
        modelosEnEscena.back().cargarModelo();

        // Trasladamos el modelo en la escena de forma aleatoria
        modelosEnEscena.back().trasladarEnEjeX((rand()%2) == 0, rand()%2);
        modelosEnEscena.back().trasladarEnEjeY((rand()%2) == 0, rand()%2);
        modelosEnEscena.back().trasladarEnEjeZ((rand()%2) == 0, rand()%2);

    }

    /**
     * Añade una luz ambiental a la escena. Se permiten varias luces ambientales
     * @param ia Color de la luz
     */
    void Renderer::anadirLuzAmbiental(glm::vec3 ia) {
        PropiedadesLuz propiedades(ia,  {0,0,0}, {0,0,0},{0,0,0},{0,0,0}, 0);
        Luz nuevaLuz(Ambiental, propiedades );
        lucesEnEscena.push_back(nuevaLuz);
    }

    /**
     * Añade una luz direccional a la escena
     * @param dir Vector dirección de la luz. Recordamos que parte "desde fuera" de la escena
     * @param id Color difuso de la luz
     * @param is Color especular de la luz
     */
    void Renderer::anadirLuzDireccional(glm::vec3 dir, glm::vec3 id, glm::vec3 is) {
        PropiedadesLuz propiedades({0,0,0},  id, is,{0,0,0},dir, 0);
        Luz nuevaLuz(Direccional, propiedades);
        lucesEnEscena.push_back(nuevaLuz);
    }

    /**
     * Añade una luz puntual a la escena
     * @param pos Posición de la luz
     * @param id Color difuso de la luz
     * @param is Color especular de la luz
     */
    void Renderer::anadirLuzPuntual(glm::vec3 pos, glm::vec3 id, glm::vec3 is) {
        PropiedadesLuz propiedades({0,0,0},  id, is,pos,{0,0,0}, 0);
        Luz nuevaLuz(Puntual, propiedades);
        lucesEnEscena.push_back(nuevaLuz);
    }

    /**
     * Añade una luz focal a la escena
     * @param pos Posición de la luz
     * @param dir Dirección de la luz
     * @param gamma Amplitud del ángulo del foco
     * @param id Color difuso de la luz
     * @param is Color especular de la luz
     */
    void Renderer::anadirLuzFocal(glm::vec3 pos, glm::vec3 dir, glm::float32 gamma, glm::vec3 id, glm::vec3 is) {
        PropiedadesLuz propiedades({0,0,0},  id, is,pos,dir, gamma);
        Luz nuevaLuz(Focal, propiedades);
        lucesEnEscena.push_back(nuevaLuz);

    }

    /**
     * Devuelve un vector de strings con las rutas a los modelos cargados actualmente
     */
    std::vector<std::string> Renderer::getRutasModelos() {
        std::vector<std::string> rutas;
        for (int i = 0; i < modelosEnEscena.size(); ++i) {
            rutas.push_back(modelosEnEscena[i].getRuta());
        }
        return rutas;
    }

    void Renderer::aplicarTransformacion(std::string rutaModelo, TransformacionModelado transformacion, bool sentido) {
        // Obtenemos el índice del modelo seleccionado
        int indiceAfectado = -1;
        for (int i = 0; i < modelosEnEscena.size(); ++i) {
            if (modelosEnEscena[i].getRuta() == rutaModelo) {
                indiceAfectado = i;
            }
        }

        // Comprobación de posible error
        if (indiceAfectado == -1) {
            throw std::runtime_error("[Renderer::aplicarTransformacion] No se ha encontrado el modelo a transformar");
        }

        // Llamamos a la transformación pedida sobre el modelo pedido
        switch (transformacion) {
            case escalar: {
                if (sentido) {
                    modelosEnEscena[indiceAfectado].escalar(sentido, cantidadEscalarPos);
                } else {
                    modelosEnEscena[indiceAfectado].escalar(sentido, cantidadEscalarNeg);

                }
                break;
            }
            case rotarSobreEjeX: {
                modelosEnEscena[indiceAfectado].rotarSobreEjeX(sentido, gradosRotacion);
                break;
            }
            case rotarSobreEjeY: {
                modelosEnEscena[indiceAfectado].rotarSobreEjeY(sentido, gradosRotacion);
                break;
            }
            case rotarSobreEjeZ: {
                modelosEnEscena[indiceAfectado].rotarSobreEjeZ(sentido, gradosRotacion);
                break;
            }
            case trasladarEnEjeX: {
                modelosEnEscena[indiceAfectado].trasladarEnEjeX(sentido, distTraslacion);
                break;
            }
            case trasladarEnEjeY: {
                modelosEnEscena[indiceAfectado].trasladarEnEjeY(sentido, distTraslacion);
                break;
            }
            case trasladarEnEjeZ: {
                modelosEnEscena[indiceAfectado].trasladarEnEjeZ(sentido, distTraslacion);
                break;
            }
            default: {
                break;
            }

        }

    }

    /**
     * Elimina de la estructura de datos de modelos al modelo con ruta especificada. Si hay varios modelos con esa
     * misma ruta, se borra al que se encuentre antes en el vector
     * @param ruta String con la ruta del modelo a borrar
     */
    void Renderer::borrarModelo(std::string ruta) {
        // Buscamos el elemento a eliminar
        std::vector<Modelo>::iterator it;
        for (it = modelosEnEscena.begin(); it != modelosEnEscena.end(); ++it) {
            if (it->getRuta() == ruta) {
                break;
            }
        }
        // Borramos el elemento en la posición indiceBuscado
        modelosEnEscena.erase(it);
    }

    /**
     * Devuelve un puntero al modelo cuya ruta especifiquemos
     * @param ruta String que contiene la ruta al OBJ del modelo que queremos borrar
     */
    Modelo* Renderer::getReferenciaModelo(std::string ruta) {
        // Buscamos el elemento
        std::vector<Modelo>::iterator it;
        for (it = modelosEnEscena.begin(); it != modelosEnEscena.end(); ++it) {
            if (it->getRuta() == ruta) {
                return &(*it);
                break;
            }
        }
        return nullptr;

    }

    /**
     * @return Ruta al primer modelo de la escena que haya en la ED. Si no hay modelos, devuelve una cadena vacía
     */
    std::string Renderer::getRutaPrimerModelo() {
        if (modelosEnEscena.size() > 0) {
            return modelosEnEscena[0].getRuta();
        } else {
            return "";
        }

    }

    /**
     * Cambia el modo de visualización de la aplicación al "siguiente". Los modos actuales son alambre, relleno sin
     * textura y relleno con textura. Cada vez que se llama a esta función, se cambia el modo según el modo actual. Así:
     *  - Si estamos en modo alambre, pasamos a relleno sin textura
     *  - Si estamos en modo relleno sin textura, pasamos a relleno con textura
     *  - Si estamos en modo relleno con textura, pasamos a alambre
     */
    void Renderer::cambiarModoVisualizacion() {
        switch (modoVisualizacion) {
            case Alambre:
                modoVisualizacion = RellenoSinTextura;
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                break;
            case RellenoSinTextura:
                modoVisualizacion = RellenoConTextura;
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                break;
            case RellenoConTextura:
                modoVisualizacion = Alambre;
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                break;
        }
    }

    /**
     * Elimina todas las luces de la escena
     */
    void Renderer::borrarTodasLasLuces() {
        lucesEnEscena.clear();
        lucesEnEscena.erase(lucesEnEscena.begin(), lucesEnEscena.end());
    }

    /**
     * Devuelve un vector de string con identificadores de las luces de la escena (índice + tipo de luz) de forma legible
     * @return
     */
    std::vector<std::string> Renderer::getNombresLuces() {
        std::vector<std::string> nombres;
        for (int i = 0; i < lucesEnEscena.size(); ++i) {
            // Concatenamos el índice con el tipo de luz
            std::string cadena = std::to_string(i);
            cadena.append(". "); // Para hacerlo más legible
            cadena.append(lucesEnEscena[i].getTipoLuzString());
            nombres.push_back(cadena);
        }
        return nombres;
    }

    /**
     * Elimina una luz de escena dado su índice en la ED
     * @param indice Índice en la ED de luces que la luz que queremos borrar
     */
    void Renderer::borrarLuz(int indice) {
        lucesEnEscena.erase(lucesEnEscena.begin() + indice);
    }

    /**
     * Devuelve las propiedades correspondiente a la luz que se encuentra en el índice indicado
     * @param indice Índice donde se encuentra la luz objetivo.
     * @return
     */
    PropiedadesLuz Renderer::getPropiedadesLuz(int indice) {
        if (indice == -1) {
            return PropiedadesLuz();
        } else {
            return lucesEnEscena[indice].getPropiedades();
        }
    }

    /**
     * Devuelve el tipo de lu (en enumerado) correspondiente a la luz que se encuentra en el índice indicado
     * @param indice Índice donde se encuentra la luz objetivo.
     */
    TipoLuz Renderer::getTipoLuz(int indice) {
        if (indice == -1) {
            return TipoLuz();
        } else {
            return lucesEnEscena[indice].getTipoLuzEnum();
        }
    }

    Luz *Renderer::getPunteroLuz(int indice) {
        if (indice == -1) {
            return nullptr;
        } else {
            return &(lucesEnEscena[indice]);
        }
    }

    /**
     * Establece las propiedades dadas a la luz que se encuentra en el índice dado
     * @param indice Índice donde se encuentra la luz objetivo.
     * @param propiedades Nuevas propiedades a asignar a la luz
     */
    void Renderer::setPropiedadesLuz(int indice, PropiedadesLuz propiedades) {
        if (indice != -1) {
            lucesEnEscena[indice].setPropiedades(propiedades);
        }
    }

    /**
     * Carga la ruta a imagen indicada como textura al modelo en escena que tenga la ruta indicada
     * @param rutaImgTextura Cadena de caracteres que indica la ruta donde se encuentra la imagen que queremos cargar
     * @param rutaModelo Cadena de caracteres que indica la ruta donde se encuentra el modelo donde queremos cargar la textura
     */
    void Renderer::cargarTexturaEnModelo(std::string rutaImgTextura, std::string rutaModelo) {
        std::vector<Modelo>::iterator it;
        for (it = modelosEnEscena.begin(); it != modelosEnEscena.end(); ++it) {
            if (it->getRuta() == rutaModelo) {
                break;
            }
        }
        // Cargamos la textura en el modelo
        it->cargarTextura(rutaImgTextura);
    }
}
